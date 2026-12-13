#include "brain.h"
#include "storage.h"
int main(int argc,char**argv){
 if(!loadAll(999)||!allocation())return 2;
 initialize(999);if(argc>1&&!restore())return 3;

 for(int c=0;c<=40;c++){
 if(c%10==0){
 restartRound();
 for(int i=0;i<4;i++)shown[i]=model.it?model.l[i].champ:model.l[i].net;
 for(int t=1;t<=2500;t++){physics(true);if(t==1000||t==2500){
 printf("%u  %.1fs",model.c[0].round,t*H);for(int i=0;i<4;i++)printf(" %d",model.l[i].stage);for(int i=0;i<4;i++)printf(" %+.2fm",bots[i].q[1]);puts("");fflush(stdout);}}
 if(c>0)persist();}
 if(c<40){beginBatch();finishBatch();}}
 releaseWorkers();}
