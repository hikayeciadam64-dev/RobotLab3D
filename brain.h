#include <mujoco/mujoco.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#define H .004
#include "ppo.h"
typedef struct {
 mjModel *m; mjData *p; double *q,*v; int root,first,nu;

 float hidden[128],memory[64];double work,power,rewardRate,windowScore,force;
 unsigned seed;
 int dog,round,falls,ticks,reason,ground,clear;
 double offCost,score,record,furthest,high;
 double load[4],cx,cy;bool down,finished,standing;double balance,progress;int feet;
} Agent;

#include "level.h"
static Agent bots[CAP];
static const char *files[]={"human.xml","dog.xml","beetle.xml","bird.xml","ouroboros.xml","sisyphos.xml"};
static int axes[CAP]={37,41,34,29,33,3,0};
static double stance[CAP]={.445,.39,.25,.24,0,0,0};
static const char *names[CAP]={"Atlas","Kerberos","Khepri","Phoenix","Ouroboros","Sisyphos","Nova"};
static double clamp(double v,double l,double h){return fmin(h,fmax(l,v));}
static double rnd(Agent *a){unsigned s=a->seed;s^=s<<13;s^=s>>17;s^=s<<5;a->seed=s;return s/2147483648.-1;}
static void reset(Agent *a){

 memset(a->hidden,0,sizeof a->hidden);memset(a->memory,0,sizeof a->memory);a->work=a->power=a->rewardRate=a->windowScore=a->force=0;
 memset(a->load,0,sizeof a->load);a->cx=a->cy=0;
 a->falls=0;
 a->feet=0;a->standing=false;a->balance=a->progress=0;a->offCost=a->score=a->high=0;a->ground=a->clear=a->ticks=0;a->down=false;a->finished=false;
}
static char errorMsg[1024];

static mjModel *world;
static mjData *state;
static int owner[MAX_GEOM36];
static int wins[CAP],hits,flash[CAP][CAP],pairWait[CAP][CAP];
static double point[CAP][CAP][3],startGap=LANE36;
static int railFlash[CAP];
// The four old lane centers and sensor slots are unchanged.

static int outputs(int i){return axes[i]+(i==SNAKE);}
static double *position32(Agent *a){
 return a->dog==SNAKE||a->dog>=CUSTOM?a->p->subtree_com+3*a->root:a->q;
}
static double portGap(mjData *p){
 double *v=p->site_xpos;
 return sqrt((v[0]-v[3])*(v[0]-v[3])+(v[1]-v[4])*(v[1]-v[4])+(v[2]-v[5])*(v[2]-v[5]));
}
// A local point joint, enabled only on close approach and positive policy output.
// No attraction, prescribed rotation or motion of the free joint.
static void latch32(mjData *p,float command){
 if(command<-.04f)p->eq_active[0]=0;
 else if(command>.04f&&portGap(p)<.040)p->eq_active[0]=1;
}
static void align34(Agent *a){
 double *c=position32(a);
 a->q[1]-=c[1];
 mj_forward(a->m,a->p);
}
static void place(void){
 mj_resetData(world,state);
 for(int i=0;i<roster;i++)bots[i].q[0]=spawnX(i,startGap);
 mj_forward(world,state);for(int i=CUSTOM;i<roster;i++)align34(bots+i);
 memset(railFlash,0,sizeof railFlash);hits=0;memset(flash,0,sizeof flash);memset(pairWait,0,sizeof pairWait);
}
static bool bind34(unsigned seed){
 memset(bots,0,sizeof bots);
 int start=0;
 for(int i=0;i<roster;i++){
 Agent *a=bots+i;a->dog=i;a->seed=seed+239*i+1;a->record=-1e9;
 a->m=world;a->p=state;a->nu=axes[i];a->first=start;
 int j=start+i;
 a->root=world->jnt_bodyid[j];a->q=state->qpos+world->jnt_qposadr[j];a->v=state->qvel+world->jnt_dofadr[j];
 reset(a);start+=axes[i];}
 owner[0]=-1;
 for(int j=1;j<world->ngeom;j++){
 const char *n=mj_id2name(world,mjOBJ_GEOM,j);
 if(n&&!strncmp(n,"rail_",5)){owner[j]=-2;continue;}
 if(!n||n[0]<'0'||n[0]>='0'+roster||n[1]!='_')return false;
 owner[j]=n[0]-'0';}
 place();return true;
}

