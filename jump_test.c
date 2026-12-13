#include "brain.h"
#include <assert.h>
int main(){
 assert(loadAll(999));initialize(999);
 for(int i=0;i<4;i++)assert(!startJump(bots+i));
 for(int t=0;t<85;t++)physics(true);
 double z[4],peak[4]={0};int air[4]={0};
 for(int i=0;i<4;i++){z[i]=bots[i].q[2];assert(startJump(bots+i));}
 for(int t=0;t<220;t++){
 physics(true);
 for(int i=0;i<4;i++){
 Agent *a=bots+i;
 peak[i]=fmax(peak[i],a->q[2]-z[i]);
 if(!a->feet&&a->q[2]>z[i]+.035)air[i]++;
 }}
 for(int i=0;i<4;i++)assert(peak[i]>.035&&air[i]>5&&bots[i].standing&&!bots[i].rest);
 for(int i=0;i<4;i++)printf("%s rise %.3fm flight %.3fs upright %d rest %d\n",names[i],peak[i],air[i]*H,bots[i].standing,bots[i].rest);
}
