#include "brain.h"
#include "storage.h"
#include <assert.h>
int main(){
 assert(loadAll(999));initialize(999);assert(restore());
 for(int i=0;i<4;i++)shown[i]=model.l[i].champ;
 model.l[3].stage=2;
 for(int k=0;k<=1;k++){
 steerGain=k*.30;
 for(int j=-1;j<=1;j++){
 restartRound();Agent *a=bots+3;
 a->q[3]=cos(.06*j);a->q[6]=sin(.06*j);mj_forward(world,state);
 double peak=0;
 for(int t=0;t<15000;t++){physics(true);peak=fmax(peak,fabs(a->q[0]-3.75));if(a->rest)break;}
 printf("%+.2f yaw %d meter %.2f drift %.2f rest %d hits %d\n",steerGain,j,a->q[1],peak,a->rest,hits);fflush(stdout);
 }}
}
