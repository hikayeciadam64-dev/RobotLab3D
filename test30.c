// Run only in an empty temporary directory containing copies of the XML assets. Test writes snapshots, CSV and evolution results.
#include <time.h>
#include <assert.h>
#include "brain.h"
#include "storage.h"
#include "field.h"
int main(){
 assert(loadAll(556)&&allocation());initialize(556);restore();
 unsigned original=digest(&model);
 for(int i=0;i<TOTAL;i++){
  loadArchive(i);capture30(i,1);assert(stored[i]>=1);
  plan.body=i;
  for(int k=0;k<8;k++){
   plan.surface=k;Genes g=natural;unsigned seed=9832;mutateBody(&g,&seed);
   mjModel *m=terrainModel(i,g);
   if(!m){puts(errorMsg);return 2;}
   assert(m->nu==axes[i]&&m->nq==schools[i].m->nq);
   if(k>=6)assert(m->ngeom>schools[i].m->ngeom);
   if(k==1)assert(m->geom_friction[0]<.1);
   if(k==4)assert(m->opt.gravity[1]<0);
   mj_deleteModel(m);
  }
 }
 puts("48 physical variants and snapshots OK");
 plan.seconds=1;plan.wind=1;plan.gravity=1;
 for(int kind=0;kind<3;kind++){
  plan.kind=kind;
  assert(prepare30(1));
  if(kind){assert(launch(0,practice30));joinJob(0);startHeat();}
  for(int k=0;k<3;k++){
   while(!advance30()){}
   assert(finishHeat()==(k==2));
  }
  assert(best30>=0&&best30<4);
  if(!kind)for(int j=1;j<4;j++)assert(racers[0].fitness==racers[j].fitness);
  if(kind==1)assert(memcmp(&racers[0].line.learner.net,&racers[1].line.learner.net,sizeof(Net)));
  if(kind==2){
   assert(parent30.generation&& !io30);
   assert(memcmp(&racers[1].line.body,&racers[0].line.body,sizeof(Genes)));
   unsigned hash=hash30(&parent30,sizeof parent30);
   assert(prepare30(1)&&hash==hash30(&parent30,sizeof parent30));
  }
  assert(digest(&model)==original);
 }
 unsigned first=library30[0][0].round;
 for(int k=1;k<=15;k++){model.c[0].round=250*k;capture30(0,0);}
 assert(stored[0]==KEEP&&library30[0][0].round==first&&library30[0][12].round==3750);
 puts("13 snapshot ring preserved first and newest");
 clear30();beginBatch();finishBatch();releaseWorkers();
 puts("Archive replay, seeded PPO, evolution, reload, standard state isolation and resume OK");
}
