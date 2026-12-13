#include "brain.h"
#include "storage.h"
int main(void){
 if(!loadAll(999)||!restore())return 2;
 double sum[4]={0};
 for(int j=0;j<=10;j++){
 restartRound();newStart(!j);
 for(int i=0;i<4;i++)shown[i]=model.l[i].champ;
 for(int t=0;t<2500;t++)physics(true);
 printf("%u;%d",model.it,j);
 for(int i=0;i<4;i++){double y=bots[i].q[1]; if(j)sum[i]+=y;printf(";%.3f",y);}puts("");}
 fprintf(stderr,"Update %u mean: ",model.it);
 for(int i=0;i<4;i++)fprintf(stderr,"%.3f ",sum[i]/10);fprintf(stderr,"\n");}