static bool loadAll(unsigned seed){
 roster=TOTAL;world=loadWorld36("arena33.xml",TOTAL,errorMsg);
 if(!world||world->nu!=177||world->nq!=219||world->nsite!=2||world->neq!=1||world->ngeom>MAX_GEOM36)return false;
 state=mj_makeData(world);if(!state)return false;
 return bind34(seed);
}

static void collisions(void){
 for(int i=0;i<roster;i++)if(railFlash[i])railFlash[i]--;
 for(int i=0;i<roster;i++)for(int j=i+1;j<roster;j++){
 if(flash[i][j])flash[i][j]--;
 if(pairWait[i][j])pairWait[i][j]--;}
 for(int k=0;k<state->ncon;k++){
 mjContact *c=state->contact+k;
 int i=owner[c->geom[0]],j=owner[c->geom[1]];
 if(c->dist<=0&&c->efc_address>=0){
  if(i==-2&&j>=0)railFlash[j]=100;
  if(j==-2&&i>=0)railFlash[i]=100;
 }
 if(i<0||j<0||i==j||c->dist>0||c->efc_address<0)continue;
 if(i>j){int temp=i;i=j;j=temp;}
 if(!pairWait[i][j]){
 hits++;flash[i][j]=90;memcpy(point[i][j],c->pos,sizeof c->pos);}
 pairWait[i][j]=50;}
}
static double normal(Agent *a){
 return sqrt(-2*log(fmax(1e-12,.5+.5*rnd(a))))*cos(3.141592653589793*rnd(a));
}
static void action(Agent *group,int i,Net *net,Sample *s,double noise,double gain,double smoothing,int stage){
 Agent *a=group+i;mjData *p=a->p;double *q=a->q,*v=a->v,*r=p->xmat+9*a->root;
 float *x=s->x;memset(s,0,sizeof *s);
 x[0]=1;x[1]=tanh(sensorX36(i,q[0])*.25);x[2]=tanh(q[1]/10);x[3]=q[2];x[4]=a->down;
 for(int j=0;j<6;j++)x[102+j]=(a->feet>>j)&1;
 x[108]=a->standing;x[109]=tanh(sensorX36(i,q[0]));
 if(i!=2){
  for(int j=0;j<(i==1?4:2);j++)x[102+j]=tanh(a->load[j]*2);
  x[106]=tanh(a->cx*4);x[107]=tanh(a->cy*4);
 }
 int idx=110;
 for(int j=0;j<4;j++)if(j!=i){
 Agent *b=group+j;
 x[idx++]=tanh((sensorX36(j,b->q[0])-sensorX36(i,q[0]))*.55);x[idx++]=tanh((b->q[1]-q[1])*.55);
 x[idx++]=tanh((b->v[0]-v[0])*.25);x[idx++]=tanh((b->v[1]-v[1])*.25);}
 for(int j=0;j<6;j++)x[5+j]=tanh(v[j]*.25);
 for(int j=0;j<9;j++)x[11+j]=r[j];
 for(int j=0;j<a->nu;j++){
 int k=a->m->actuator_trnid[2*(a->first+j)];
 x[20+j]=p->qpos[a->m->jnt_qposadr[k]];x[61+j]=tanh(p->qvel[a->m->jnt_dofadr[k]]*.12);}
 // Sensors only. No clock, reference pose, phase or jump command.
 if(i!=SNAKE){x[122]=tanh(a->cx*3);x[123]=tanh(a->cy*3);
 x[124]=!a->feet;x[125]=a->reason!=0;}
 if(i==SNAKE){
  // Four rival slots fill 110..125. Use spare joint slots for tactile input and latch sensors.
  double *com=position32(a),*ports=p->site_xpos;
  for(int k=0;k<3;k++){x[53+k]=tanh(ports[k+3]-ports[k]);x[56+k]=tanh(com[k]-q[k]);}
  x[59]=p->eq_active[0];x[60]=tanh(portGap(p));
  for(int k=0;k<12;k++)x[94+k]=(a->feet>>k)&1;
  x[106]=tanh(a->force*.025);x[107]=tanh(com[2]);
 }
 if(i==ORB){
  // The motors can only move the three carriages in the rotating body frame.
  // Kinematics, orientation, contact and the internal mass shift are observations.
  memset(x,0,DIM*sizeof *x);x[0]=1;
  x[1]=tanh(q[0]-spawnX(ORB,2.5));x[2]=tanh(q[1]/30.);
  x[3]=q[2];x[4]=!!a->feet;
  for(int j=0;j<6;j++)x[5+j]=tanh(v[j]*.25);
  for(int j=0;j<9;j++)x[11+j]=r[j];
  double *com=p->subtree_com+3*a->root;
  for(int j=0;j<3;j++){
   x[20+j]=q[7+j]*4;x[23+j]=tanh(v[6+j]*.5);
   x[26+j]=(com[j]-q[j])*8;
   x[29+j]=p->ctrl[a->first+j]*4;
  }
  x[32]=tanh(a->force/70.);
 }
 if(i>=CUSTOM){
  // Build a packed observation vector from the compiled joints. The remainder is masked.
  memset(x,0,DIM*sizeof *x);
  double *pos=position32(a);x[0]=1;x[1]=tanh(pos[0]-spawnX(i,2.5));
  x[2]=tanh(pos[1]/20);x[3]=pos[2];x[4]=a->down;
  for(int j=0;j<6;j++)x[5+j]=tanh(v[j]*.25);
  for(int j=0;j<9;j++)x[11+j]=r[j];
  int at=20;
  for(int j=0;j<a->nu;j++){
   int k=a->m->actuator_trnid[2*(a->first+j)];
   x[at++]=p->qpos[a->m->jnt_qposadr[k]];
   x[at++]=tanh(p->qvel[a->m->jnt_dofadr[k]]*.12);
  }
  for(int k=0;k<BODY36(i).p[LEGS];k++)x[at++]=(a->feet>>k)&1;
  x[at++]=tanh(a->force*.02);x[at++]=a->standing;
  x[at++]=tanh(a->cx*4);x[at++]=tanh(a->cy*4);
 }
 int actions=outputs(i);
 float o[OUT];
#ifdef GRU_BUILD
 Cache frame;
 memcpy(s->memory,a->memory,sizeof a->memory);
 forwardGRU(net,x,a->memory,&frame,o,actions);
 memcpy(a->memory,frame.out,sizeof a->memory);
 memcpy(a->hidden,frame.x,sizeof a->hidden);
#else
 float h[WIDTH+1];predict(net,x,h,o,actions);
 memcpy(a->hidden,h,WIDTH*sizeof(float));
#endif
 s->value=o[42];
 for(int n=0;n<actions;n++){
  int id=a->first+n;

  float e=noise?normal(a):0;
  s->act[n]=o[n]+e*noise;s->old-=.5f*e*e;
  if(n==a->nu){latch32(p,s->act[n]);continue;}
  const double *lim=a->m->jnt_range+2*a->m->actuator_trnid[2*id];
  double dest=clamp(tanh(s->act[n]*gain)*fmax(-lim[0],lim[1]),lim[0],lim[1]);
  // Incremental position commands let the network explore the entire range.
  if(i>=CUSTOM)dest=lim[1]*tanh(1.85*gain*s->act[n]);
  if(i==ORB)dest=lim[1]*tanh(2.5*gain*s->act[n]);
  if(i==SNAKE)dest=clamp(p->ctrl[id]+.54*tanh(3.5*gain*s->act[n]),lim[0],lim[1]);
  p->ctrl[id]+=smoothing*(dest-p->ctrl[id]);
 }
}
static void control(Agent *a,bool race){
 int i=a->dog;Sample temp;
 action(bots,i,shown+i,&temp,race?0:.45*spread[i],level(.32,.68,1.),level(.3,.55,.8),model.l[i].stage);
}
static int contact(Agent *a){
 int result=0;a->feet=0;
 double px=0,py=0,sum=0;memset(a->load,0,sizeof a->load);
 for(int k=0;k<a->p->ncon;k++){
 mjContact *c=a->p->contact+k;if(c->dist>0)continue;
 int floor=a->m->geom_bodyid[c->geom[0]]==0?0:a->m->geom_bodyid[c->geom[1]]==0?1:-1;if(floor<0)continue;
 if(c->geom[floor]){const char *surface=mj_id2name(a->m,mjOBJ_GEOM,c->geom[floor]);if(!surface||strncmp(surface,"field",5))continue;}
 const char *name=mj_id2name(a->m,mjOBJ_GEOM,c->geom[1-floor]);
 if(!name||name[0]!=48+a->dog)continue;name+=2;
 if(!strncmp(name,"add",3)&&strlen(name)>6&&name[5]=='_')name+=6;
 if(a->dog>=CUSTOM){
  int support=!strncmp(name,"pad",3);
  if(!BODY36(a->dog).p[LEGS]||support){
   a->feet|=1<<(support?atoi(name+3):0);
   if(c->efc_address>=0){
    double f[6];mj_contactForce(a->m,a->p,k,f);double w=fmax(0,f[0]);
    sum+=w;px+=w*c->pos[0];py+=w*c->pos[1];
   }
  }else if(!strncmp(name,"core",4))result=2;
  else if(!result&&!strncmp(name,"arm",3))result=1;
  continue;
 }
 if(a->dog==ORB&&!strcmp(name,"shell")){
  a->feet=1;
  if(c->efc_address>=0){double f[6];mj_contactForce(a->m,a->p,k,f);sum+=fmax(0,f[0]);}
  continue;
 }
 if(a->dog==SNAKE&&!strncmp(name,"seg",3)){
  int segment=atoi(name+3);
  if(segment>=0&&segment<12)a->feet|=1<<segment;
  if(c->efc_address>=0){double f[6];mj_contactForce(a->m,a->p,k,f);sum+=fmax(0,f[0]);}
  continue;
 }
 if(!strncmp(name,"foot",4)){int f=name[4]-'0';a->feet|=1<<f;
 if(c->efc_address>=0){
 double force[6];mj_contactForce(a->m,a->p,k,force);
 double w=fmax(0,force[0]);if(f>=0&&f<4)a->load[f]+=w/(9.81*a->m->body_subtreemass[a->root]);
 sum+=w;px+=w*c->pos[0];py+=w*c->pos[1];}
 continue;}
 if(!result&&!strncmp(name,"hand",4))result=1;
 if(!strncmp(name,"torso",5))result=2;
 else if(!result&&(!strcmp(name,"head")||!strcmp(name,"nose")||!strncmp(name,"eye",3)||!strncmp(name,"ear",3)))result=3;
 }
 a->force=sum;if(a->dog==2)sum=0; // preserve V25 beetle observation reference
 double *com=a->p->subtree_com+3*a->root;
 a->cx=com[0]-(sum>1?px/sum:a->q[0]);a->cy=com[1]-(sum>1?py/sum:a->q[1]);
 return result;
}
static double offset(int dog){return 0;}
#include "boundary.h"
static void grade(Agent *a,double x0,double y0,double x,double y,int hit,bool upright){

 assessEdge(a,x0,x);
 if(a->dog>=CUSTOM){
  const int *p=BODY36(a->dog).p;
  int road=inside(a->dog,x)&&inside(a->dog,x0)&&y>=0&&y<=100.5;
  int first=hit&&!a->down;
  if(first)a->falls++;
  if(hit){a->clear=0;a->down=true;a->ground++;}
  else if(a->down&&++a->clear>=50)a->down=false;
  a->reason=hit;
  a->standing=inside(a->dog,x)&&!hit&&(p[LEGS]?upright:a->feet);
  if(a->standing){a->balance+=H;if(p[LEGS])a->score+=.06*H*p[BALANCE34];}
  double dy=y-y0;
  a->score+=fmin(0,2*dy)-.05*p[DRIFT34]*fabs(x-x0)-p[FALL34]*(first+.2*H*!!hit);
  if(road&&!hit&&dy>fabs(x-x0)&&y0<100){
   double gain=fmax(0,fmin(y,100)-fmax(0,y0));
   a->score+=gain*p[FORWARD34]*.2;a->progress+=gain;
   a->high=fmax(a->high,fmin(100,y));a->furthest=fmax(a->furthest,a->high);
  }
  return;
 }
 if(a->dog>=SNAKE){
  bool road=inside(a->dog,x)&&inside(a->dog,x0)&&y>=0&&y<=100.5;
  a->standing=a->feet&&inside(a->dog,x);
  if(a->standing)a->balance+=H; // diagnostic only
  double dy=y-y0;
  a->score+=fmin(0,2*dy)-.12*fabs(x-x0);
  if(road&&dy>fabs(x-x0)&&y0<100){
   double gain=fmax(0,fmin(y,100)-fmax(y0,0));
   a->score+=gain;a->progress+=gain;
   a->high=fmax(a->high,fmin(100,y));a->furthest=fmax(a->furthest,a->high);
  }
  return;
 }
 bool first=hit&&!a->down;
 if(first)a->falls++;
 if(hit){a->clear=0;a->down=true;a->ground++;}
 else if(a->down&&++a->clear>=50)a->down=false;
 a->reason=hit;
 double dy=y-y0;
 bool road=inside(a->dog,x)&&inside(a->dog,x0)&&y>=0&&y<=100.5;
 a->standing=inside(a->dog,x)&&y>=-5&&y<=100&&upright&&!hit;
 if(a->standing){a->balance+=H;a->score+=.25*H;}
 a->score+=fmin(0,2*dy)-(first?5:0)-(hit?H:0);
 if(road&&!hit&&dy>fabs(x-x0)&&y0<100){
 double gain=fmax(0,fmin(y,100)-fmax(0,y0));
 a->score+=gain;a->progress+=gain;
 a->high=fmax(a->high,fmin(100,y));a->furthest=fmax(a->furthest,a->high);}
}
#include "school.h"
static void newStart(bool fixed){
 if(fixed)return;
 for(int i=0;i<roster;i++)bots[i].q[0]+=.04*rnd(bots+i);
 mj_forward(world,state);
}
static void physics(bool race){
 double x[CAP],y[CAP];
 for(int i=0;i<roster;i++){
 Agent *a=bots+i;x[i]=position32(a)[0];y[i]=position32(a)[1];
 if(!a->finished&&a->ticks%10==0)control(a,race);}
 mj_step(world,state);collisions();
 for(int i=0;i<roster;i++){
 Agent *a=bots+i;if(a->finished)continue;
 a->ticks++;double *q=position32(a);
 int hit=contact(a);
 bool upright=a->feet&&q[2]>stance[i]&&state->xmat[9*a->root+8]>.73;
 grade(a,x[i],y[i],q[0],q[1],hit,upright);
 a->power=0;
 for(int n=a->first;n<a->first+a->nu;n++)a->power+=fabs(state->actuator_force[n]*state->actuator_velocity[n]);
 a->work+=H*a->power;
 if(a->ticks%25==0){a->rewardRate=(a->score-a->windowScore)*10;a->windowScore=a->score;}
 if(q[1]>=100&&y[i]<100&&a->high>=100){a->reason=6;a->finished=true;}
 }}
static int seconds=10,nextSeconds=10;
#define ROUND_STEPS (seconds*250)
static int timer,lap=1,winner=-1;
static double previous[CAP];
static void restartRound(void){
 if(seconds!=nextSeconds){
  
  seconds=nextSeconds;
 }
 timer=0;place();
 for(int i=0;i<roster;i++){reset(bots+i);bots[i].reason=0;}
}
#include "standings.h"
static void advance(bool race){
 physics(race);
 if(++timer<ROUND_STEPS)return;
 for(int i=0;i<roster;i++){
 Agent *a=bots+i;
 previous[i]=distanceNow(i);
 }
 if(race){for(int i=0;i<roster;i++)model.results[model.races%50][i]=bots[i].finished;model.races++;}
 int order[CAP],rank[CAP];standings(order,rank);
 winner=!rank[order[0]]?-1:rank[order[1]]==1?roster:order[0];
 if(winner>=0&&winner<roster)wins[winner]++;
 if(winner==roster)previous[0]=previous[order[0]];
 lap++;restartRound();
}
