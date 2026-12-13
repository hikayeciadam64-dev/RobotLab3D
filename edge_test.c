#include "brain.h"
#include "storage.h"
#include <assert.h>
int main(){
 assert(loadAll(999));initialize(999);assert(restore());assert(model.version==23001);
 printf("V16 model loaded: PPO %u\n",model.c[0].round);
 for(int i=0;i<4;i++){
 Agent *a=bots+i;reset(a);
 assert(inside(i,5)&&inside(i,-5)&&!inside(i,5.001)&&!inside(i,-5.001));
 grade(a,4.6,0,4.6,.2,0,true);assert(a->progress==.2);
 double old=a->score;
 for(int j=0;j<250;j++)grade(a,j?5.1:5,.2,5.1,.21,0,true);
 assert(fabs(a->offCost-5)<1e-7&&fabs(a->score-old+5)<1e-7&&a->progress==.2);
 grade(a,5.1,.21,4.8,.21,0,false);assert(fabs(a->offCost-5)<1e-7);
 grade(a,-5,0,-5.01,0,0,false);assert(fabs(a->offCost-8.008)<1e-7);
 a->q[0]=-5.01;assert(!eligible(i));reset(a);assert(!a->offCost);
 printf("%s: edges, 1s penalty, no rewards, reentry, second exit, rank and reset OK\n",names[i]);
 }}
