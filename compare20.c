#include "brain.h"
#include "storage.h"
#include <stdlib.h>
int main(int argc,char **argv){
 if(!loadAll(999)||!allocation())return 1;
 initialize(999);
 School *w=schools+3;w->c=model.c[3];w->l.stage=2;w->gain=1.85;w->smooth=1;w->gap=2.5;
 for(int k=atoi(argv[1]);k<STYLE_COUNT;k+=4){
 Net net=model.l[3].champ;memcpy(trajectory(&net),hopStyles[k],sizeof hopStyles[k]);
 double min=999,avg=0;
 for(int run=5;run<=7;run++){
 Result r=trial(3,w,&net,0,750,0,run);
 if(!r.clean){min=-1;break;}
 avg+=r.dist/3;min=fmin(min,r.dist);
 }
 printf("%d %.2f %.2f\n",k,min,avg);fflush(stdout);}
}
