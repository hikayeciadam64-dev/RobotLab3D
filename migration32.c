// Run only in an isolated empty test directory with XML assets.
#include <assert.h>
#include "brain.h"
#include "storage.h"
int main(){
 assert(loadAll(121));initialize(121);
#ifdef WRITE_OLD
 assert(allocation());beginBatch();finishBatch();releaseWorkers();
 model.races=3;model.results[0][1]=1;frozen=9;
 assert(persist());
#else
 static Learner fifth;
 fifth=model.l[SNAKE];
 assert(restore()&&saved>=2&&frozen==9&&model.it==4);
 assert(!memcmp(&fifth,&model.l[SNAKE],sizeof fifth));
 assert(model.c[SNAKE].round==0&&model.l[SNAKE].updates==0);
 FILE *f=fopen(slots[2],"rb");assert(f);
 static Save31 prev;
 assert(fread(&prev,sizeof prev,1,f)==1);fclose(f);
 assert(!memcmp(model.c,prev.c,sizeof prev.c)&&!memcmp(model.l,prev.l,sizeof prev.l)&&!memcmp(model.history,prev.history,sizeof prev.history));
 assert(model.results[0][SNAKE]==2&&model.results[0][1]==1);
 assert(persist());unsigned sum=digest(&model);saved=-1;initialize(992);
 assert(restore()&&saved<2&&digest(&model)==sum);
 puts("V31 -> V32 identical weights/optimizer/history for 4, race import, fresh 5th and V32 reload OK");
#endif
 mj_deleteData(state);mj_deleteModel(world);
}
