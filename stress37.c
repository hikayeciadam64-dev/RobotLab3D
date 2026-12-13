// Run only with temporary files. All design slots occupied and extra geometry active.
#include <time.h>
#include <assert.h>
#include "brain.h"
#include "storage.h"
#include "field.h"
#include "profiles34.h"
static Kit37 set37(int id){
 Kit37 k={0};
 for(int j=0;j<EXTRA37;j++){
  Piece37 p={{0},j%4,{(j%6-3)*46,(j/6-2)*43,250},{30,30,28},{0,5,j*5},j%12,8};
  strcpy(p.base,id==SNAKE?"seg0":id==ORB?"shell":id<CUSTOM?"torso0":"core0");k.part[k.count++]=p;
 }
 return k;
}
int main(void){
 assert(loadAll(321)&&allocation());initialize(972);
 Kit37 all[TOTAL];
 for(int i=0;i<TOTAL;i++)all[i]=set37(i);
 assert(applySet37(all,333));
 for(int i=6;i<10;i++){
  Design d=sample34;d.p[LEGS]=9;d.p[ARMS]=2;d.p[BLOCKS]=4;d.p[TAILS]=1;
  d.name[3]='a'+i;d.kit=set37(i);
  assert(edit36(i,&d,334,0));
 }
 assert(world->nu==341&&world->nmesh==60);
 int n=0;
 for(int j=1;j<world->ngeom;j++)if(world->geom_group[j]==4)n++;
 assert(n==240&&fabs(distanceNow(SNAKE))<1e-6);
 for(int i=0;i<10;i++){
  mjModel *m=terrainModel(i,natural);
  assert(m&&m->nmesh==6);mj_deleteModel(m);
 }
 for(int j=0;j<40;j++)physics(1);
 for(int k=0;k<world->nq;k++)assert(isfinite(state->qpos[k]));
 assert(persist());unsigned hash=digest(&model);
 releaseWorkers();mj_deleteData(state);mj_deleteModel(world);
 saved=-1;assert(loadAll(14)&&allocation());initialize(18);
 assert(restore()&&digest(&model)==hash&&edit36(0,NULL,33,1));
 assert(roster==10&&world->nmesh==60&&world->nu==341);
 for(int i=0;i<10;i++)assert((i<TOTAL?model.original[i].count:BODY36(i).kit.count)==24);
 puts("10 robots with 240 attachments, 341 motors and 60 triangular prisms. Arena, all terrain models, save and restart OK.");
 releaseWorkers();mj_deleteData(state);mj_deleteModel(world);
}
