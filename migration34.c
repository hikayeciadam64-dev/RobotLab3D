#include <assert.h>
#include "brain.h"
#include "storage.h"
int main(void){
 assert(loadAll(76));initialize(76);
#ifdef WRITE_OLD
 assert(allocation());beginBatch();finishBatch();releaseWorkers();
 model.races=4;model.results[0][1]=1;frozen=19;assert(persist());
#else
 static Learner initial;initial=model.l[5];
 assert(restore()&&saved>=2&&frozen==19);
 FILE *f=fopen(slots[saved],"rb");assert(f);
#ifdef FROM32
 static Save32 prev;
 assert(model.it==5&&!memcmp(&initial,model.l+5,sizeof initial)&&model.results[0][5]==2);
#else
 static Save33 prev;
 assert(model.it==6);
#endif
 assert(fread(&prev,sizeof prev,1,f)==1);fclose(f);
 assert(!memcmp(model.l,prev.l,sizeof prev.l)&&!memcmp(model.c,prev.c,sizeof prev.c)&&!memcmp(model.history,prev.history,sizeof prev.history));
 assert(model.results[0][1]==1);assert(persist());unsigned sum=digest(&model);
 saved=-1;initialize(777);assert(restore()&&saved<2&&sum==digest(&model));
 puts("V34 import of all learner weights, optimizer, freeze mask and history OK");
#endif
 mj_deleteData(state);mj_deleteModel(world);
}
