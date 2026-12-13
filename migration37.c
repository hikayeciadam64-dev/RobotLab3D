// Compile against V36 with -DWRITE_OLD first. Run V37 in the same test directory.
#include <time.h>
#include <assert.h>
#include "brain.h"
#include "storage.h"
#include "field.h"
#include "profiles34.h"
#ifndef WRITE_OLD
static Save36 old;
static void compare37(void){
 assert(!memcmp(model.l,old.l,sizeof old.l));
 assert(!memcmp(model.c,old.c,sizeof old.c));
 assert(!memcmp(model.history,old.history,sizeof old.history));
 assert(!memcmp(model.results,old.results,sizeof old.results));
 assert(frozen==65&&model.races==9&&roster==7);
}
#endif
int main(void){
 assert(loadAll(1000)&&allocation());initialize(123);
#ifdef WRITE_OLD
 Design d=sample34;d.p[LEGS]=8;d.p[TAILS]=3;d.p[TAILAXES]=4;strcpy(d.name,"Octa");d.p[TINT34]=5;
 assert(edit36(6,&d,4545,0)&&roster==7);
 beginBatch();finishBatch();frozen=65;model.races=9;model.results[0][6]=1;
 assert(persist());assert(persist());
#else
 assert(restore()&&saved>=12&&frozen==65);
 FILE *f=fopen(slots[saved],"rb");assert(f&&fread(&old,sizeof old,1,f)==1);fclose(f);
 assert(edit36(0,NULL,0,1)&&axes[6]==36&&BODY36(6).p[TINT34]==5);
 compare37();
 Kit37 all[TOTAL]={0};
 for(int i=0;i<6;i++){
  const char *tag=i==ORB?"shell":i==SNAKE?"seg0":"torso0";
  all[i].count=1;all[i].part[0]=(Piece37){{0},i%4,{0,0,260},{140,140,88},{0,0,25},7,100};
  strcpy(all[i].part[0].base,tag);all[i].bodyColor=i+1;
  all[i].ns=1;all[i].sizes[0]=(Size37){{0},{112,102,107}};strcpy(all[i].sizes[0].base,tag);
 }
 assert(applySet37(all,411));compare37();
 Design d=BODY36(6);char path[120];Design read;
 sprintf(path,"%s-%016llx-v36.rbt",d.name,key34(&d));
 assert(parse34(path,&read)&&key34(&read)==key34(&d)&&!read.kit.count);
 d.kit.count=1;d.kit.part[0]=all[2].part[0];strcpy(d.kit.part[0].base,"legA0");
 assert(edit36(6,&d,999,0));compare37();
 sprintf(path,"%s-%016llx-v37.rbt",d.name,key34(&d));
 assert(parse34(path,&read)&&!kitChanged37(&read.kit,&d.kit));
 saved=-1;initialize(77);assert(restore()&&saved<2&&edit36(0,NULL,123,1));
 compare37();assert(!memcmp(all,model.original,sizeof all)&&!kitChanged37(&BODY36(6).kit,&d.kit));
 strcpy(all[1].part[0].base,"no_such_part");assert(!applySet37(all,100));compare37();
 assert(!strcmp(model.original[1].part[0].base,"torso0"));
 unsigned it=model.it;beginBatch();finishBatch();assert(model.it>it);
 printf("V36 -> V37 %s, 7 learners and histories preserved, rollback, RBT, restart and next batch OK\n",FAMILY);
#endif
 releaseWorkers();mj_deleteData(state);mj_deleteModel(world);
}
