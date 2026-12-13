// Shared hidden layer, diagonal Gaussian actor, scalar value head.
#define TOTAL 6
#define ORB 5
#define SNAKE 4
#include "form34.h"
#define DIM 126
#ifdef GRU_BUILD
#define WIDTH 128
#define MEM 64
#define FAN (WIDTH+MEM+1)
#define BASE (WIDTH*DIM+3*MEM*FAN)
#else
#define WIDTH 32
#endif
#define OUT 43
#ifdef GRU_BUILD
#define SIZE (BASE+OUT*(MEM+1))
#else
#define SIZE (DIM*WIDTH+OUT*(WIDTH+1))
#endif
#define MAX_SPAN 240
#define K (25*MAX_SPAN)
#define PAR 4
#define COUNT (PAR*K)

typedef struct {float w[SIZE];} Net;
typedef struct {Net net,m,v,champ;int updates,stage,pass;float best,dist,up;} Learner;
typedef struct {
 unsigned rng,round,stale,changes,escapes,practices;
 int goal,chain,span;
 float peak;
} Course;
#define HISTORY 100
typedef struct {
 float dist,record,seconds,recordSeconds,elapsed,support,reward,noise;
 int fell,span;
} Report;
typedef struct {
 unsigned count;
 float watermark;
 Report log[HISTORY];
} History;
typedef struct {unsigned version,it,seed,teamAt;Learner l[4];Course c[4];
 unsigned serial,lock,races;unsigned char results[50][4];History history[4];
} Save31;
typedef struct {unsigned version,it,seed,teamAt;Learner l[5];Course c[5];
 unsigned serial,lock,races;unsigned char results[50][5];History history[5];
} Save32;
typedef struct {unsigned version,it,seed,teamAt;Learner l[TOTAL];Course c[TOTAL];
 unsigned serial,lock,races;unsigned char results[50][TOTAL];History history[TOTAL];
} Save33;
typedef struct {unsigned version,it,seed,teamAt;Learner l[7];Course c[7];
 unsigned serial,lock,races;unsigned char results[50][7];History history[7];
 LegacyDesign34 design;
} Save34;
typedef struct {unsigned version,it,seed,teamAt;Learner l[CAP];Course c[CAP];
 unsigned serial,lock,races;unsigned char results[50][CAP];History history[CAP];
 Design custom[SLOTS36];
 Kit37 original[TOTAL];
} Save;
static unsigned frozen;
static const float goals[]={.5,1,2,5,10,25,50,100};
static const float rates[]={.00026f,.00043f,.00046f,.00021f,.0011f,.0015f,.00073f,.00073f,.00073f,.00073f};
static const float spread[]={.052f,.076f,.085f,.045f,.18f,.24f,.14f,.14f,.14f,.14f};
static const int patience[]={15,24,30,12,18,16,20,20,20,20};
static const int spans[]={4,4,6,8,12,16,24,32};
static float randUnit(unsigned *s);
static unsigned random32(unsigned *s);
static void setupCourse(Save *s,int i){
 Course *c=s->c+i;c->round=s->it;c->rng=(s->seed^(79631u*(i+1)))|1;
 c->span=4;
}
typedef struct {float x[DIM],act[42],old,value,reward,adv,ret;int skip;
#ifdef GRU_BUILD
 float memory[MEM];
#endif
} Sample;
static Save model;
#define BODY36(i) (model.custom[(i)-CUSTOM])
static int total36(const Save *s){
 int n=TOTAL;while(n<CAP&&s->custom[n-TOTAL].name[0])n++;
 return n;
}
static Net shown[CAP];
static float sigma(int stage){return stage==0?.042f:stage==1?.07f:.095f;}
#ifndef GRU_BUILD
static float *head(Net *p,int n){return p->w+WIDTH*DIM+n*(WIDTH+1);}
static float dot(float *x,float *y,int n){float s=0;for(int j=0;j<n;j++)s+=x[j]*y[j];return s;}
static void predict(Net *p,float *x,float *h,float *o,int nu){
 for(int k=0;k<WIDTH;k++)h[k]=tanhf(dot(p->w+k*DIM,x,DIM));
 h[WIDTH]=1;
 for(int n=0;n<nu;n++)o[n]=dot(head(p,n),h,WIDTH+1);
 o[42]=dot(head(p,42),h,WIDTH+1);
}
#else
#include "gru.h"
#endif
static unsigned random32(unsigned *s){unsigned x=*s;x^=x<<13;x^=x>>17;x^=x<<5;return *s=x;}
static float randUnit(unsigned *s){return random32(s)/2147483648.f-1.f;}
static void initialize(unsigned seed){
 memset(&model,0,sizeof model);
#ifdef GRU_BUILD
 model.version=27001;
#else
 model.version=25001;
#endif
 model.seed=seed|1;
 for(int i=0;i<TOTAL;i++){
 Learner *l=model.l+i;l->best=-1e6f;if(i>=SNAKE)l->stage=1;
 for(int j=0;j<SIZE;j++)l->net.w[j]=randUnit(&model.seed)* 
#ifdef GRU_BUILD
 (j<BASE?.11f:.009f);
#else
 (j<WIDTH*DIM?.12f:.012f);
#endif
 l->champ=l->net;shown[i]=l->net;setupCourse(&model,i);}

}
#ifndef GRU_BUILD
static void optimize(Learner *l,Sample **samples,int nu,int count,float sd,float rate,unsigned *rng){
 int valid=0;
 for(int t=0;t<count;t++)if(!samples[t]->skip){
  Sample *tmp=samples[valid];samples[valid++]=samples[t];samples[t]=tmp;
 }
 if(!valid)return;
 count=valid;float avg=0,var=0;
 for(int i=0;i<count;i++){float a=samples[i]->adv;avg+=a;var+=a*a;}
 avg/=count;var=sqrtf(fmaxf(1e-7f,var/count-avg*avg));
 for(int epoch=0;epoch<4;epoch++){
 for(int t=count-1;t>0;t--){int j=random32(rng)%(t+1);Sample *v=samples[j];samples[j]=samples[t];samples[t]=v;}
 for(int b=0;b<count;b+=75){
 Net grad={0};
 for(int t=b;t<b+75&&t<count;t++){
 Sample *s=samples[t];float h[WIDTH+1],o[OUT],dh[WIDTH]={0};
 if(s->skip)continue;int actions=nu;predict(&l->net,s->x,h,o,actions);
 float logp=0;
 for(int n=0;n<actions;n++){float e=(s->act[n]-o[n])/sd;logp-=.5f*e*e;}
 float ratio=expf(fmaxf(-10,fminf(10,logp-s->old))),adv=(s->adv-avg)/var;
 float g=((adv>0&&ratio>1.2f)||(adv<0&&ratio<.8f))?0:adv*ratio;
 for(int n=0;n<=actions;n++){
 int id=n==actions?42:n;
 float d=id==42?.5f*(s->ret-o[id]):g*(s->act[n]-o[n])/(sd*sd);
 float *w=head(&l->net,id),*dw=head(&grad,id);
 for(int j=0;j<WIDTH;j++){dw[j]+=d*h[j];dh[j]+=d*w[j];}dw[WIDTH]+=d;}
 for(int j=0;j<WIDTH;j++){float v=dh[j]*(1-h[j]*h[j]);for(int k=0;k<DIM;k++)grad.w[j*DIM+k]+=v*s->x[k];}
 }
 l->updates++;
 float gain=1.f/fmaxf(75.f,sqrtf(dot(grad.w,grad.w,SIZE))*.25f);
 float lr=rate*sqrtf(1-powf(.999f,l->updates))/(1-powf(.9f,l->updates));
 for(int j=0;j<SIZE;j++){
 float v=grad.w[j]*gain;
 l->m.w[j]=.9f*l->m.w[j]+.1f*v;l->v.w[j]=.999f*l->v.w[j]+.001f*v*v;
 l->net.w[j]+=lr*l->m.w[j]/(sqrtf(l->v.w[j])+1e-7f);}
 }}
}

#endif
