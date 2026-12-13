// Native simulation tests, run in a temporary folder.
#include <assert.h>
#include <time.h>
#include "brain.h"
#include "storage.h"
#include "field.h"
#include "profiles34.h"
int main(){
 setbuf(stdout,NULL);assert(loadAll(123)&&allocation());initialize(535);
 Design t=sample34;
 for(int j=6;j<10;j++){
  t.p[LEGS]=9;t.p[ARMS]=2;t.p[BLOCKS]=4;t.p[TAILS]=1;
  t.name[3]='A'+j;t.p[KNEE36]=j;t.p[SPLAY36]=34;t.p[SOLE36]=140;
  assert(edit36(j,&t,38,0)&&axes[j]==41);
 }
 assert(world->nu==341);
 for(int i=6;i<10;i++){
  assert(world->geom_contype[world->body_geomadr[bots[i].root]]==(1<<(i+1)));
  restartRound();Agent *a=bots+i;
  a->q[0]=bots[i==9?6:9].q[0];a->q[1]=-1.9;a->v[1]=12;mj_forward(world,state);int hit=0;
  int k=i==9?6:9;
  for(int j=0;j<130;j++){physics(true);hit|=flash[i<k?i:k][i<k?k:i];}
  assert(hit);
 }
 puts("Four 41-motor custom racers, pair collisions OK");
 for(int i=0;i<roster;i++){
  for(int s=-1;s<2;s+=2){
   restartRound();Agent *a=bots+i;
   a->q[0]=s*15.;a->q[1]=45;a->v[0]=s*10;
   mj_forward(world,state);int hit=0;
   for(int j=0;j<240;j++){physics(true);hit|=railFlash[i]>0;assert(fabs(a->q[0])<16.4);}
   assert(hit&&a->offCost>0);
  }
 }
 puts("All 10 racers hit both expanded side rails and incur off-track penalties");
 static double coords[500];assert(world->nq<500);
 restartRound();for(int k=0;k<280;k++)physics(1);
 memcpy(coords,state->qpos,world->nq*sizeof(double));
 t.p[CROWN36]=3;t.p[TINT34]=9;t.p[ACCENT36]=6;t.p[TRIM36]=2;t.p[PATTERN36]=4;t.p[EYES36]=2;
 assert(edit36(9,&t,444,0));restartRound();for(int k=0;k<280;k++)physics(1);
 assert(!memcmp(coords,state->qpos,world->nq*sizeof(double)));
 puts("Identical qpos after 280 simulation steps with cosmetic changes");
 for(int j=0;j<5;j++){
  int i=5+j;plan.body=i;plan.seconds=1;plan.kind=0;
  for(int k=0;k<4;k++)plan.pick[k]=0;
  assert(prepare30(1));
  for(int k=0;k<3;k++){while(!advance30()){}assert(finishHeat()==(k==2));}
  clear30();
 }
 releaseWorkers();mj_deleteData(state);mj_deleteModel(world);
}
