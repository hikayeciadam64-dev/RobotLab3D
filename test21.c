#include "brain.h"
#include "storage.h"
#include <assert.h>
int main(){
 assert(loadAll(999)&&allocation());initialize(999);assert(restore());
 assert(model.version==22001&&model.l[3].stage==0);
 static Save before;before=model;frozen=7;
 Agent a={0};double u[29];a.lesson=1;a.feet=1;a.phase=90;a.style[15]=20;
 for(int k=0;k<15;k++)sparrowDrive(&a,u);
 assert(u[0]!=0&&u[11]==0);puts("Independent leg delay and single support OK");
 for(int n=0;n<12;n++){
  int stage=model.l[3].stage;beginBatch();finishBatch();
  Learner *l=model.l+3;
  printf("%d -> %d  pass %d  %.3fm  support %.2f\n",stage,l->stage,l->pass,l->dist,l->up);
  if(n==0||stage!=l->stage||n==11){
   restartRound();newStart(false);for(int i=0;i<4;i++)shown[i]=model.l[i].champ;
   int sec=n==11?30:4;
   for(int t=0;t<250*sec;t++)physics(true);
   Agent *b=bots+3;printf("Arena stage %d %ds %.3f m %d hops floor %.3f s\n",l->stage,sec,b->q[1],b->steps,H*b->ground);
   if(!l->stage)assert(!b->steps);
  }
  fflush(stdout);
 }
 assert(model.l[3].stage==2);
 for(int i=0;i<3;i++)assert(!memcmp(model.l+i,before.l+i,sizeof(Learner))&&!memcmp(model.c+i,before.c+i,sizeof(Course)));
 frozen=before.lock;assert(persist());unsigned d=digest(&model);saved=-1;assert(restore()&&digest(&model)==d);
 puts("Other learners unchanged; V21 reload OK");releaseWorkers();
}
