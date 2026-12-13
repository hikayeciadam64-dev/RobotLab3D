#include <assert.h>
#include "brain.h"
#include "storage.h"
#ifdef GRU_BUILD
static float obs[3][DIM];
static float loss(Net *p,Net *grad){
 Cache c[3];float init[MEM]={0},dh[MEM]={0},dy[OUT]={0};
 for(int i=0;i<3;i++)forwardGRU(p,obs[i],i?c[i-1].out:init,c+i,c[i].o,37);
 if(grad){
  dy[0]=1;
  for(int i=2;i>=0;i--){backGRU(p,grad,obs[i],c+i,dy,dh,37);dy[0]=0;}
 }
 return c[2].o[0];
}
static void checkGrad(void){
 static Net g;Net *p=&model.l[0].net;
 for(int i=0;i<3;i++)for(int j=0;j<DIM;j++)obs[i][j]=sinf(i*13+j*.21f);
 loss(p,&g);
 int bounds[]={0,WIDTH*DIM,WIDTH*DIM+MEM*FAN,WIDTH*DIM+2*MEM*FAN,BASE,SIZE};
 for(int k=0;k<5;k++){
  int at=bounds[k];for(int j=at;j<bounds[k+1];j++)if(fabs(g.w[j])>fabs(g.w[at]))at=j;
  float old=p->w[at],eps=.003;
  p->w[at]=old+eps;float a=loss(p,NULL);p->w[at]=old-eps;float b=loss(p,NULL);p->w[at]=old;
  float num=(a-b)/(2*eps);
  printf("block %d derivative %.8f numerical %.8f\n",k,g.w[at],num);
  assert(fabs(num-g.w[at])<.00001+.01*fabs(num)&&fabs(num)>1e-7);
 }
}
#endif
int main(){
 assert(loadAll(555)&&allocation());initialize(555);
#ifdef GRU_BUILD
 assert(!restore()&&!saveError);checkGrad();
 for(int i=0;i<TOTAL;i++)assert(model.c[i].round==0);
#else
 assert(restore()&&model.version==25001);puts("Standard: V25 loaded");
#endif
 frozen=0;static Save before,serial;before=model;
 for(int k=0;k<2;k++){
  model=before;twoWorlds=k;
  double start=monotonicSeconds();beginBatch();finishBatch();
  printf("%d concurrent environments: %.3f seconds\n",TOTAL*(1+k),monotonicSeconds()-start);
  for(int i=0;i<TOTAL;i++){
   assert(schools[i].parallelFrames>0&&schools[i].second!=schools[i].d);
   assert(memcmp(&model.l[i].net,&before.l[i].net,sizeof(Net)));
   assert(model.c[i].practices==before.c[i].practices+4);
  }
  if(!k)serial=model;else assert(!memcmp(&model,&serial,sizeof model));
 }
 puts("Identical training result with 6 and 12 environments");
 restartRound();for(int i=0;i<200;i++)physics(1);
 for(int i=0;i<TOTAL;i++){
  Agent *a=bots+i;
  assert(a->work>0&&isfinite(a->power)&&isfinite(a->rewardRate)&&a->force>=0);
#ifdef GRU_BUILD
  assert(dot(a->memory,a->memory,MEM)>0);
#endif
 }
 restartRound();
 for(int i=0;i<TOTAL;i++)assert(!bots[i].work&&!bots[i].memory[0]);
 puts("Telemetry finite. Reset clears episodic state.");
 releaseWorkers();
}
