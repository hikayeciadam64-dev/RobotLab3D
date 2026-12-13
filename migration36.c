// Build once against V35 with -DWRITE_OLD then again against V36 in the same temporary directory.
#include <time.h>
#include <assert.h>
#include "brain.h"
#include "storage.h"
#include "field.h"
#include "profiles34.h"
int main(void){
 assert(loadAll(1000)&&allocation());initialize(123);
#ifdef WRITE_OLD
 Design d=sample34;d.p[LEGS]=8;d.p[TAILS]=3;d.p[TAILAXES]=4;strcpy(d.name,"Octa");d.p[TINT34]=5;
 assert(install34(&d,4545,0)&&roster==7);
 beginBatch();finishBatch();frozen=65;model.races=1;model.results[0][6]=1;
 assert(persist());assert(persist());
#else
 assert(restore()&&saved>=10&&frozen==65);
 FILE *f=fopen(slots[saved],"rb");static Save34 old;assert(f&&fread(&old,sizeof old,1,f)==1);fclose(f);
 assert(edit36(0,NULL,0,1)&&roster==7&&axes[6]==36&&BODY36(6).p[TINT34]==5);
 assert(!memcmp(model.l,old.l,sizeof old.l)&&!memcmp(model.c,old.c,sizeof old.c)&&!memcmp(model.history,old.history,sizeof old.history));
 assert(model.results[0][6]==1);
 Design oldfile;assert(parse34("Octa-e5e698c6b3befb69.rbt",&oldfile)&&key34(&oldfile)==key34(&BODY36(6)));
 assert(persist()&&saved==0);unsigned sum=digest(&model);saved=-1;initialize(77);assert(restore()&&saved==0&&sum==digest(&model));
 printf("V35 -> V36, all 7 weights, history, lock, optimizer, Octa .rbt and second startup OK\n");
#endif
 releaseWorkers();mj_deleteData(state);mj_deleteModel(world);
}
