#include "brain.h"
#include "storage.h"
#include <assert.h>
static void demo(int noisy,int seconds){
 restartRound();newStart(false);
 for(int i=0;i<4;i++)shown[i]=noisy?model.l[i].net:model.l[i].champ;
 Agent *a=bots+3;
 for(int t=0;t<seconds*250;t++){
  physics(!noisy);
  if(t%7500==7499||t==seconds*250-1)
   printf("PPO %u live %d at %d s: %.2f m, x %.2f m, %d landings, floor %.2f s, contacts %d, cycle %.3f s\n",model.c[3].round,noisy,(t+1)/250,a->q[1],a->q[0],a->steps,H*a->ground,hits,H*a->style[0]);
 }
 fflush(stdout);}
int main(){
 assert(loadAll(999)&&allocation());initialize(999);assert(restore());
 static Save before;before=model;frozen=7;
 demo(0,60);demo(1,30);
 for(int n=0;n<12;n++){beginBatch();finishBatch();}
 for(int i=0;i<3;i++)assert(!memcmp(model.l+i,before.l+i,sizeof(Learner))&&!memcmp(model.c+i,before.c+i,sizeof(Course)));
 frozen=before.lock;assert(persist());saved=-1;assert(restore());
 demo(0,30);demo(1,30);releaseWorkers();
}
