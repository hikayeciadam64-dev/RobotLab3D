#include "brain.h"
#include "storage.h"
#include <assert.h>
int main(){
 assert(loadAll(999)&&allocation());initialize(999);assert(restore());
 static Learner keep;keep=model.l[2];frozen=6;
 printf("Old update %u, lane spacing %.2f m\n",model.it,startGap);
 for(int n=0;n<7;n++){beginBatch();finishBatch();}
 assert(!memcmp(&keep,&model.l[2],sizeof keep));
 for(int i=0;i<4;i++)shown[i]=model.l[i].champ;
 for(int j=0;j<3;j++){
 restartRound();newStart(!j);
 for(int t=0;t<7500;t++)physics(true);
 printf("30s trial %d, contacts %d\n",j,hits);
 for(int i=0;i<4;i+=3){
 Agent *a=bots+i;
 printf("%s forward %.2f m lateral %.2f m support changes %d floor %.3f s\n",names[i],a->q[1],a->q[0]-(i-1.5)*2.5,a->steps,H*a->ground);}
 fflush(stdout);}
 releaseWorkers();}
