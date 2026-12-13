#include <assert.h>
#include "brain.h"
#include "storage.h"
int main(){
 assert(loadAll(999)&&allocation());
 initialize(999);if(restore()||saveError)return 2;
 for(int i=0;i<3;i++){beginBatch();assert(active==63);finishBatch();}
 assert(model.it==18);assert(persist());unsigned old=digest(&model);
 beginBatch();finishBatch();assert(persist());
 unsigned current=digest(&model);
 assert(current!=old);saved=-1;memset(&model,0,sizeof model);
 assert(restore()&&digest(&model)==current);
 printf("6 workers, PPO, load and save OK (%zu bytes)\n",sizeof model);
 FILE *bad=fopen(slots[saved],"wb");assert(bad);fputs("broken",bad);fclose(bad);
 saved=-1;assert(restore()&&digest(&model)==old);
 printf("damaged latest slot -> previous model restored OK\n");
 for(int j=0;j<TOTAL;j++)shown[j]=model.l[j].champ;
 for(int t=0;t<2500;t++)advance(true);
 assert(model.races==1);model.races=0;memset(model.results,0,sizeof model.results);assert(old==digest(&model));
 printf("race did not modify training state OK\n");
 double results[3][TOTAL];
 for(int j=0;j<3;j++){
 restartRound();newStart(j!=2);
 for(int t=0;t<1000;t++)physics(true);
 for(int i=0;i<TOTAL;i++)results[j][i]=bots[i].q[1];}
 assert(!memcmp(results[0],results[1],sizeof results[0]));
 assert(memcmp(results[0],results[2],sizeof results[0]));
 restartRound();for(int t=0;t<1000;t++)physics(false);
 double first=bots[0].q[1];restartRound();for(int t=0;t<1000;t++)physics(false);
 assert(fabs(first-bots[0].q[1])>1e-6);
 puts("Fixed test identical; variable start and live exploration changed trajectories OK");
 releaseWorkers();mj_deleteData(state);mj_deleteModel(world);
}
