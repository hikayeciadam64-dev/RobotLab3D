#include <mujoco/mujoco.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#define H .004
#define DIM 19
#define COUNT (41*DIM+1)
typedef struct {double w[COUNT];} Net;
typedef struct {
 mjModel *m; mjData *p; double *q,*v; int root,first,nu;
 Net trial,best;
 unsigned seed;
 int dog,round,falls,ticks,reason,ground,clear;
 double offCost,score,record,furthest,high;
 int lesson;float style[25];double trim[29];int phase,flight,landing;bool rest;int jump,cool,stable,bad,steps,lastFoot,support,held;bool down,finished,standing;double balance,progress;int feet;
} Agent;
#define TOTAL 4
#include "level.h"
static Agent bots[TOTAL];
static const char *files[]={"human.xml","dog.xml","beetle.xml","bird.xml"};
static const int axes[]={37,41,34,29};
static const double stance[]={.445,.39,.25,.24};
static const char *names[]={"Insan","Kopek","Bocek","Serce"};
static double clamp(double v,double l,double h){return fmin(h,fmax(l,v));}
static double rnd(Agent *a){unsigned s=a->seed;s^=s<<13;s^=s>>17;s^=s<<5;a->seed=s;return s/2147483648.-1;}
static void reset(Agent *a){

 a->lesson=0;memset(a->style,0,sizeof a->style);memset(a->trim,0,sizeof a->trim);a->phase=a->flight=a->landing=0;a->rest=false;a->jump=a->cool=a->stable=a->bad=a->steps=a->lastFoot=a->support=a->held=0;
 a->feet=0;a->standing=false;a->balance=a->progress=0;a->offCost=a->score=a->high=0;a->ground=a->clear=a->ticks=0;a->down=false;a->finished=false;
}
static char errorMsg[1024];
static void seedNet(Agent *a);
static mjModel *world;
static mjData *state;
static int owner[256];
static int wins[TOTAL],hits,flash[TOTAL][TOTAL],pairWait[TOTAL][TOTAL];
static double point[TOTAL][TOTAL][3],startGap=2.5;
static int railFlash[4];
static void place(void){
 mj_resetData(world,state);
 for(int i=0;i<TOTAL;i++)bots[i].q[0]=(i-1.5)*startGap;
 mj_forward(world,state);
 memset(railFlash,0,sizeof railFlash);hits=0;memset(flash,0,sizeof flash);memset(pairWait,0,sizeof pairWait);
}
static bool loadAll(unsigned seed){
 world=mj_loadXML("arena.xml",NULL,errorMsg,sizeof errorMsg);
 if(!world||world->nu!=141||world->nq!=169||world->ngeom>256)return false;
 state=mj_makeData(world);if(!state)return false;
 int start=0;
 for(int i=0;i<TOTAL;i++){
 Agent *a=bots+i;a->dog=i;a->seed=seed+239*i+1;a->record=-1e9;
 a->m=world;a->p=state;a->nu=axes[i];a->first=start;
 int j=start+i;
 a->root=world->jnt_bodyid[j];a->q=state->qpos+world->jnt_qposadr[j];a->v=state->qvel+world->jnt_dofadr[j];
 seedNet(a);reset(a);start+=axes[i];}
 owner[0]=-1;
 for(int j=1;j<world->ngeom;j++){
 const char *n=mj_id2name(world,mjOBJ_GEOM,j);
 if(n&&!strncmp(n,"rail_",5)){owner[j]=-2;continue;}
 if(!n||n[0]<'0'||n[0]>'3'||n[1]!='_')return false;
 owner[j]=n[0]-'0';}
 place();return true;
}
#include "motion.h"
static void collisions(void){
 for(int i=0;i<4;i++)if(railFlash[i])railFlash[i]--;
 for(int i=0;i<TOTAL;i++)for(int j=i+1;j<TOTAL;j++){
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
static void seedNet(Agent *a){
 double *w=a->trial.w;
 for(int i=0;i<COUNT;i++)w[i]=rnd(a)*(a->dog?.03:.015);
 if(a->dog>1){for(int n=0;n<a->nu;n++){w[n*DIM+1]=.32*rnd(a);w[n*DIM+2]=.25*rnd(a);}return;}
 // Trainable starting phase and flexion weights, one row per actuator.
 for(int l=0;l<4;l++){
 int side=l%2?1:-1,phase=side*(l<2?1:-1);
 double *b=w+l*4*DIM;
 if(l<2||a->dog){
 double bend=(a->dog&&l<2)?1:-1;
 if(!a->dog){b[5]=-.3;b[3*DIM+10]=-1.8;b[3*DIM+12]=-.50;}b[1]+=(a->dog?.20:.16)*phase;b[16]-=.30*bend;
 b[2*DIM+16]+=.54*bend;
 b[3*DIM+1]-=(a->dog?.20:.16)*phase;b[3*DIM+16]-=.30*bend;
 if(!a->dog){b[1]*=.68;b[3*DIM+1]*=.68;b[16]*=.68;b[2*DIM+16]*=.68;b[3*DIM+16]*=.68;}
 }else{b[1]+=.14*phase;b[2*DIM]+=.32;}}
}
static int grades[4],consecutive[4];
static void control(Agent *a,bool race){
 a->lesson=grades[a->dog];
 mjData *p=a->p;double *q=a->q,*v=a->v,*r=p->xmat+9*a->root;
 double *w=(race?&a->best:&a->trial)->w;
 double ph=p->time*((a->dog?7:10)+3*tanh(w[COUNT-1]));
 for(int n=0;n<a->nu;n++){
 int k=a->m->actuator_trnid[2*(a->first+n)],l=n/4;
 int phase=(l%2?1:-1)*(l<2?1:-1);
 double *lim=a->m->jnt_range+2*k;
 double input[DIM]={1,sin(ph),cos(ph),clamp(q[0],-1,1),tanh(q[1]*.1),q[2]-(a->dog?.68:.7452),v[0]*.35,v[1]*.25,v[2]*.25,r[2],r[5],r[3],v[3]*.16,v[4]*.16,p->qpos[a->m->jnt_qposadr[k]],p->qvel[a->m->jnt_dofadr[k]]*.08,fmax(0,phase*cos(ph)),v[5]*.12,a->down};
 double sum=0;for(int j=0;j<DIM;j++)sum+=input[j]*w[n*DIM+j];
 double scale=fmax(-lim[0],lim[1]);
 if(a->dog==3){a->trim[n]=.1*tanh(sum);continue;}
 p->ctrl[a->first+n]=clamp(scale*(grades[a->dog]==0?.12:grades[a->dog]==1?.65:1)*tanh(sum*level(1.,1.55,2.6)),lim[0],lim[1]);}}
static int contact(Agent *a){
 int result=0;a->feet=0;
 for(int k=0;k<a->p->ncon;k++){
 mjContact *c=a->p->contact+k;if(c->dist>0|| (c->geom[0]&&c->geom[1]))continue;
 const char *name=mj_id2name(a->m,mjOBJ_GEOM,c->geom[0]+c->geom[1]);
 if(!name||name[0]!=48+a->dog)continue;name+=2;
 if(!strncmp(name,"foot",4)){a->feet|=1<<(name[4]-'0');continue;}
 if(!result&&!strncmp(name,"hand",4))result=1;
 if(!strncmp(name,"torso",5))result=2;
 else if(!result&&(!strcmp(name,"head")||!strcmp(name,"nose")||!strncmp(name,"eye",3)||!strncmp(name,"ear",3)))result=3;
 }return result;
}
static double offset(int dog){return 0;}
#include "boundary.h"
static void grade(Agent *a,double x0,double y0,double x,double y,int hit,bool upright){
 observePose(a,hit,upright);
 assessEdge(a,x0,x);
 bool first=hit&&!a->down;
 if(first)a->falls++;
 if(hit){a->clear=0;a->down=true;a->ground++;}
 else if(a->down&&++a->clear>=50)a->down=false;
 a->reason=hit;
 double dy=y-y0;
 bool road=inside(a->dog,x)&&inside(a->dog,x0)&&y>=0&&y<=100.5;
 a->standing=!a->rest&&inside(a->dog,x)&&y>=-5&&y<=100&&upright&&!hit;
 if(a->standing){a->balance+=H;a->score+=.25*H;}
 a->score+=fmin(0,2*dy)-(first?5:0)-(hit?H:0);
 if(!a->rest&&road&&!hit&&dy>fabs(x-x0)&&y0<100){
 double gain=fmax(0,fmin(y,100)-fmax(0,y0));
 a->score+=gain;a->progress+=gain;
 a->high=fmax(a->high,fmin(100,y));a->furthest=fmax(a->furthest,a->high);}
}
static void evolve(Agent *a){
 if(a->score>a->record){a->record=a->score;a->best=a->trial;}
 a->round++;a->trial=a->best;
 double scale=a->round%9==0?.32:a->round%4==0?.1:.037;
 for(int j=0;j<COUNT;j++)if(rnd(a)<.08)a->trial.w[j]=clamp(a->trial.w[j]+scale*rnd(a),-3,3);
 if(a->round%23==0&&a->record<0)seedNet(a);
}
static void physics(bool race){
 double x[TOTAL],y[TOTAL];
 for(int i=0;i<TOTAL;i++){
 Agent *a=bots+i;x[i]=a->q[0];y[i]=a->q[1];
 if(!a->rest&&!a->jump&&!a->finished&&a->ticks%4==0)control(a,race);if(i!=3&&grades[i]==2&&a->v[1]>.8&&a->stable>=80)startJump(a);drive(a);}
 mj_step(world,state);collisions();
 for(int i=0;i<TOTAL;i++){
 Agent *a=bots+i;if(a->finished)continue;
 a->ticks++;double *q=a->q;
 int hit=contact(a);
 bool upright=a->feet&&q[2]>stance[i]&&state->xmat[9*a->root+8]>.73;
 grade(a,x[i],y[i],q[0],q[1],hit,upright);
 if(q[1]>=100&&y[i]<100&&a->high>=100){a->reason=6;a->finished=true;}
 }}
static int seconds=10,nextSeconds=10;
#define ROUND_STEPS (seconds*250)
static int timer,lap=1,winner=-1;
static double previous[TOTAL];
static void restartRound(void){
 if(seconds!=nextSeconds){
  for(int i=0;i<TOTAL;i++)if(bots[i].round){bots[i].trial=bots[i].best;bots[i].record=-1e9;}
  seconds=nextSeconds;
 }
 timer=0;place();
 for(int i=0;i<TOTAL;i++){reset(bots+i);bots[i].reason=0;}
}
#include "standings.h"
static void advance(bool race){
 physics(race);
 if(++timer<ROUND_STEPS)return;
 for(int i=0;i<TOTAL;i++){
 Agent *a=bots+i;
 previous[i]=distanceNow(i);
 if(!race){
   int ok=!a->rest&&!a->ground&&a->balance>=seconds*(i==3?(grades[i]?.25:.92):.82)&&seconds>=3;
   if(i==3&&!grades[i])ok=ok&&!a->steps&&fabs(a->q[1])<.15;
   if(grades[i]==1)ok=ok&&a->steps>=2&&a->q[1]>=(i==3?.25:1.2);
   consecutive[i]=ok?consecutive[i]+1:0;
   if(grades[i]<2&&consecutive[i]>=3){grades[i]++;consecutive[i]=0;}
   evolve(a);}}
 int order[TOTAL],rank[TOTAL];standings(order,rank);
 winner=!rank[order[0]]?-1:rank[order[1]]==1?TOTAL:order[0];
 if(winner>=0&&winner<TOTAL)wins[winner]++;
 if(winner==TOTAL)previous[0]=previous[order[0]];
 lap++;restartRound();
}
#ifdef TEST
#include <assert.h>
int main(){
 assert(loadAll(999));
 int ord[4],ranks[4];standings(ord,ranks);
 for(int i=0;i<4;i++)assert(ranks[i]==1);
 bots[1].q[1]=3;bots[3].q[1]=2;bots[3].high=8;standings(ord,ranks);
 assert(ranks[1]==1&&ranks[3]==2);
 bots[1].q[1]=1;standings(ord,ranks);assert(ranks[3]==1&&ranks[1]==2);
 bots[3].q[0]=5;standings(ord,ranks);assert(!ranks[3]&&ranks[1]==1);
 bots[0].finished=bots[2].finished=true;bots[0].ticks=901;bots[2].ticks=900;
 standings(ord,ranks);assert(ranks[2]==1&&ranks[0]==2);
 for(int k=0;k<=100;k++){intensity=k;assert(fabs(level(0,50,100)-k)<1e-8);}
 puts("101 levels, overtakes, rollback, ties, off-track and finish order OK");
 for(int i=0;i<TOTAL;i++)for(int j=i+1;j<TOTAL;j++){
 double result[2];
 for(int mode=0;mode<2;mode++){
 restartRound();
 for(int g=1;g<world->ngeom;g++)if(owner[g]>=0)world->geom_conaffinity[g]=mode?31^(2<<owner[g]):1;
 for(int k=0;k<TOTAL;k++)bots[k].q[0]=10+k*4;
 bots[i].q[0]=-.82;bots[j].q[0]=.82;
 bots[i].v[0]=3.5;bots[j].v[0]=-3.5;mj_forward(world,state);
 for(int k=0;k<80;k++)physics(true);
 result[mode]=bots[j].q[0]-bots[i].q[0];
 if(mode)assert(hits>0);else assert(!hits);}
 printf("pair %d-%d: signed gap off %.3f on %.3f m\n",i,j,result[0],result[1]);assert(result[1]>result[0]+.01);}
 restartRound();collisions();assert(!hits);
 for(int i=0;i<2500;i++)advance(false);
 assert(timer==0&&lap==2);
 nextSeconds=120;restartRound();
 for(int i=0;i<30000;i++){advance(false);for(int j=0;j<world->nq;j++)assert(isfinite(state->qpos[j]));}
 assert(!timer&&lap==3);puts("shared resets, finite state OK");
 mj_deleteData(state);mj_deleteModel(world);
}
#endif
