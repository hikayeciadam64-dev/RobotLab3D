#include <assert.h>
#include "brain.h"
#include "storage.h"
int main(){
 assert(loadAll(999)&&allocation());initialize(999);assert(restore()&&model.version==25001);
 static Save old;FILE *f=fopen("ppo24-A.bin","rb");assert(f);
 assert(fread(&old,offsetof(Save,history),1,f)==1);fclose(f);
 for(int i=0;i<4;i++){
  assert(!memcmp(&model.l[i],&old.l[i],4*sizeof(Net)));
  assert(model.l[i].updates==old.l[i].updates&&model.c[i].round==old.c[i].round);
 }
 assert(frozen==old.lock);puts("V24 migration: live, record, Adam, locks and PPO counters preserved");
 frozen=0;beginBatch();finishBatch();
 static Save before,after;before=model;
 for(int i=0;i<4;i++){
  model.history[i].watermark=101;model.c[i].stale=2*patience[i]-1;
  model.l[i].stage=0;model.l[i].pass=2;
 }
 before=model;
 beginBatch();finishBatch();after=model;
 model=before;
 for(int i=0;i<4;i++)memset(&model.l[i].champ,0,sizeof(Net));
 beginBatch();finishBatch();
 int promoted=0;
 for(int i=0;i<4;i++){
  Learner *l=model.l+i;
  assert(l->updates>before.l[i].updates&&l->updates==after.l[i].updates);
  assert(!memcmp(&l->net,&after.l[i].net,3*sizeof(Net)));
  assert(l->stage==after.l[i].stage&&model.c[i].rng==after.c[i].rng);
  promoted+=l->stage==1;
 }
 assert(promoted);printf("Stage changes %d. Different records -> identical live weights, Adam and RNG for all four.\n",promoted);
 model=before;
 for(int i=0;i<4;i++)model.l[i].pass=0;
 beginBatch();finishBatch();
 for(int i=0;i<4;i++){
  assert(model.c[i].stale==2*patience[i]);assert(model.l[i].updates>before.l[i].updates);
  assert(stepsPerSecond[i]>0&&model.history[i].count==2);
  assert(exploration(i,1,1000)==exploration(i,1,patience[i]));
 }
 puts("All four cross old reset thresholds without rollback; exploration bounded.");
 assert(persist());unsigned d=digest(&model);saved=-1;initialize(888);
 assert(restore()&&digest(&model)==d);puts("V25 models and statistics reloaded exactly.");
 releaseWorkers();
}
