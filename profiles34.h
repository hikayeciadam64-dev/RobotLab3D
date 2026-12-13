// Each build has its own training state. Global A/B slots also contain the current one.
typedef struct {
 unsigned magic,lock;
 unsigned long long key;
 Learner l;Course course;History history;
 unsigned races;unsigned char results[50];
} Profile34;
static Profile34 prof34;
static void path34(char *s,const Design *d){
 snprintf(s,96,"trained34-%s-%016llx.bin",FAMILY,key34(d));
}
static int shelve34(int i){
 if(roster==TOTAL)return 1;
 static Profile34 outgoing;Profile34 *pr=&outgoing;
 pr->magic=CURRENT;pr->key=key34(&BODY36(i));pr->lock=(frozen&(1u<<i))?64:0;
 pr->course=model.c[i];pr->l=model.l[i];pr->history=model.history[i];
 pr->races=model.races;
 for(int k=0;k<50;k++)pr->results[k]=model.results[k][i];
 char file[96];path34(file,&BODY36(i));
 return write30(file,pr,sizeof *pr);
}
static void setWeights34(int i,const Design *d,unsigned seed,int found){
 Learner *l=model.l+i;Course *c=model.c+i;
 frozen&=~(1u<<i);
 for(int k=0;k<50;k++)model.results[k][i]=2;
 if(found){
  *l=prof34.l;*c=prof34.course;model.history[i]=prof34.history;
  if(prof34.lock&64)frozen|=1u<<i;
  for(unsigned k=0;k<50&&k<prof34.races&&k<model.races;k++){
   unsigned r=prof34.races-1-k;
   if(r<model.races&&model.races-r<=50)model.results[r%50][i]=prof34.results[r%50];
  }
 }else{
  memset(l,0,sizeof *l);memset(c,0,sizeof *c);memset(model.history+i,0,sizeof(History));
  c->span=4;c->rng=(seed^(unsigned)key34(d))|1;l->stage=1;l->best=-1e6f;
  for(int j=0;j<SIZE;j++)l->net.w[j]=randUnit(&c->rng)*
#ifdef GRU_BUILD
   (j<BASE?.11f:.009f);
#else
   (j<WIDTH*DIM?.12f:.012f);
#endif
  l->champ=l->net;
 }
}
static int export34(const Design *d){
 if(!valid34(d))return 0;
 char path[96];snprintf(path,sizeof path,"%s-%016llx-v37.rbt",d->name,key34(d));
 FILE *f=fopen("design34.tmp","wb");if(!f)return 0;
 fprintf(f,"RL37 %s\n",d->name);for(int j=0;j<NUM34;j++)fprintf(f,"%d%c",d->p[j],j==NUM34-1?'\n':' ');
 writeKit37(f,&d->kit);
 int ok=!ferror(f);if(fclose(f))ok=0;
 return ok&&commitFile("design34.tmp",path);
}
static int match36(const Design *d){
 for(int i=TOTAL;i<roster;i++)if(key34(&BODY36(i))==key34(d))return i;
 return -1;
}
static int fetch36(const Design *d){
 char path[96];path34(path,d);FILE *f=fopen(path,"rb");if(!f)return 0;fclose(f);
 if(!read30(path,&prof34,sizeof prof34)||prof34.magic!=CURRENT||prof34.key!=key34(d)||
   prof34.course.span<4||prof34.course.span>MAX_SPAN||prof34.course.span%2||
   prof34.course.goal<0||prof34.course.goal>7||prof34.l.stage<0||prof34.l.stage>2)return -1;
 for(int j=0;j<SIZE;j++)if(!isfinite(prof34.l.net.w[j])||!isfinite(prof34.l.champ.w[j])||
  !isfinite(prof34.l.m.w[j])||!isfinite(prof34.l.v.w[j]))return -1;
 return 1;
}
typedef struct {mjModel *m;mjData *a,*b;} Pair36;
static void drop36(Pair36 *p){
 if(p->a)mj_deleteData(p->a);if(p->b)mj_deleteData(p->b);if(p->m)mj_deleteModel(p->m);
}
// Prepare the new world and every single-agent equivalent before touching live pointers.
// slot == roster appends, NULL removes. The caller has joined all workers.
static int edit36(int slot,const Design *d,unsigned seed,int resume);
static int applyKit37(int slot,const Kit37 *kit,unsigned seed);
static int edit36(int slot,const Design *d,unsigned seed,int resume){
 if(active||saveError==2)return 0;
 int old=roster,n=resume?total36(&model):old;
 Design list[SLOTS36];memcpy(list,model.custom,sizeof list);
 int found=0;
 if(!resume){
  if(slot<TOTAL||slot>old||slot>=CAP||(!d&&slot>=old))return 0;
  if(d){
   if(!valid34(d))return 0;
   int match=match36(d);
   if(match>=0){
    if(match!=slot||!export34(d))return 0;
    if(kitChanged37(&BODY36(slot).kit,&d->kit)){
     Design before=BODY36(slot);
     for(int j=TINT34;j<NUM34;j++)BODY36(slot).p[j]=d->p[j];
     if(applyKit37(slot,&d->kit,seed))return 1;
     BODY36(slot)=before;return 0;
    }
    Design prior=BODY36(slot);BODY36(slot)=*d;
    if(!persist()){BODY36(slot)=prior;return 0;}
    return 1;
   }
   found=fetch36(d);if(found<0)return 0;
   list[slot-TOTAL]=*d;if(slot==old)n++;
  }else{
   for(int j=slot;j+1<old;j++)list[j-TOTAL]=list[j+1-TOTAL];
   memset(list+old-TOTAL-1,0,sizeof(Design));n--;
  }
 }
 for(int i=0;i<n;i++)buildKits37[i]=i<TOTAL?model.original+i:&list[i-TOTAL].kit;
 Pair36 stage[CAP]={0};
 mjModel *arena=assemble36(list,n,errorMsg);mjData *live=NULL;
 int motors=177,coords=219;
 if(!arena||arena->ngeom>MAX_GEOM36||arena->nsite!=2||arena->neq!=1)goto fail;
 for(int j=1;j<arena->ngeom;j++){
  const char *g=mj_id2name(arena,mjOBJ_GEOM,j);
  if(!g||(strncmp(g,"rail_",5)&&(g[0]<'0'||g[0]>='0'+n||g[1]!='_')))goto fail;
 }
 for(int i=0;i<n;i++){
  Pair36 *p=stage+i;
  p->m=i<TOTAL?loadWorld36(files[i],n,errorMsg):parseWorld36(pendingXML36[i-TOTAL],n,errorMsg);
  if(!p->m||p->m->nu!=(i<TOTAL?axes[i]:motors34(list+i-TOTAL)))goto fail;
  if(i>=TOTAL){motors+=p->m->nu;coords+=p->m->nq;}
  if(!(p->a=mj_makeData(p->m))||!(p->b=mj_makeData(p->m)))goto fail;
 }
 unset37();
 if(arena->nu!=motors||arena->nq!=coords||!(live=mj_makeData(arena)))goto fail;
 if(!resume){
  if(!persist()||(slot<old&&!shelve34(slot))||(d&&!export34(d)))goto fail;
  alternate=model;
  memcpy(model.custom,list,sizeof list);
  if(d)setWeights34(slot,d,seed,found);
  else{
   for(int j=slot;j+1<old;j++){
    model.c[j]=model.c[j+1];model.l[j]=model.l[j+1];model.history[j]=model.history[j+1];
    for(int k=0;k<50;k++)model.results[k][j]=model.results[k][j+1];
   }
   frozen=(frozen&((1u<<slot)-1))|((frozen>>(slot+1))<<slot);
   memset(model.l+n,0,sizeof(Learner));memset(model.c+n,0,sizeof(Course));memset(model.history+n,0,sizeof(History));
  }
  if(!persist()){model=alternate;frozen=model.lock;goto fail;}
 }
 for(int i=0;i<old;i++){Pair36 p={schools[i].m,schools[i].d,schools[i].second};drop36(&p);schools[i].m=NULL;schools[i].d=schools[i].second=NULL;}
 mj_deleteData(state);mj_deleteModel(world);world=arena;state=live;roster=n;
 for(int i=0;i<n;i++){
  School *w=schools+i;w->m=stage[i].m;w->d=stage[i].a;w->second=stage[i].b;
  for(int k=0;k<COUNT;k++)w->batch[k]=w->samples+k;
  if(i>=TOTAL){
   strcpy(solo34[i-TOTAL],pendingXML36[i-TOTAL]);axes[i]=w->m->nu;
   names[i]=BODY36(i).name;stance[i]=.58*w->m->qpos0[2];stepsPerSecond[i]=0;
   loadArchive(i);if(!saveError)capture30(i,0);
  }
 }
 bind34(seed);
 for(int i=0;i<n;i++){shown[i]=model.l[i].net;bots[i].round=model.c[i].round;}
 memset(wins,0,sizeof wins);lap=1;timer=0;winner=-1;
 return 1;
fail:
 unset37();
 if(live)mj_deleteData(live);if(arena)mj_deleteModel(arena);
 for(int i=0;i<n;i++)drop36(stage+i);
 return 0;
}
// A change to rigid geometry never reallocates action indices or reseeds learners.
static int applyKit37(int slot,const Kit37 *kit,unsigned seed){
 if(active||slot<0||slot>=roster||!validKit37(kit)||saveError==2)return 0;
 Kit37 *target=slot<TOTAL?&model.original[slot]:&BODY36(slot).kit;
 Kit37 previous=*target;
 if(!persist())return 0;
 *target=*kit;
 if(!edit36(0,NULL,seed,1)){*target=previous;return 0;}
 if(persist())return 1;
 *target=previous;
 if(!edit36(0,NULL,seed,1))saveError=2;
 return 0;
}
static int applySet37(const Kit37 *list,unsigned seed){
 if(active||saveError==2)return 0;
 for(int i=0;i<TOTAL;i++)if(!validKit37(list+i))return 0;
 if(!persist())return 0;
 Kit37 previous[TOTAL];memcpy(previous,model.original,sizeof previous);
 memcpy(model.original,list,sizeof previous);
 if(!edit36(0,NULL,seed,1)){memcpy(model.original,previous,sizeof previous);return 0;}
 if(persist())return 1;
 memcpy(model.original,previous,sizeof previous);
 if(!edit36(0,NULL,seed,1))saveError=2;
 return 0;
}
