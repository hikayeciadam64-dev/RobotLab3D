// Two alternating, checksummed copies. Never replace a good slot on a failed write.
static Save alternate;
static int saved=-1,saveError=0;
#include <stddef.h>
static unsigned hashPrefix(const Save *p,size_t bytes){
 unsigned sum=2166136261u;const unsigned char *b=(const unsigned char*)p;
 for(size_t i=0;i<bytes;i++)sum=(sum^b[i])*16777619u;
 return sum;}
static unsigned digest(const Save *p){return hashPrefix(p,sizeof *p);}
// Network format (CURRENT) remains compatible with V30 archives.
#ifdef GRU_BUILD
#define CURRENT 27001
static const char *slots[]={"gru37-A.bin","gru37-B.bin","gru33-A.bin","gru33-B.bin","gru32-A.bin","gru32-B.bin","gru27-A.bin","gru27-B.bin",NULL,NULL,"gru34-A.bin","gru34-B.bin","gru36-A.bin","gru36-B.bin"};
#else
#define CURRENT 25001
static const char *slots[]={"ppo37-A.bin","ppo37-B.bin","ppo33-A.bin","ppo33-B.bin","ppo32-A.bin","ppo32-B.bin","ppo25-A.bin","ppo25-B.bin","ppo24-A.bin","ppo24-B.bin","ppo34-A.bin","ppo34-B.bin","ppo36-A.bin","ppo36-B.bin"};
#endif
static Save31 legacy;
static Save32 old32;
static Save33 old33;
static Save34 old34;
typedef struct {unsigned version,it,seed,teamAt;Learner l[CAP];Course c[CAP];
 unsigned serial,lock,races;unsigned char results[50][CAP];History history[CAP];
 Design36 custom[SLOTS36];} Save36;
