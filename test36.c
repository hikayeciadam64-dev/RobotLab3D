#include <assert.h>
#include <time.h>
#include "brain.h"
#include "storage.h"
#include "field.h"
#include "profiles34.h"
static void shape36(void){
 int n=roster;
 assert(inside(0,mid36(n)-half36(n))&&!inside(1,mid36(n)+half36(n)+.02));
 for(int j=0;j<n;j++){
  int i=order34(j);
  assert(fabs(bots[i].q[0]-(mid36(n)-half36(n)+(j+.5)*LANE36))<1e-6);
  assert(fabs(distanceNow(i))<1e-5);
  mjModel *models[]={world,schools[i].m};
  for(int k=0;k<2;k++){
   mjModel *m=models[k];
   int l=mj_name2id(m,mjOBJ_GEOM,"rail_west"),r=mj_name2id(m,mjOBJ_GEOM,"rail_east");
   assert(fabs(m->geom_pos[3*l]+.25-(mid36(n)-half36(n)-1.3))<1e-6);
   assert(fabs(m->geom_pos[3*r]-.25-(mid36(n)+half36(n)+1.3))<1e-6);
  }
 }
 printf("%d lanes, %.1f m wide, %d geoms, %d motors. Start, rail, edge OK\n",n,half36(n)*2,world->ngeom,world->nu);
}
int main(void){
 setbuf(stdout,NULL);assert(loadAll(333)&&allocation());initialize(777);
 shape36();Design a=sample34;
 for(int j=0;j<4;j++){
  a.name[3]='A'+j;a.p[SPLAY36]=j*6;a.p[KNEE36]=j*5;a.p[SOLE36]=j*21;
  if(!edit36(roster,&a,917,0)){puts(errorMsg);return 1;}
  shape36();
 }
 for(int step=0;step<150;step++)physics(0);
 for(int i=6;i<10;i++){assert(isfinite(bots[i].work)&&bots[i].work>0);assert(bots[i].feet||bots[i].force||bots[i].ground);}
 twoWorlds=1;beginBatch();assert(active==1023);finishBatch();
 for(int i=0;i<10;i++)assert(model.c[i].round==1&&model.l[i].updates);
 puts("All 10 trained");
 static Net prev;prev=model.l[9].net;unsigned long long key=key34(&a);
 a.p[CROWN36]=3;a.p[TINT34]=5;a.p[EYES36]=2;a.p[ACCENT36]=4;
 assert(key34(&a)==key);mjModel *old=world;int oldtimer=timer;
 assert(edit36(9,&a,111,0)&&world==old&&timer==oldtimer&&!memcmp(&prev,&model.l[9].net,sizeof prev));
 char path[100];sprintf(path,"%s-%016llx-v37.rbt",a.name,key);Design read={0};
 assert(parse34(path,&read)&&!memcmp(&a,&read,sizeof read));puts("Visual-only updates, file IO and unchanged training OK");
 frozen=1<<9;assert(edit36(7,NULL,88,0)&&roster==9);shape36();
 assert(frozen==(1<<8)&&!memcmp(&prev,&model.l[8].net,sizeof prev));
 assert(edit36(8,NULL,88,0)&&roster==8);assert(edit36(8,&a,0,0)&&roster==9);
 assert(frozen==(1<<8)&&!memcmp(&prev,&model.l[8].net,sizeof prev));
 assert(persist());unsigned hash=digest(&model);releaseWorkers();mj_deleteData(state);mj_deleteModel(world);
 saved=-1;assert(loadAll(999)&&allocation());initialize(222);assert(restore()&&hash==digest(&model)&&edit36(0,NULL,1,1));
 assert(roster==9&&!memcmp(&prev,&model.l[8].net,sizeof prev));shape36();
 puts("Remove, reattach, archive, restore OK");
 plan.body=8;plan.seconds=1;
 for(int j=0;j<8;j++){plan.surface=j;mjModel *m=terrainModel(8,natural);assert(m);mj_deleteModel(m);}
 releaseWorkers();mj_deleteData(state);mj_deleteModel(world);
}
