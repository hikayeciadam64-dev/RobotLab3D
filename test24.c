#include <assert.h>
#include "brain.h"
#include "storage.h"
int main(){
 assert(loadAll(1234)&&allocation());
 initialize(1234);assert(!restore()&&!saveError&&!model.it);
 static Save fresh;fresh=model;
 initialize(1236);
 for(int i=0;i<4;i++)assert(memcmp(&fresh.l[i].net,&model.l[i].net,sizeof(Net)));
 initialize(1234);
 puts("Fresh with V23 saves present, distinct random initial policies");
 for(int i=0;i<4;i++){
  Agent *a=bots+i;Net zero={0};Sample s;
  a->down=true;a->reason=2;a->q[0]+=.5;
  for(int k=0;k<3;k++){
   state->time=2.5*k;
   action(bots,i,&zero,&s,0,1,1,k);
   for(int j=0;j<a->nu;j++)assert(state->ctrl[a->first+j]==0);
  }
  for(int n=0;n<a->nu;n++){
   head(&zero,n)[WIDTH]=.1;
   action(bots,i,&zero,&s,0,1,1,2);
   for(int j=0;j<a->nu;j++)assert((state->ctrl[a->first+j]!=0)==(j==n));
   head(&zero,n)[WIDTH]=0;
  }
  printf("%s direct actuator outputs %d, zero policy neutral even down and off center\n",names[i],a->nu);
 }
 restartRound();
 for(int n=1;n<=20;n++){
  beginBatch();finishBatch();
  if(n==1||n%5==0){
   printf("Update %d (stage, champion test distance m, support) ",n);
   for(int i=0;i<4;i++){
    Learner *l=model.l+i;assert(model.c[i].round==n);
    assert(memcmp(&fresh.l[i].net,&l->net,sizeof(Net)));
    printf("%s %d %.3f %.2f  ",names[i],l->stage,l->dist,l->up);
    for(int j=0;j<schools[i].m->nv;j++)assert(schools[i].d->qfrc_applied[j]==0);
   }puts("");fflush(stdout);
  }
 }
 frozen=7;assert(persist());unsigned d=digest(&model);
 initialize(987);saved=-1;assert(restore()&&digest(&model)==d);
 beginBatch();assert(active==8);finishBatch();assert(model.c[3].round==21);
 for(int i=0;i<3;i++)assert(model.c[i].round==20);
 puts("V24 reload and independent locks OK");releaseWorkers();
}
