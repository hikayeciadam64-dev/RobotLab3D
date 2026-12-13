#include <assert.h>
#include "brain.h"
#include "storage.h"
int main(){
 if(!loadAll(789)||!allocation()){puts(errorMsg);return 1;}
 initialize(789);Agent *a=bots+SNAKE;
 printf("world %d axes %d positions, COM %.8f, gap %.6f\n",world->nu,world->nq,position32(a)[1],portGap(state));
 assert(fabs(position32(a)[1])<1e-7&&fabs(portGap(state)-2.5)<1e-6);
 latch32(state,1);assert(!state->eq_active[0]);
 for(int i=0;i<11;i++)a->q[7+3*i+1]=3.14159265359/6;
 mj_forward(world,state);
 printf("ring gap %.7f\n",portGap(state));
 assert(portGap(state)<1e-6);latch32(state,0);assert(!state->eq_active[0]);
 latch32(state,1);assert(state->eq_active[0]);
 for(int k=0;k<250;k++)mj_step(world,state);
 printf("port error after 1 second %f\n",portGap(state));assert(portGap(state)<.04);
 latch32(state,-1);assert(!state->eq_active[0]);restartRound();
 assert(!state->eq_active[0]);assert(model.l[4].stage==1);
 assert(SNAKE==4);
 for(int k=0;k<150;k++)physics(false);
 assert(a->feet&&!a->falls&&!a->ground&&a->power>0);
 printf("self contact and support, roll/pitch/yaw and latch on/off OK\n");
 for(int i=0;i<4;i++){
  restartRound();a->q[0]=bots[i].q[0]-.65;a->v[0]=4;mj_forward(world,state);int touched=0;
  for(int t=0;t<80;t++){physics(true);touched|=flash[i][4];}
  printf("%s hit %d\n",names[i],touched);assert(touched);
 }
 puts("All four snake vs robot collisions OK");
 restartRound();a->q[1]+=99.90;mj_forward(world,state);assert(distanceNow(4)<100&&a->q[1]>100);int order[TOTAL],rank[TOTAL];standings(order,rank);assert(rank[4]==1);
 a->v[1]=6;for(int j=0;j<10;j++)physics(true);assert(a->finished&&distanceNow(4)==100);
 puts("Finish and standings based on snake COM OK");
 frozen=47;Net prior=model.l[4].net;double peak=-100;
 for(int i=0;i<35;i++){
  beginBatch();assert(active==16);finishBatch();
  assert(model.c[4].round==i+1&&model.c[0].round==0);
  assert(isfinite(model.l[4].dist));peak=fmax(peak,model.l[4].dist);
  if(i%5==4)printf("PPO %d, last %.4f m, peak %.4f m\n",i+1,model.l[4].dist,peak);
 }
 assert(memcmp(&prior,&model.l[4].net,sizeof prior)&&model.l[4].updates>0);
 releaseWorkers();mj_deleteData(state);mj_deleteModel(world);
}
