#include "brain.h"
#include "storage.h"
#include <assert.h>
int main(){
 assert(loadAll(999)&&allocation());initialize(999);
 static Save old;FILE *f=fopen("ppo21-A.bin","rb");assert(f&&fread(&old,sizeof old,1,f)==1);fclose(f);
 assert(old.version==21001);old.lock=15;unsigned sum=digest(&old);
 f=fopen("ppo21-B.bin","wbx");assert(f);old.serial++;sum=digest(&old);
 fwrite(&old,sizeof old,1,f);fwrite(&sum,4,1,f);fclose(f);
 assert(restore()&&frozen==11&&model.version==22001);
 assert(!memcmp(old.l,model.l,sizeof old.l)&&!memcmp(old.c,model.c,sizeof old.c));
 for(int k=0;k<4;k++){beginBatch();assert(active==4);finishBatch();}
 printf("V21 all locked -> only beetle running. PPO %u to %u\n",old.c[2].round,model.c[2].round);
 assert(model.c[2].round==old.c[2].round+4&&memcmp(&old.l[2].net,&model.l[2].net,sizeof(Net)));
 for(int i=0;i<4;i++)if(i!=2)assert(!memcmp(old.l+i,model.l+i,sizeof(Learner))&&!memcmp(old.c+i,model.c+i,sizeof(Course)));
 frozen=15;assert(persist());saved=-1;assert(restore()&&frozen==15);
 puts("Policy changed, other robots unchanged. Manual lock survived reload.");
 Result a={.clean=1,.seconds=26},b={.clean=1,.seconds=27};
 assert(improves(a,b)&&!improves(b,a)&&finishMerit(26)>finishMerit(27));
 a.clean=0;assert(!improves(a,b));assert(fabs(beetleTime(27,99.99,100.01)-26.998)<.00001);
 puts("Synthetic timing: 26s beats 27s. Dirty finish rejected. Interpolation OK.");
 School *w=schools+2;w->l.stage=2;w->c.goal=7;w->c.span=32;
 // Only this isolated test starts just behind the line.
 w->m->qpos0[1]=99.999999;
 int done=0;
 for(int j=0;j<10&&!done;j++){
  Result r=trial(2,w,&w->l.net,0,800,.045,0);
  if(r.seconds&&r.seconds<31.9){
   assert(r.dist==100&&w->batch[799]->skip&&w->batch[799]->adv==0);
   done=1;
  }
 }
 assert(done);puts("Near-line fixture: trial stops at finish, later samples masked.");
 releaseWorkers();
}
