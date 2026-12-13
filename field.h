// Independent test worlds. The main six-body race and its optimizers are never edited here.
#ifdef GRU_BUILD
#define FAMILY "gru"
#else
#define FAMILY "ppo"
#endif
#define KEEP 13
typedef struct {unsigned magic,id,round;Net net;} Snapshot;
static Snapshot library30[CAP][KEEP],pending30;
static int stored[CAP],archiveError;
static unsigned hash30(const void *p,size_t n){
 const unsigned char *v=p;unsigned sum=2166136261u;
 for(size_t j=0;j<n;j++)sum=(sum^v[j])*16777619u;
 return sum;
}
static int read30(const char *path,void *p,size_t n){
 FILE *f=fopen(path,"rb");if(!f)return 0;
 unsigned h;int ok=fread(p,n,1,f)==1&&fread(&h,4,1,f)==1&&h==hash30(p,n)&&fgetc(f)==EOF;fclose(f);return ok;
}
static int write30(const char *path,const void *p,size_t n){
 char temp[160];snprintf(temp,sizeof temp,"%s.tmp",path);
 FILE *f=fopen(temp,"wb");if(!f)return 0;
 unsigned h=hash30(p,n);int ok=fwrite(p,n,1,f)==1&&fwrite(&h,4,1,f)==1;
 if(fclose(f))ok=0;
 return ok&&commitFile(temp,path);
}
static void archivePath(char *s,int i,int k){if(i>=CUSTOM)snprintf(s,90,"archive34-%s-%016llx-%02d.bin",FAMILY,key34(&BODY36(i)),k);else snprintf(s,90,"archive30-%s-%d-%02d.bin",FAMILY,i,k);}
static void loadArchive(int i){
 char file[90];stored[i]=0;
 for(int j=0;j<KEEP;j++){
  archivePath(file,i,j);
  if(!read30(file,&pending30,sizeof pending30)||pending30.magic!=CURRENT||pending30.id!=(i>=CUSTOM?CUSTOM:i))continue;
  int pos=stored[i]++;
  while(pos&&library30[i][pos-1].round>pending30.round){library30[i][pos]=library30[i][pos-1];pos--;}
  library30[i][pos]=pending30;
 }
}
static void capture30(int i,int manual){
 unsigned n=model.c[i].round;int count=stored[i];char file[90];
 if(count&&!manual&&n%250)return;
 for(int k=0;k<count;k++)if(library30[i][k].round==n)return;
 int slot=0;
 if(count){
  unsigned oldest=~0u;slot=1;
  for(int k=1;k<KEEP;k++){
   archivePath(file,i,k);
   if(!read30(file,&pending30,sizeof pending30)){slot=k;break;}
   if(pending30.round<oldest){oldest=pending30.round;slot=k;}
  }
 }
 archivePath(file,i,slot);
 pending30.magic=CURRENT;pending30.id=i>=CUSTOM?CUSTOM:i;pending30.round=n;pending30.net=model.l[i].net;
 if(write30(file,&pending30,sizeof pending30))loadArchive(i);else archiveError=1;
}
typedef struct {float leg,width,foot,mass,motor,range;} Genes;
static const Genes natural={1,1,1,1,1,1};
static const char *surfaces[]={"Pist","Buz","Cim","Kum","Yokus +6","Inis -6","Engebeli","Engeller"};
static const double gravity30[]={9.81,3.71,1.62,12.};
static const double winds30[]={0,5,-5,10,-10};
typedef struct {int kind,body,surface,gravity,wind,seconds,seed,pick[4];} Plan;
static Plan plan={0,0,0,0,0,10,42,{0}};
static void scaleAttribute(char *line,const char *attr,int n,int mask,double factor){
 if(factor==1)return;
 char *v=strstr(line,attr);if(!v)return;v+=strlen(attr);
 char *end=strchr(v,'"');if(!end)return;
 char text[320];int at=0;char *cur=v;
 for(int j=0;j<n;j++){
  char *next;double f=strtod(cur,&next);if(next==cur||next>end)return;
  at+=snprintf(text+at,sizeof(text)-at,"%s%.10g",j?" ":"",f*((mask>>j)&1?factor:1));cur=next;
 }
 if(strlen(line)+at>=1900)return;
 memmove(v+at,end,strlen(end)+1);memcpy(v,text,at);
}
static mjModel *terrainModel(int id,Genes g){
 FILE *f=id>=CUSTOM?NULL:fopen(files[id],"rb");if(id<CUSTOM&&!f)return NULL;
 const char *input=id>=CUSTOM?solo34[id-CUSTOM]:NULL;
 char line[2048];static char xml[150000];size_t pos=0;int depth=0,branch=0,leg=0;
 unsigned seed=plan.seed+757;int legs=id==1?4:id==2?6:2;
 while(1){
  if(f){if(!fgets(line,sizeof line,f))break;}
  else{
   if(!*input)break;
   size_t n=strcspn(input,"\n");n+=input[n]!=0;
   if(n>=sizeof line)return NULL;
   memcpy(line,input,n);line[n]=0;input+=n;
  }
  if(id>=CUSTOM){
   if(strstr(line,"<body "))scaleAttribute(line,"pos=\"",3,7,g.leg);
   if(strstr(line,"<joint name="))scaleAttribute(line,"pos=\"",3,7,g.leg);
   if(strstr(line,"<geom name=")&&!strstr(line,"rail_")&&!strstr(line,"ground")){
    scaleAttribute(line,"mass=\"",1,1,g.mass);
    scaleAttribute(line,"pos=\"",3,7,g.leg);
    scaleAttribute(line,"fromto=\"",6,63,g.leg);
    if(strstr(line,"_core")||strstr(line,"_pad")){
     scaleAttribute(line,"size=\"",3,7,g.leg);
     scaleAttribute(line,"size=\"",3,1,strstr(line,"_core")?g.width:g.foot);
    }else scaleAttribute(line,"size=\"",1,1,g.width*g.leg);
   }
  }else
  if(id==ORB){
   // Size is shared by the shell, internal carriages and travel limits.
   if(strstr(line,"<body "))scaleAttribute(line,"pos=\"",3,strstr(line,"name=\"sys\"")?4:7,g.leg);
   if(strstr(line,"<inertial ")){
    scaleAttribute(line,"mass=\"",1,1,g.width);
    scaleAttribute(line,"diaginertia=\"",3,7,g.width*g.leg*g.leg);
   }
   if(strstr(line,"5_shell")||strstr(line,"5_mass")){
    scaleAttribute(line,"size=\"",1,1,g.leg);
    scaleAttribute(line,"mass=\"",1,1,g.mass);
    scaleAttribute(line,"friction=\"",3,1,g.foot);
   }
   if(strstr(line,"<joint name="))scaleAttribute(line,"range=\"",2,3,g.leg);
  }else if(id==SNAKE){
   double thick=g.leg*(.8+.2*g.width);
   if(strstr(line,"<body ")||strstr(line,"<site ")||strstr(line,"<joint name="))
    scaleAttribute(line,"pos=\"",3,2,g.leg);
   if(strstr(line,"<body name=\"link0\""))scaleAttribute(line,"pos=\"",3,4,thick);
   if(strstr(line,"4_seg")){
    scaleAttribute(line,"size=\"",1,1,thick);
    scaleAttribute(line,"fromto=\"",6,18,g.leg);
    scaleAttribute(line,"mass=\"",1,1,g.mass);
    scaleAttribute(line,"friction=\"",3,1,g.foot);
   }
  }else{
  if(strstr(line,"<body ")){
   depth++;
   if(depth==1)scaleAttribute(line,"pos=\"",3,4,g.leg);
   if(depth==2){leg=branch++<(id==1?2:legs);if(leg)scaleAttribute(line,"pos=\"",3,1,g.width);}
   if(id==1&&depth==4&&!leg&&strstr(line," 0.18 0")){leg=4;scaleAttribute(line,"pos=\"",3,1,g.width);}
   if(leg&&depth>=3)scaleAttribute(line,"pos=\"",3,4,g.leg);
  }
  if(strstr(line,"</body>")){if(depth==2||depth==leg)leg=0;depth--;}
  if(leg&&strstr(line,"<geom "))scaleAttribute(line,"fromto=\"",6,36,g.leg);
  if(strstr(line,"_torso")){scaleAttribute(line,"size=\"",3,1,g.width);scaleAttribute(line,"mass=\"",1,1,g.mass);}
  if(strstr(line,"_foot"))scaleAttribute(line,"size=\"",3,3,g.foot);
  }
  if(strstr(line,"<joint name="))scaleAttribute(line,"range=\"",2,3,g.range);
  if(strstr(line,"<position ")){
   scaleAttribute(line,"forcerange=\"",2,3,g.motor);scaleAttribute(line,"kp=\"",1,1,g.motor);
  }
  size_t len=strlen(line);if(pos+len>=sizeof xml-1){if(f)fclose(f);return NULL;}
  memcpy(xml+pos,line,len);pos+=len;
  if(strstr(line,"name=\"ground\"")&&plan.surface>=6){
   for(double y=1.4;y<99;){
    int bump=plan.surface==6;
    double height=bump?.008+.022*fabs(randUnit(&seed)):.045+.095*fabs(randUnit(&seed));
    pos+=snprintf(xml+pos,256,"<geom name=\"field%u\" type=\"box\" pos=\"0 %.4f 0\" size=\"18 %.3f %.5f\" contype=\"1\" conaffinity=\"126\"/>\n",(unsigned)(y*100),y,bump?.24:.068,height);
    y+=bump?.62+.18*fabs(randUnit(&seed)):4.+3.*fabs(randUnit(&seed));
   }
  }
 }
 if(f)fclose(f);xml[pos]=0;
 buildKits37[id]=id<TOTAL?model.original+id:&BODY36(id).kit;
 mjModel *m=parseWorld36(xml,roster,errorMsg);unset37();
 if(!m)return NULL;
 double a=plan.surface==4?.104719755:plan.surface==5?-.104719755:0;
 m->opt.gravity[1]=-gravity30[plan.gravity]*sin(a);m->opt.gravity[2]=-gravity30[plan.gravity]*cos(a);
 if(plan.wind){m->opt.density=1.22;m->opt.wind[0]=winds30[plan.wind];}
 if(plan.surface>0&&plan.surface<=3){
  m->geom_priority[0]=5;
  m->geom_friction[0]=plan.surface==1?.055:plan.surface==2?1.45:1.8;
  if(plan.surface!=1)m->geom_solref[0]=plan.surface==2?.024:.048;
  if(plan.surface==3)m->geom_friction[2]=.055;
 }
 return m;
}
typedef struct {unsigned magic,generation,seed;Genes body;Learner learner;Course course;History history;} Lineage;
typedef struct {
 Lineage line;Agent group[CAP];double dummy[CAP][6];
 mjModel *m;mjData *p,*second;
 double distance,score,falls,elapsed,energy,fitness;int finishes;
 char label[64];
} Entry;
static Entry racers[4];static Lineage parent30;
static int heat30,tick30,best30,io30,training30,trained30;
static char lineagePath[100];
static double laneCenter(int i){return (i-1.5)*2.5;}
static void mutateBody(Genes *g,unsigned *seed){
 #define CHANGE(x,lo,hi) g->x=clamp(g->x+.075*randUnit(seed),lo,hi)
 CHANGE(leg,.84,1.16);CHANGE(width,.84,1.16);CHANGE(foot,.7,1.35);
 CHANGE(mass,.75,1.25);CHANGE(motor,.8,1.2);CHANGE(range,.8,1.2);
 #undef CHANGE
}
static void fresh30(Lineage *l,int i,unsigned seed){
 memset(l,0,sizeof *l);l->magic=CURRENT;l->seed=seed;l->body=natural;
 l->course.rng=(seed^((i+1)*79631u))|1;l->course.span=4;
 l->learner.best=-1e6;if(i>=SNAKE)l->learner.stage=1;
 for(int j=0;j<SIZE;j++)l->learner.net.w[j]=randUnit(&seed)*
#ifdef GRU_BUILD
 (j<BASE?.11f:.009f);
#else
 (j<WIDTH*DIM?.12f:.012f);
#endif
 l->learner.champ=l->learner.net;
}
static void clear30(void){
 for(int j=0;j<4;j++){
  Entry *e=racers+j;
  if(e->p)mj_deleteData(e->p);
  if(e->second)mj_deleteData(e->second);
  if(e->m)mj_deleteModel(e->m);
  e->p=e->second=NULL;e->m=NULL;
 }
}
static void startHeat(void){
 int i=plan.body;tick30=0;
 for(int j=0;j<4;j++){
  Entry *e=racers+j;Agent *a=e->group+i;
  mj_resetData(e->m,e->p);
  memset(e->group,0,sizeof e->group);
  for(int k=0;k<roster;k++){e->dummy[k][0]=spawnX(k,2.5);e->group[k].q=e->dummy[k];e->group[k].v=e->dummy[k]+3;}
  a->m=e->m;a->p=e->p;a->dog=i;a->root=e->m->jnt_bodyid[0];a->nu=axes[i];
  a->q=e->p->qpos;a->v=e->p->qvel;reset(a);
  unsigned seed=plan.seed*65537u+heat30*3343u;
  double d=heat30?(heat30==1?1:-1)*(.5+.5*fabs(randUnit(&seed))):0;
  a->q[0]=spawnX(i,2.5)+.04*d;a->v[0]=.06*d;a->v[4]=-.06*d;
  mj_forward(a->m,a->p);if(i>=CUSTOM)align34(a);
 }
}
static int prepare30(int first){
 int i=plan.body;clear30();heat30=0;best30=-1;
 if(first){
  io30=0;trained30=0;
  if(i>=CUSTOM)snprintf(lineagePath,sizeof lineagePath,"evo34-%s-%016llx-%d.bin",FAMILY,key34(&BODY36(i)),plan.seed);else snprintf(lineagePath,sizeof lineagePath,"evo30-%s-%d-%d.bin",FAMILY,i,plan.seed);
  if(plan.kind==2){
   if(!read30(lineagePath,&parent30,sizeof parent30)||parent30.magic!=CURRENT){
    fresh30(&parent30,i,plan.seed);
    parent30.learner.net=parent30.learner.champ=model.l[i].champ;
    parent30.learner.stage=model.l[i].stage;
   }
  }
 }
 for(int j=0;j<4;j++){
  Entry *e=racers+j;Lineage *l=&e->line;
  e->distance=e->score=e->falls=e->elapsed=e->energy=e->fitness=0;e->finishes=0;
  if(!plan.kind){
   int k=plan.pick[j];l->body=natural;
   if(k<stored[i]){
    Snapshot *s=&library30[i][k];l->learner.net=s->net;
    snprintf(e->label,64,"PPO %u",s->round);
   }else{
    l->learner.net=k==stored[i]?model.l[i].net:model.l[i].champ;
    snprintf(e->label,64,"%s %u",k==stored[i]?"Canli":"Rekor",model.c[i].round);
   }
  }else if(plan.kind==1){
   if(first)fresh30(l,i,plan.seed+j*1009u);
   snprintf(e->label,64,"Tohum %u",l->seed);
  }else{
   *l=parent30;
   unsigned seed=plan.seed*137u+parent30.generation*79631u+j*3253u;
   if(j)mutateBody(&l->body,&seed);
   snprintf(e->label,64,j?"Aday %d":"Ebeveyn",j);
  }
  e->m=terrainModel(i,l->body);
  if(!e->m||e->m->nu!=axes[i]||!(e->p=mj_makeData(e->m))||!(e->second=mj_makeData(e->m))){clear30();return 0;}
 }
 startHeat();return 1;
}
// The normal workers are joined before entering this isolated session.
static void practice30(int unused){
 int i=plan.body;School *w=schools+i;
 mjModel *m=w->m;mjData *d=w->d,*other=w->second;
 for(int j=plan.kind==2?1:0;j<4;j++){
  Entry *e=racers+j;Lineage *l=&e->line;
  w->m=e->m;w->d=e->p;w->second=e->second;
  w->l=l->learner;w->c=l->course;w->history=l->history;
  w->gain=1;w->smooth=.8;w->gap=2.5;
  w->c.span=4;
  learn(i);
  l->learner=w->l;l->course=w->c;l->history=w->history;
 }
 w->m=m;w->d=d;w->second=other;
}
static int advance30(void){
 int i=plan.body,all=1;
 for(int j=0;j<4;j++){
  Entry *e=racers+j;Agent *a=e->group+i;
  if(a->finished)continue;
  if(tick30%10==0){
   Sample tmp;action(e->group,i,&e->line.learner.net,&tmp,0,1,.8,e->line.learner.stage);
  }
  double *pos=position32(a),x=pos[0],y=pos[1];mj_step(a->m,a->p);a->ticks++;
  int hit=contact(a);bool upright=a->feet&&a->q[2]>stance[i]&&e->p->xmat[9*a->root+8]>.73;
  grade(a,x,y,pos[0],pos[1],hit,upright);
  for(int k=0;k<a->nu;k++)a->work+=H*fabs(a->p->actuator_force[k]*a->p->actuator_velocity[k]);
  if(a->high>=100)a->finished=true;
  if(!a->finished)all=0;
 }
 tick30++;return all||tick30>=250*plan.seconds;
}
static int finishHeat(void){
 int i=plan.body;
 FILE *f=fopen("RobotLab30.csv","a+");
 if(f){fseek(f,0,SEEK_END);if(ftell(f)==0)fputs("time,architecture,mode,body,terrain,gravity,wind,seed,limit,iteration,heat,lane,label,ppo,meters,seconds,finish,falls,support,work_J,points,fitness,leg,width,foot,mass,motor,range\n",f);}
 else io30=1;
 for(int j=0;j<4;j++){
  Entry *e=racers+j;Agent *a=e->group+i;Genes g=e->line.body;
  double t=a->ticks*H,dist=a->finished?100:fmin(99.99,position32(a)[1]);
  double fit=dist+(i>=SNAKE?0:.3*a->balance/t)-1.5*a->falls-a->offCost-.00005*a->work+(a->finished?100+(plan.seconds-t):0);
  e->distance+=dist;e->elapsed+=t;e->energy+=a->work;e->score+=a->score;e->falls+=a->falls;e->fitness+=fit;e->finishes+=a->finished;
  if(f&&fprintf(f,"%ld,%s,%d,%d,%d,%.3f,%.2f,%d,%d,%u,%d,%d,%s,%u,%.6f,%.4f,%d,%d,%.5f,%.5f,%.5f,%.6f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f\n",(long)time(NULL),FAMILY,plan.kind,i,plan.surface,gravity30[plan.gravity],winds30[plan.wind],plan.seed,plan.seconds,plan.kind==2?parent30.generation+1:(unsigned)trained30,heat30+1,j+1,e->label,plan.kind?e->line.course.round:plan.pick[j]<stored[i]?library30[i][plan.pick[j]].round:model.c[i].round,dist,t,a->finished,a->falls,a->balance/t,a->work,a->score,fit,g.leg,g.width,g.foot,g.mass,g.motor,g.range)<0)io30=1;
 }
 if(f&&fclose(f))io30=1;
 if(++heat30<3){startHeat();return 0;}
 best30=0;
 for(int j=1;j<4;j++)if(racers[j].fitness>racers[best30].fitness)best30=j;
 if(plan.kind==2){
  parent30=racers[best30].line;parent30.generation++;
  if(!write30(lineagePath,&parent30,sizeof parent30))io30=1;
 }
 return 1;
}
