// Execute only with copied XML assets in an empty temporary directory.
#include <time.h>
#include <assert.h>
#include "brain.h"
#include "storage.h"
#include "field.h"
#include "profiles34.h"
static void check34(Design d,int count){
 assert(valid34(&d)&&motors34(&d)==count);
 mjModel *m=compile34(&d,0,errorMsg);
 if(!m)printf("Error %s\n",errorMsg);
 assert(m&&m->nu==count&&m->nq==count+7);
 assert(fabs(m->body_subtreemass[1]-d.p[KG])<.001);
 mj_deleteModel(m);
}
int main(){
 setbuf(stdout,NULL);assert(loadAll(124)&&allocation());initialize(124);
 Design d=sample34,t=d;
 check34(d,14);
 t.p[LEGS]=8;t.p[TAILS]=3;t.p[TAILAXES]=4;
 strcpy(t.name,"Octa");
 check34(t,36);
 Design bad=t;bad.p[ARMS]=5;assert(!valid34(&bad));
 assert(!edit36(6,&bad,124,0)&&roster==6);
 assert(edit36(6,&t,124,0));
 assert(roster==7&&axes[6]==36&&world->nu==213);
 Agent *a=bots+6;
 printf("8 legs + 3 tails, 36 motors, %.3f kg; neutral start %.6f m\n",world->body_subtreemass[a->root],distanceNow(6));
 assert(fabs(distanceNow(6))<1e-6);
 for(int i=0;i<TOTAL;i++){
  restartRound();a->q[0]=bots[i].q[0];a->q[1]=-2.3;a->v[1]=9;
  mj_forward(world,state);int hit=0;
  for(int step=0;step<160;step++){physics(1);hit|=flash[i][CUSTOM];}
  assert(hit);
 }
 for(int j=0;j<4;j++){
  restartRound();int ax=j/2,sign=j%2?1:-1;
  a->q[0]=ax?0:mid36(roster)+sign*EDGE;a->q[1]=ax?(sign>0?107:-4):50;a->v[ax]=sign*10;
  mj_forward(world,state);int hit=0;
  for(int k=0;k<200;k++){physics(1);hit|=railFlash[CUSTOM]>0;}
  assert(hit);
 }
 puts("Custom contact with each built-in racer and four rails OK");
 restartRound();
 for(int i=0;i<200;i++)physics(0);
 assert(a->work>0&&isfinite(a->work));
 printf("Live custom body: %d supports (bitset), %.2f J\n",a->feet,a->work);
 frozen=63;static Net before;before=model.l[6].net;
 for(int i=0;i<3;i++){beginBatch();assert(active==64);finishBatch();}
 assert(model.c[6].round==3&&model.c[5].round==0&&model.history[6].count==3&&memcmp(&before,&model.l[6].net,sizeof before));
 before=model.l[6].net;
 printf("Independent updates: %u; optimizer steps %d\n",model.c[6].round,model.l[6].updates);
 assert(persist());
 assert(edit36(6,&d,444,0)&&axes[6]==14&&model.c[6].round==0);
 assert(edit36(6,&t,999,0)&&model.c[6].round==3&&!memcmp(&before,&model.l[6].net,sizeof before));
 assert(edit36(6,NULL,22,0)&&roster==6&&world->nu==177);
 assert(edit36(6,&t,812,0)&&model.c[6].round==3);
 unsigned sum=digest(&model);saved=-1;initialize(717);
 assert(restore()&&sum==digest(&model));assert(edit36(0,NULL,333,1));
 assert(!memcmp(&before,&model.l[6].net,sizeof before));
 char path[96];snprintf(path,96,"%s-%016llx-v37.rbt",t.name,key34(&t));
 Design read;assert(parse34(path,&read)&&!memcmp(&read,&t,sizeof t));
 puts("Switch, detach, resume, RBT round trip OK");
 plan.body=6;plan.seconds=1;
 for(int j=0;j<8;j++){
  plan.surface=j;unsigned seed=597;Genes g=natural;mutateBody(&g,&seed);
  mjModel *m=terrainModel(6,g);
  assert(m&&m->nu==36);mj_deleteModel(m);
 }
 for(int j=0;j<3;j++){
  plan.kind=j;plan.pick[0]=0;plan.pick[1]=0;plan.pick[2]=0;plan.pick[3]=0;
  assert(prepare30(1));if(j){practice30(0);startHeat();}
  for(int k=0;k<3;k++){while(!advance30()){} assert(finishHeat()==(k==2));}
  clear30();
 }
 assert(!memcmp(&before,&model.l[6].net,sizeof before));
 puts("Custom robot in 8 terrains and 3 experiments OK");
 d.p[LEGS]=0;d.p[ARMS]=0;d.p[TAILS]=0;d.p[BLOCKS]=4;check34(d,6);
 d.p[LEGS]=9;d.p[LEGAXES]=3;d.p[ARMS]=2;d.p[TAILS]=1;check34(d,41);
 assert(edit36(6,&d,212,0));beginBatch();finishBatch();
 for(int i=0;i<100;i++)physics(0);
 assert(isfinite(bots[6].score)&&model.c[6].round==1);
 puts("Legless and max 41 outputs OK");
 twoWorlds=1; frozen=0; beginBatch();assert(active==127);finishBatch();assert(model.c[5].round==1&&model.c[6].round==2);
 nextSeconds=seconds=1;restartRound();for(int k=0;k<250;k++)advance(1);assert(model.races==1);
 FILE *invalid=fopen("bad.rbt","wb");assert(invalid);fputs("RL34 X\n0 -1 BAD",invalid);fclose(invalid);assert(!parse34("bad.rbt",&read));
 puts("7 simultaneous learners, 7-way race, invalid input rejection OK");
 releaseWorkers();mj_deleteData(state);mj_deleteModel(world);
}
