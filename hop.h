#include "styles.h"
#ifndef CLASSIC
// The sparrow uses 29 motor outputs. Reserve a spare output row for the
// inherited trajectory, separate from PPO's 29 residuals and critic.
static float *trajectory(Net *net){return head(net,31);}
static const float *profile(Net *net){
 float *g=trajectory(net);
 if(g[0]<108||g[0]>230)return hopStyles[0];
 for(int j=1;j<14;j++)if(!isfinite(g[j])||fabs(g[j])>1.6)return hopStyles[0];
 return g;
}
static void proposeHop(Net *alt,Learner *l,Course *c){
 *alt=l->champ;
 float *target=trajectory(alt);
 const float *origin=profile(&l->champ);
 if(c->round%3==0){
  unsigned k=(c->round/3)%STYLE_COUNT;
  memcpy(target,hopStyles[k],sizeof hopStyles[0]);
 }else{
  memcpy(target,origin,sizeof hopStyles[0]);
  float span=c->stale>=patience[3]?.085f:.029f;
  int edits=1+random32(&c->rng)%3;
  for(int q=0;q<edits;q++){
   int j=random32(&c->rng)%14;
   target[j]=j?clamp(target[j]+span*randUnit(&c->rng),-1.45,1.45):
      clamp(target[0]+round(12*randUnit(&c->rng)),108,220);
  }
 }
 // Two delays, two push gains and three joint offsets per leg.
 int side=random32(&c->rng)%2;
 if(l->stage==2&&c->stale>=patience[3]){
  target[24]=clamp(target[24]+.16*randUnit(&c->rng),-.18,.42);
  if(c->round%2)memset(target+14,0,10*sizeof(float));
 }
 if(c->round%3==0)memset(target+14,0,10*sizeof(float));
 else {
  float scale=c->stale>=patience[3]?3:1;
  target[14+side]=clamp(target[14+side]+round(4*scale*randUnit(&c->rng)),0,32);
  target[16+side]=clamp(target[16+side]+.08*scale*randUnit(&c->rng),-1,.45);
  int idx=18+side*3+random32(&c->rng)%3;
  target[idx]=clamp(target[idx]+.04*scale*randUnit(&c->rng),-.32,.32);
 }
}
#endif
static int hopPeriod(const Agent *a){
 double base=a->style[0]?a->style[0]:hopStyles[0][0];
 return a->lesson==1?(int)clamp(base+18,162,170):(int)clamp(base,108,155);
}
static double steerGain=.30;
static void sparrowDrive(Agent *a,double *u){
 const float *g=a->style[0]?a->style:hopStyles[0];
 int t=a->phase-90;
 memset(u,0,29*sizeof(double));
 if(!a->lesson&&!a->jump){
  a->phase=0;
  for(int j=0;j<29;j++)u[j]=.24*a->trim[j];
  return;
 }
 if(t<0){a->phase++;return;}
 if(!t&&!a->feet)return;
 double steer=0;
 if(a->p&&a->lesson==2){
  const double *R=a->p->xmat+9*a->root;
  double err=atan2(R[1],R[4])+.14*clamp(a->q[0]-3.75,-1,1)+.12*a->v[0]-.08*a->v[5];
  steer=clamp((steerGain+a->style[24])*err,-.10,.10);
 }
 double p[13];
 for(int j=0;j<13;j++)p[j]=g[j+1]+.006*tanh(a->trim[j]*3);
 for(int leg=0;leg<2;leg++){
  int j=leg*11,sign=leg?1:-1;
  int h=t-(int)clamp(a->style[14+leg],0,32);
  if(h<0)continue;
  double amp=1+clamp(a->style[16+leg],-1,.45);
  u[j+2]=-steer*(h<38?h/38.:h<50?1:h<75?(75.-h)/25.:0);
  amp+=sign*.15*steer;
  double c=h<38?fmin(1.,h/30.):0;
  double push=(h<38?0:h<52?1.:h<66?(66.-h)/14:0)*amp;
  double f=h<38?c:h<56?1.:h<87?(87.-h)/31:0;
  double tuck=h<49?0:h<65?(h-49.)/16:h<84?1:h<107?(107.-h)/23:0;
  const float *d=a->style+18+leg*3;
  u[j]=(p[0]+d[0])*c+p[4]*push+tuck*p[9];
  u[j+3]=(p[1]+d[1])*c+p[5]*push+tuck*p[10];
  u[j+4]=(p[2]+d[2])*c+p[6]*push;
  u[j+5]=p[3]*c+p[7]*push+tuck*p[11];
  u[j+7]=sign*(-.52*f+.85*push+tuck*p[12]);
  u[j+8]=sign*.46*f;u[j+10]=sign*.28*f;
  u[27]+=.5*p[8]*f;u[22]-=.065*c;
 }
 if(t<90){
  double curve=sin(3.14159265*t/90.);
  for(int j=0;j<29;j++)u[j]+=curve*(a->lesson==2?.002:.012)*tanh(3*a->trim[j]);
  for(int j=0;j<2;j++)u[7+11*j]+=curve*.07*tanh(a->trim[7+11*j]*4);
 }
 if(++a->phase>=90+hopPeriod(a)){a->phase=90;a->jump=0;}
}
