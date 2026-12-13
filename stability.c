#include "brain.h"
#include "storage.h"
int main(){
 if(!loadAll(999)||!restore())return 1;
 for(int i=0;i<4;i++)shown[i]=model.l[i].champ;
 int clean[4]={0};double sum[4]={0};
 for(int j=0;j<10;j++){
 restartRound();newStart(false);
 for(int t=0;t<2500;t++)physics(true);
 for(int i=0;i<4;i++){
 Agent *a=bots+i;sum[i]+=a->q[1];clean[i]+=!a->rest&&!a->ground&&!a->gotUp&&a->standing;
 }}
 for(int i=0;i<4;i++)printf("%s PPO %u mean10s %.2f m clean %d/10\n",names[i],model.c[i].round,sum[i]/10,clean[i]);}
