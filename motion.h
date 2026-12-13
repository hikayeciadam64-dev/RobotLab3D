#include "hop.h"
// A jump is a motor sequence. It never edits root velocity or position.
static bool startJump(Agent *a){
 if(a->rest||a->finished||!a->standing||a->jump||a->cool||a->stable<30)return false;
 if(a->dog==3){if(a->phase>90)return false;a->phase=90;}
 a->jump=1;a->cool=340;return true;
}
static void drive(Agent *a){
 double *u=a->p->ctrl+a->first;
 if(a->cool)a->cool--;
 #ifdef CLASSIC
 if(a->rest){
 #else
 if(a->rest && !a->recover){
 #endif
  for(int j=0;j<a->nu;j++){
   int k=a->m->actuator_trnid[2*(a->first+j)];
   u[j]=a->p->qpos[a->m->jnt_qposadr[k]];}
  return;}
 if(a->dog==3&&!a->rest){sparrowDrive(a,u);return;}
 if(!a->jump)return;
 int t=a->jump-1;
 for(int j=0;j<a->nu;j++)u[j]=0;
 double power[]={1.,1.08,.8,1.2};
 double c=t<60?power[a->dog]*fmin(1,t/42.):0;
 if(a->dog<2){
 for(int j=0;j<(a->dog?4:2);j++){
  double v=(j<2?1:-1)*.55*c;
  u[4*j]=v;u[4*j+2]=-2*v;u[4*j+3]=v;}}
 if(a->dog==2)for(int j=0;j<6;j++){
  int side=j%2?1:-1;u[j*5+1]=-side*(t<60?.52*c:t<80?-.33:0);u[j*5+3]=side*.52*c;}
 if(++a->jump>235)a->jump=0;
}
static void observePose(Agent *a,int hit,bool up){
 double tilt=a->p->xmat[9*a->root+8];
 if(hit||tilt<.38||a->q[2]<stance[a->dog]*.79)a->bad++;else a->bad=0;
 #ifdef CLASSIC
 if(hit==2||hit==3||a->bad>=24){a->rest=true;a->jump=0;}
 #else
 if(!a->rest&&(hit==2||hit==3||a->bad>=24)){a->rest=true;a->jump=0;a->wait=0;a->held=0;}
 if(a->rest){
  a->wait++;
  if(a->wait>=65)a->recover=true;
  a->uprightTicks=up&&!hit?a->uprightTicks+1:0;
  if(a->uprightTicks>=55){a->recover=a->rest=false;a->wait=a->bad=a->uprightTicks=0;a->gotUp++;}
 }
 #endif
 a->stable=up&&!hit&&!a->rest?a->stable+1:0;
 if(a->dog==3){
  if(a->rest||hit){a->phase=a->landing=a->flight=0;return;}
  if(!a->feet){a->flight++;a->landing=0;}
  else if(a->flight>=15){
   if(up){if(++a->landing>=4){a->steps++;a->landing=a->flight=0;}}
   else a->landing=a->flight=a->held=0;
  }else a->flight=a->held=0;
  return;
 }
 int left=(a->feet&21)!=0,right=(a->feet&42)!=0;
 int side=left==right?0:left?1:2;
 if(a->dog==1){if(a->feet==9)side=1;if(a->feet==6)side=2;}
 if(a->dog==2)side=(a->feet&25)==25&&(a->feet&38)!=38?1:(a->feet&38)==38&&(a->feet&25)!=25?2:0;
 if(side&&up&&!hit&&!a->rest){
  if(side==a->support)a->held++;else{a->held=1;a->support=side;}
  if(a->held==7&&side!=a->lastFoot){
   if(a->lastFoot)a->steps++;
   a->lastFoot=side;}}
 else a->held=0;
}
