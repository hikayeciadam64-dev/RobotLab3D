#include <assert.h>
#include "brain.h"
#include "storage.h"
int main(){
 assert(loadAll(999));initialize(999);
 for(int i=0;i<TOTAL;i++)assert(bots[i].q[0]==spawnX(i,2.5));
 printf("Lane centers OK\n");
 for(int i=0;i<TOTAL;i++){
 for(int j=0;j<4;j++){
  restartRound();Agent *a=bots+i;int ax=j/2,sgn=j%2?1:-1;
  a->q[0]=ax?0:sgn*EDGE;a->q[1]=ax?(sgn>0?107:-3.25):50;a->v[ax]=sgn*10;
  mj_forward(world,state);int hit=0;
  for(int k=0;k<450;k++){
   physics(true);
   hit|=railFlash[i]>0;
   assert(fabs(a->q[0])<EDGE+1.31&&a->q[1]>-6.31&&a->q[1]<108.31);
  }
  assert(hit);
 }
 printf("%s all four wall impacts OK\n",names[i]);}
}
