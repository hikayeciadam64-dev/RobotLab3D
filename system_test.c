#include "brain.h"
#include "storage.h"
#include <assert.h>
int main(){
 assert(loadAll(999)&&allocation());initialize(999);assert(restore());
 static V15 old;
 FILE *f=fopen(slots[saved],"rb");assert(f&&fread(&old,sizeof old,1,f)==1);fclose(f);
 assert(old.version==15001&&model.version==23001&&frozen==0);
 for(int i=0;i<3;i++){
 assert(!memcmp(&old.l[i].champ,&model.l[i].champ,sizeof(Net)));
 assert(!memcmp(&old.l[i].net,&model.l[i].net,sizeof(Net)));
 assert(old.c[i].round==model.c[i].round);}
 puts("V15 migration: matching live and champion weights for the 3 retained robots");
 frozen=4;beginBatch();assert(active==11);finishBatch();
 assert(!memcmp(old.c+2,model.c+2,sizeof(Course))&&!memcmp(old.l+2,model.l+2,sizeof(Learner)));
 puts("Frozen beetle: all optimizer, policy and recovery bytes preserved");
 assert(persist());saved=-1;assert(restore()&&frozen==4);
 for(int i=0;i<4;i++)shown[i]=model.l[i].champ;
 for(int t=0;t<100;t++)physics(true);
 for(int i=0;i<4;i++)if(i!=2){
 Agent *a=bots+i;double total=0;for(int k=0;k<4;k++)total+=a->load[k];
 printf("%s support %.2f body weights, COM offset %.3f %.3f\n",names[i],total,a->cx,a->cy);
 assert(isfinite(a->cx)&&isfinite(a->cy)&&total>0);}
 for(int j=0;j<57;j++){
 timer=ROUND_STEPS-1;bots[j%4].finished=true;advance(true);}
 assert(model.races==57);
 for(int j=7;j<57;j++)for(int i=0;i<4;i++)assert(model.results[j%50][i]==(j%4==i));
 puts("50-race history rollover OK");
 releaseWorkers();}
