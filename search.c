#include "brain.h"
int main(){
 if(!loadAll(999)||!allocation())return 1;initialize(999);
 for(int i=0;i<4;i++){if(i==2)continue;
 School *w=schools+i;w->c=model.c[i];w->l.stage=1;w->gain=1.85;w->smooth=1;w->gap=1.5;
 double best=-1;Net alt;unsigned seed=387;
 for(int j=0;j<140;j++){unsigned old=seed;rhythm(&alt,i,&seed);
 Result r=trial(i,w,&alt,0,100,0,0);
 if(r.clean&&r.dist>best){Result v=trial(i,w,&alt,0,100,0,6),u=trial(i,w,&alt,0,250,0,7);
 if(v.clean&&u.clean&&u.dist>=r.dist*.55-.04){best=r.dist;printf("%s %d seed %u %.3f steps %d up %.2f other %.2f %.2f\n",names[i],j,old,best,r.steps,r.up,v.dist,u.dist);fflush(stdout);}}
 }}}
