#include <assert.h>
#include "brain.h"
#include "storage.h"
static void run(int n,int noisy){
 restartRound();newStart(true);for(int i=0;i<4;i++)shown[i]=model.l[i].champ;
 Agent *a=bots+3;int off=0;double peak=0;
 for(int t=0;t<n*250;t++){
 physics(!noisy);
 if(!a->feet&&a->q[2]>.39)off++;
 peak=fmax(peak,a->q[2]);}
 printf("PPO %u mode %d time %ds forward %.3fm drift %.3fm hops %d peak %.3fm airborne %.2fs floor %.3fs rest %d\n",model.c[3].round,noisy,n,a->q[1],a->q[0]-3.75,a->steps,peak,H*off,H*a->ground,a->rest);fflush(stdout);
}
int main(){
 assert(loadAll(999)&&allocation());initialize(999);assert(restore());
 assert(model.version==23001&&model.c[3].round==0);static Save prev;
 FILE *f=fopen(slots[saved],"rb");assert(f&&fread(&prev,sizeof prev,1,f)==1);fclose(f);
 for(int i=0;i<3;i++)assert(!memcmp(model.l+i,prev.l+i,sizeof(Learner))&&!memcmp(model.c+i,prev.c+i,sizeof(Course)));
 puts("3 other policies and optimizer states unchanged");assert(persist());saved=-1;
 assert(restore()&&saved<2);
 run(30,0);frozen=7;
 for(int j=0;j<12;j++){beginBatch();finishBatch();}
 run(30,0);run(10,1);releaseWorkers();}
