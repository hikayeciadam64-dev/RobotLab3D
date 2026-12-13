// 126 observations -> tanh(128) -> GRU(64) -> Gaussian means and value.
// Each PPO minibatch contains consecutive unrolls with detached initial states.
#define SEQ 10
typedef struct {
 float x[FAN],masked[FAN],z[MEM],r[MEM],n[MEM],out[MEM],o[OUT];
} Cache;
static float dot(const float *a,const float *b,int n){
 float v=0;for(int j=0;j<n;j++)v+=a[j]*b[j];return v;
}
static float *gate(Net *p,int g,int i){return p->w+WIDTH*DIM+(g*MEM+i)*FAN;}
static float *head(Net *p,int i){return p->w+BASE+i*(MEM+1);}
static float logistic(float v){return .5f+.5f*tanhf(.5f*v);}
static void forwardGRU(Net *p,const float *obs,const float *prev,Cache *c,float *o,int nu){
 for(int k=0;k<WIDTH;k++)c->x[k]=tanhf(dot(p->w+k*DIM,obs,DIM));
 memcpy(c->x+WIDTH,prev,MEM*sizeof(float));c->x[FAN-1]=1;
 memcpy(c->masked,c->x,sizeof c->x);
 for(int k=0;k<MEM;k++){
  c->z[k]=logistic(dot(gate(p,0,k),c->x,FAN));
  c->r[k]=logistic(dot(gate(p,1,k),c->x,FAN));
  c->masked[WIDTH+k]*=c->r[k];
 }
 for(int k=0;k<MEM;k++){
  c->n[k]=tanhf(dot(gate(p,2,k),c->masked,FAN));
  c->out[k]=c->z[k]*prev[k]+(1-c->z[k])*c->n[k];
 }
 for(int j=0;j<=nu;j++){
  int id=j==nu?42:j;float *row=head(p,id);
  o[id]=dot(row,c->out,MEM)+row[MEM];
 }
}
static void propagate(float d,float *row,float *grad,const float *in,float *dx,int count){
 for(int j=0;j<count;j++){grad[j]+=d*in[j];dx[j]+=d*row[j];}
}
static void backGRU(Net *p,Net *grad,const float *obs,Cache *c,const float *dy,float *dh,int nu){
 float dx[FAN]={0},dm[FAN]={0};
 for(int k=0;k<=nu;k++){
  int id=k==nu?42:k;float *g=head(grad,id);
  propagate(dy[id],head(p,id),g,c->out,dh,MEM);g[MEM]+=dy[id];
 }
 for(int k=0;k<MEM;k++){
  float z=c->z[k],n=c->n[k],prev=c->x[WIDTH+k];
  propagate(dh[k]*(prev-n)*z*(1-z),gate(p,0,k),gate(grad,0,k),c->x,dx,FAN);
  propagate(dh[k]*(1-z)*(1-n*n),gate(p,2,k),gate(grad,2,k),c->masked,dm,FAN);
  dh[k]*=z;
 }
 for(int k=0;k<MEM;k++){
  float r=c->r[k];
  propagate(dm[WIDTH+k]*c->x[WIDTH+k]*r*(1-r),gate(p,1,k),gate(grad,1,k),c->x,dx,FAN);
 }
 for(int k=0;k<MEM;k++)dh[k]+=dx[WIDTH+k]+dm[WIDTH+k]*c->r[k];
 for(int k=0;k<WIDTH;k++){
  float d=(dx[k]+dm[k])*(1-c->x[k]*c->x[k]);
  for(int j=0;j<DIM;j++)grad->w[k*DIM+j]+=d*obs[j];
 }
}
static void optimize(Learner *l,Sample **samples,int nu,int count,float sd,float rate,unsigned *rng){
 int order[COUNT/SEQ],blocks=0,valid=0;double sum=0,sq=0;
 for(int i=0;i<count;i++){
  Sample *s=samples[i];if(s->skip)continue;
  if(i%SEQ==0)order[blocks++]=i;
  valid++;sum+=s->adv;sq+=s->adv*s->adv;
 }
 if(!valid)return;
 float avg=sum/valid,dev=sqrtf(fmaxf(1.e-7f,sq/valid-avg*avg));
 Net grad;Cache c[SEQ];
 for(int epoch=0;epoch<3;epoch++){
  for(int t=blocks-1;t>0;t--){int j=random32(rng)%(t+1),tmp=order[t];order[t]=order[j];order[j]=tmp;}
  for(int b=0;b<blocks;b+=8){
   memset(&grad,0,sizeof grad);
   for(int u=b;u<b+8&&u<blocks;u++){
    int start=order[u],len=0;
    for(;len<SEQ&&!samples[start+len]->skip;len++){
     Sample *s=samples[start+len];
     forwardGRU(&l->net,s->x,len?c[len-1].out:s->memory,c+len,c[len].o,nu);
    }
    float dh[MEM]={0};
    for(int t=len-1;t>=0;t--){
     Sample *s=samples[start+t];float *o=c[t].o,dy[OUT]={0},logp=0;
     for(int j=0;j<nu;j++){float e=(s->act[j]-o[j])/sd;logp-=.5f*e*e;}
     float ratio=expf(fmaxf(-10,fminf(10,logp-s->old))),adv=(s->adv-avg)/dev;
     float g=((adv>0&&ratio>1.2f)||(adv<0&&ratio<.8f))?0:adv*ratio;
     for(int j=0;j<nu;j++)dy[j]=g*(s->act[j]-o[j])/(sd*sd);
     dy[42]=.5f*(s->ret-o[42]);
     backGRU(&l->net,&grad,s->x,c+t,dy,dh,nu);
    }
   }
   l->updates++;
   float gain=1.f/fmaxf(80.f,sqrtf(dot(grad.w,grad.w,SIZE))*.25f);
   float lr=.45f*rate*sqrtf(1-powf(.999f,l->updates))/(1-powf(.9f,l->updates));
   for(int j=0;j<SIZE;j++){
    float v=grad.w[j]*gain;
    l->m.w[j]=.9f*l->m.w[j]+.1f*v;l->v.w[j]=.999f*l->v.w[j]+.001f*v*v;
    l->net.w[j]+=lr*l->m.w[j]/(sqrtf(l->v.w[j])+1e-7f);
   }
  }
 }
}
