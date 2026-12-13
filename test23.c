#include "brain.h"
#include "storage.h"
#include <assert.h>
int main(){
 assert(loadAll(999)&&allocation());initialize(999);
 static Save old;FILE *f=fopen("ppo22-A.bin","rb");
 assert(f&&fread(&old,sizeof old,1,f)==1);fclose(f);
 assert(old.version==22001&&restore()&&model.version==23001&&frozen==old.lock);
 for(int i=0;i<4;i++){
  assert(!memcmp(&old.l[i].champ,&model.l[i].champ,sizeof(Net)));
  assert(!memcmp(&old.l[i].net,&model.l[i].net,sizeof(Net)));
  assert(!memcmp(old.c+i,model.c+i,sizeof(Course)));
 }
 puts("V22 -> V23 all policies, counters, locks preserved");
 printf("100m estimated horizons %d %d %d %d\n",durationFor(7,65./120),durationFor(7,100./75),durationFor(7,100./27),durationFor(7,.25));
 assert(durationFor(7,65./120)==208&&durationFor(7,100./75)==84&&durationFor(7,100./27)==32&&durationFor(7,.25)==240);
 Result x={.clean=1,.seconds=180},y={.clean=1,.seconds=200};
 assert(improves(x,y)&&!improves(y,x));x.clean=0;assert(!improves(x,y));
 puts("Faster clean finish preferred, failed candidate rejected");
 model.c[3].span=240;model.c[3].goal=7;model.l[3].stage=2;model.c[3].stale=11;
 frozen=7;assert(persist());saved=-1;assert(restore()&&model.c[3].span==240);
 beginBatch();assert(active==8);finishBatch();
 printf("240s PPO update, bird %u -> %u stale %u\n",old.c[3].round,model.c[3].round,model.c[3].stale);
 assert(model.c[3].round==old.c[3].round+1);
 if(model.c[3].stale==12){
  assert(!memcmp(&old.l[3].champ,&model.l[3].champ,sizeof(Net)));
  assert(memcmp(&model.l[3].champ,&model.l[3].net,sizeof(Net)));
  puts("Stagnation triggered exploration, champion intact.");
 }
 printf("Test dist %.2f, changes %u, merit %.3f\n",model.l[3].dist,model.c[3].changes,model.l[3].best);
 model.c[3].span=4;
 int explored=0;
 for(int z=0;z<12&&!explored;z++){
  Net elite=model.l[3].champ;model.c[3].stale=11;beginBatch();finishBatch();
  if(model.c[3].stale==12){
   assert(!memcmp(&elite,&model.l[3].champ,sizeof(Net)));
   assert(memcmp(&elite,&model.l[3].net,sizeof(Net)));
   explored=1;puts("Forced plateau: new live policy, unchanged champion.");
  }
 }
 assert(explored);
 assert(persist());saved=-1;assert(restore());releaseWorkers();
}
