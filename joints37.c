#include <assert.h>
#include <time.h>
#include "brain.h"
#include "storage.h"
#include "field.h"
#include "profiles34.h"
static int geom(mjModel *m,const char *name){
 for(int j=1;j<m->ngeom;j++)if(!strcmp(mj_id2name(m,mjOBJ_GEOM,j),name))return j;
 assert(!"missing geometry");return 0;
}
static double rel(mjModel *m,mjData *p,const char *name){
 mj_forward(m,p);return p->geom_xpos[3*geom(m,name)+2]-p->qpos[2];
}
int main(void){
 assert(loadAll(145)&&allocation());initialize(900);
 School *w=schools;
 double f=rel(w->m,w->d,"0_foot0"),other=rel(w->m,w->d,"0_foot1");
 Kit37 kit={.ns=2,.count=1,.part={{"foot0",0,{0,0,-105},{240,290,60},{0,0,0},6,200}},.sizes={{"upper0",{130,100,150}},{"lower0",{120,100,160}}}};
 assert(applyKit37(0,&kit,43));w=schools;
 double shift=.27846*.5+.26095*.6;
 assert(fabs(rel(w->m,w->d,"0_foot0")-f+shift)<1e-6);
 assert(fabs(rel(w->m,w->d,"0_foot1")-other)<1e-6);
 assert(fabs(w->m->geom_size[3*geom(w->m,"0_upper0")]-.1188096*1.30)<1e-6);
 int g=geom(w->m,"0_add00_foot0");
 assert(w->m->geom_bodyid[g]==w->m->geom_bodyid[geom(w->m,"0_foot0")]);
 assert(fabs(floor37(w->m,w->d,g)-.002)<1e-6);
 assert(fabs(floor37(world,state,geom(world,"0_add00_foot0"))-.002)<1e-6);
 int touches=0;
 Agent a={.dog=0,.p=w->d,.m=w->m,.root=1,.q=w->d->qpos,.v=w->d->qvel};
 for(int k=0;k<120;k++){
  mj_step(w->m,w->d);contact(&a);
  if(a.feet&1)touches++;
 }
 assert(touches>0);
 printf("Atlas foot 0 shifted %.3f mm, foot 1 unchanged. Attached sole detected for %d steps.\n",shift*1000,touches);
 Design d=sample34;assert(edit36(6,&d,12,0));
 w=&schools[6];double before=rel(w->m,w->d,"6_pad0");
 d.kit=(Kit37){.ns=2,.sizes={{"legA0",{100,100,150}},{"legB0",{100,100,150}}}};
 assert(edit36(6,&d,18,0));w=&schools[6];
 double delta=before-rel(w->m,w->d,"6_pad0");assert(fabs(delta-.23)<.00001);
 printf("Nova pad 0 shifted %.3f mm\n",delta*1000);
 releaseWorkers();mj_deleteData(state);mj_deleteModel(world);
}
