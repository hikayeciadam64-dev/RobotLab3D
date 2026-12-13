// Native MuJoCo tests. Use a temporary copy of the XML assets.
#include <assert.h>
#include "brain.h"
#include "storage.h"
int main(int argc,char **argv){
 if(!loadAll(611)||!allocation()){puts(errorMsg);return 1;}
 unsigned seed=argc>1?atoi(argv[1]):611;
 initialize(seed);Agent *a=bots+ORB;School *w=schools+ORB;
 assert(w->m->nu==3&&w->m->njnt==4);
 for(int k=0;k<3;k++){
  int j=w->m->actuator_trnid[2*k];
  assert(j>0&&w->m->jnt_type[j]==mjJNT_SLIDE);
 }
 for(int k=0;k<1000;k++)mj_step(w->m,w->d);
 printf("4 s neutral control drift %.8f m\n",hypot(w->d->qpos[0]+2.5,w->d->qpos[1]));
 assert(hypot(w->d->qpos[0]+2.5,w->d->qpos[1])<.005);
 for(int k=0;k<ORB;k++){
  restartRound();a->q[0]=bots[k].q[0];a->q[1]=-2;a->v[1]=7;
  mj_forward(world,state);int hit=0;
  for(int t=0;t<160;t++){physics(true);hit|=flash[k][ORB];}
  assert(hit);
 }
 puts("Contact vs all 5 other bodies OK");
 restartRound();a->q[1]=99.95;a->v[1]=7;mj_forward(world,state);
 for(int t=0;t<8;t++)physics(true);
 int order[TOTAL],rank[TOTAL];standings(order,rank);
 assert(a->finished&&rank[ORB]==1&&distanceNow(ORB)==100);
 puts("Rank and 100m finish OK");
 restartRound();frozen=31;Net prior=model.l[ORB].net;
 double peak=-1e9;
 for(int j=1;j<=(argc>2?atoi(argv[2]):40);j++){
  beginBatch();assert(active==32);finishBatch();
  assert(model.c[ORB].round==j&&model.c[4].round==0);
  Learner *l=model.l+ORB;
  assert(isfinite(l->dist)&&isfinite(l->best));
  peak=fmax(peak,l->dist);
  if(j%10==0||j==1)printf("Seed %u update %d, eval distance %.3f m, peak %.3f m, next trial %ds\n",seed,j,l->dist,peak,model.c[ORB].span);
 }
 assert(memcmp(&prior,&model.l[ORB].net,sizeof prior)&&model.l[ORB].updates>0);
 restartRound();shown[ORB]=model.l[ORB].champ;
 for(int t=0;t<15000&&!a->finished;t++)physics(true);
 printf("60s mixed arena, orb %.3f m, work %.2f J, elapsed %.3f s, collisions %d\n",distanceNow(ORB),a->work,a->ticks*H,hits);
 assert(a->work>0&&!a->falls&&isfinite(a->work));
 releaseWorkers();mj_deleteData(state);mj_deleteModel(world);
}