static Save36 old36;
static int readSlot(int id){
 FILE *f=fopen(slots[id],"rb");if(!f)return 0;
 unsigned sum=0;fseek(f,0,SEEK_END);long len=ftell(f);rewind(f);
 size_t bytes=id>=12?sizeof(Save36):id>=10?sizeof(Save34):id<2?sizeof(Save):id<4?sizeof(Save33):id<6?sizeof(Save32):id<8?sizeof(Save31):offsetof(Save31,history);
 void *dest=id>=12?(void*)&old36:id>=10?(void*)&old34:id<2?(void*)&alternate:id<4?(void*)&old33:id<6?(void*)&old32:(void*)&legacy;
 memset(&legacy,0,sizeof legacy);
 int good=len==bytes+4&&fread(dest,bytes,1,f)==1&&fread(&sum,sizeof sum,1,f)==1&&sum==hashPrefix(dest,bytes);
 fclose(f);
 if(!good)return -1;
 if(id>=12){
  if(old36.version!=CURRENT)return -1;
  memset(&alternate,0,sizeof alternate);
  memcpy(&alternate,&old36,offsetof(Save36,custom));
  for(int j=0;j<SLOTS36;j++)memcpy(&alternate.custom[j],&old36.custom[j],sizeof(Design36));
 }else if(id>=10){
  if(old34.version!=CURRENT)return -1;
  alternate=model;
  alternate.it=old34.it;alternate.seed=old34.seed;alternate.teamAt=old34.teamAt;
  alternate.lock=old34.lock&127;alternate.serial=old34.serial;alternate.races=old34.races;
  memcpy(alternate.l,old34.l,sizeof old34.l);memcpy(alternate.c,old34.c,sizeof old34.c);
  memcpy(alternate.history,old34.history,sizeof old34.history);
  for(int k=0;k<50;k++)memcpy(alternate.results[k],old34.results[k],7);
  memset(alternate.custom,0,sizeof alternate.custom);
  memcpy(alternate.custom,&old34.design,sizeof old34.design);
 }else if(id>=2&&id<4){
  if(old33.version!=CURRENT)return -1;
  alternate=model;
  alternate.it=old33.it;alternate.seed=old33.seed;alternate.teamAt=old33.teamAt;
  alternate.lock=old33.lock&63;alternate.serial=old33.serial;alternate.races=old33.races;
  memcpy(alternate.l,old33.l,sizeof old33.l);
  memcpy(alternate.c,old33.c,sizeof old33.c);
  memcpy(alternate.history,old33.history,sizeof old33.history);
  for(int k=0;k<50;k++)memcpy(alternate.results[k],old33.results[k],6);
 }else if(id>=4&&id<6){
  if(old32.version!=CURRENT)return -1;
  alternate=model;
  alternate.it=old32.it;alternate.seed=old32.seed;alternate.teamAt=old32.teamAt;
  alternate.lock=old32.lock&31;alternate.serial=old32.serial;alternate.races=old32.races;
  memcpy(alternate.l,old32.l,sizeof old32.l);
  memcpy(alternate.c,old32.c,sizeof old32.c);
  memcpy(alternate.history,old32.history,sizeof old32.history);
  for(int k=0;k<50;k++){
   memcpy(alternate.results[k],old32.results[k],5);
   alternate.results[k][ORB]=2;
  }
 }else if(id>=6){
  if(legacy.version!=(id<8?CURRENT:24001))return -1;
  alternate=model; // Fifth network already initialized from scratch.
  alternate.it=legacy.it;alternate.seed=legacy.seed;alternate.teamAt=legacy.teamAt;
  alternate.lock=legacy.lock&15;alternate.serial=legacy.serial;alternate.races=legacy.races;
  memcpy(alternate.l,legacy.l,sizeof legacy.l);
  memcpy(alternate.c,legacy.c,sizeof legacy.c);
  memcpy(alternate.history,legacy.history,sizeof legacy.history);
  for(int k=0;k<50;k++){
   memcpy(alternate.results[k],legacy.results[k],4);
   alternate.results[k][SNAKE]=alternate.results[k][ORB]=2; // Not entered in pre-V32 races.
  }
  if(id>=8)for(int i=0;i<4;i++){alternate.c[i].stale=0;alternate.c[i].chain=0;alternate.l[i].pass=0;}
 }
 if(alternate.version!=CURRENT)return -1;
 for(int j=0;j<TOTAL;j++)if(!validKit37(alternate.original+j))return -1;
 int n=total36(&alternate);
 for(int i=TOTAL;i<n;i++){
  if(!valid34(alternate.custom+i-TOTAL))return -1;
  for(int j=TOTAL;j<i;j++)if(key34(alternate.custom+i-TOTAL)==key34(alternate.custom+j-TOTAL))return -1;
 }
 for(int i=0;i<n;i++){
 Course *c=alternate.c+i;if(c->goal<0||c->goal>7||c->span<4||c->span>MAX_SPAN||c->span%2)return -1;
 Learner *l=alternate.l+i;if(l->stage<0||l->stage>2||l->updates<0)return -1;
 for(int j=0;j<SIZE;j++)if(!isfinite(l->net.w[j])||!isfinite(l->champ.w[j])||!isfinite(l->m.w[j])||!isfinite(l->v.w[j]))return -1;}
 if(saved<0||alternate.it>model.it||(alternate.it==model.it&&alternate.serial>model.serial)){saved=id;model=alternate;}
 return 1;}
static int restore(void){
 int a=readSlot(0),b=readSlot(1);
 if(!a&&!b){a=readSlot(12);b=readSlot(13);}
 if(!a&&!b){a=readSlot(10);b=readSlot(11);}
 if(!a&&!b){a=readSlot(2);b=readSlot(3);}
 if(!a&&!b){a=readSlot(4);b=readSlot(5);}
 if(!a&&!b){a=readSlot(6);b=readSlot(7);}
#ifndef GRU_BUILD
 if(!a&&!b){a=readSlot(8);b=readSlot(9);}
#endif
 if(saved<0){if(a<0||b<0)saveError=2;return 0;}
 frozen=model.lock&((1u<<total36(&model))-1);
 for(int i=0;i<TOTAL;i++){shown[i]=model.l[i].net;bots[i].round=model.c[i].round;}
 return 1;}
static int persist(void){
 if(saveError==2)return 0;
 model.lock=frozen;model.serial++;
 int id=saved==0?1:0;unsigned sum=digest(&model);
 const char *tmp=CURRENT==27001?"gru37-write.tmp":"ppo37-write.tmp";FILE *f=fopen(tmp,"wb");int ok=0;
 if(f){ok=fwrite(&model,sizeof model,1,f)==1&&fwrite(&sum,sizeof sum,1,f)==1;
 if(fclose(f))ok=0;}
 if(ok)ok=commitFile(tmp,slots[id]);
 if(ok)saved=id;
 saveError=!ok;return ok;}
