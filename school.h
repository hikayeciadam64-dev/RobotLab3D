// One worker per body. Only the main thread publishes a completed update.
extern double monotonicSeconds(void);
extern int launch(int,void (*)(int));
extern int ended(int);
extern void joinJob(int);
extern int commitFile(const char*,const char*);
typedef struct {
 mjModel *m; mjData *d,*second;unsigned seeds[PAR];int parallelFrames; Learner l; Course c;
 Sample samples[COUNT];Sample *batch[COUNT];
 double gain,smooth,gap;History history;double throughput;
} School;
static School schools[CAP];
static unsigned active,asyncMask;
typedef struct {double merit,dist,up;int clean;double seconds,total;int fell,steps;} Result;
static double crossTime(double now,double from,double to){
 return now-H*clamp((to-100.)/(to-from),0,1);
}
static double finishMerit(double seconds){return 350.-seconds;}
// 12 percent headroom, two-second units. Grow gradually above the short lessons.
static int durationFor(int goal,double speed){
 if(goal<3||speed<.05)return spans[goal];
 return (int)clamp(2*ceil(.56*goals[goal]/speed-1e-8),spans[goal],MAX_SPAN);
}
static int improves(Result a,Result b){
 if(!a.clean&&b.clean)return 0;
 if(!b.clean&&a.clean)return 1;
 if(a.seconds||b.seconds)return a.seconds&&(!b.seconds||a.seconds+.002<b.seconds);
 return a.merit>b.merit+.002;
}
static Result trial(int i,School *w,Net *net,int ticks,float noise,int run){
 Agent group[CAP]={0};double dummy[CAP][6]={{0}};
 for(int j=0;j<roster;j++){dummy[j][0]=spawnX(j,w->gap);group[j].q=dummy[j];group[j].v=dummy[j]+3;}
 Course *c=&w->c;int stage=w->l.stage;
 mjData *p=noise&&(run&1)?w->second:w->d;mjModel *m=w->m;mj_resetData(m,p);
 Agent *a=group+i;a->m=m;a->p=p;a->dog=i;a->root=m->jnt_bodyid[0];a->q=p->qpos;a->v=p->qvel;a->nu=axes[i];
 a->seed=noise?w->seeds[run]:1;double *q=a->q,*v=a->v;
 q[0]=spawnX(i,w->gap);
 // Perturb initial conditions only. Nothing moves the robot except its own
 // joint commands, gravity and contacts after the episode starts.
 double error=noise?rnd(a):run==1?1.:run==2?-1.:0.;
 q[0]+=.04*error;v[0]=.06*error;v[4]=-.06*error;
 mj_forward(m,p);if(i>=CUSTOM)align34(a);q=position32(a);
 double total=0,finish=0;int used=ticks,fallen=0,recovery=0,frames=0;
 for(int t=0;t<ticks;t++){
  Sample scratch,*s=noise?w->batch[run*ticks+t]:&scratch;
  action(group,i,net,s,noise,w->gain,w->smooth,stage);
  for(int k=0;k<10;k++){
   double x=q[0],y=q[1],old=a->score,high=a->high;
   mj_step(m,p);frames++;
   int hit=contact(a);
   double tilt=p->xmat[9*a->root+8];
   bool up=a->feet&&q[2]>stance[i]&&tilt>.73;
   grade(a,x,y,q[0],q[1],hit,up);
   double reward=a->score-old;
   // Mean absolute mechanical power, not a battery estimate.
   double effort=0;
   for(int j=0;j<a->nu;j++)effort+=fabs(p->actuator_force[j]*p->actuator_velocity[j]);
   reward-=H*.002*fmin(12.,effort/a->nu);
   if(hit){fallen=1;recovery=0;}
   if(fallen){
    recovery=a->standing?recovery+1:0;
    if(recovery>=100){if(i<CUSTOM)reward+=.75;fallen=0;}
   }
   if(i>=CUSTOM){
    if(a->high>high)reward+=.2*BODY36(i).p[FORWARD34]*(stage==2?6.:4.)*fmin(a->high-high,q[1]-y);
   }else if(i>=SNAKE){
    if(a->high>high)reward+=(stage==2?6.:4.)*fmin(a->high-high,q[1]-y);
   }else if(inside(i,q[0])&&!hit){
    if(stage&&a->standing)reward-=H*(stage==1?.13:.20);
    double posture=clamp(tilt,0,1)*clamp(q[2]/m->qpos0[2],0,1);
    reward+=H*((stage==0?.45:stage==1?.22:.12)*posture-.22*fabs(v[0])-.05*(fabs(v[3])+fabs(v[4])));
    if(!stage)reward+=H*(1.6*up-1.5*fabs(v[1]));
    else if(a->high>high)
     reward+=(stage==1?4.:6.)*fmin(a->high-high,q[1]-y);
   }
   if(y<100&&q[1]>=100&&a->high>=100){
    finish=crossTime(p->time,y,q[1]);used=t+1;
    if(!a->ground&&!a->offCost)reward+=8.+.6*fmin(32.,ticks*.04-finish);
   }
   total+=reward;s->reward+=.22*reward;
   if(finish)break;
  }
  if(finish)break;
 }
 if(noise){
  for(int j=used;j<ticks;j++)*w->batch[run*ticks+j]=(Sample){.skip=1};
  float next=0,gae=0;
  for(int j=used-1;j>=0;j--){
   Sample *s=w->batch[run*ticks+j];
   gae=s->reward+.99f*next-s->value+.99f*.95f*gae;
   s->adv=gae;s->ret=gae+s->value;next=s->value;
  }
 }
 double up=a->balance/(finish?finish:ticks*.04);
 int clean=!a->offCost&&!a->ground&&inside(i,q[0])&&((i>=SNAKE&&(i<CUSTOM||!BODY36(i).p[LEGS]))||finish||a->standing);
 double dist=finish?100:fmin(q[1],a->high);
 double merit=finish&&clean?finishMerit(finish):total;
 return (Result){merit,dist,up,clean,finish,total,a->falls>0,frames};
}
static int beatsRecord(Result a,Result b){
 if(!a.clean)return 0;
 if(!b.clean)return 1;
 if(a.seconds||b.seconds)return a.seconds&&(!b.seconds||a.seconds+.002<b.seconds);
 if(fabs(a.dist-b.dist)>.001)return a.dist>b.dist;
 return a.dist>=b.dist&&a.merit>b.merit+.002;
}
static float exploration(int i,int stage,unsigned stale){
 double t=clamp((double)stale/patience[i],0.,1.);
 return spread[i]*(stage?1:.55)*(.9+.5*t);
}
static int twoWorlds=1;
static void secondWorld(int id){
 int i=id-CAP;School *w=schools+i;
 float sd=exploration(i,w->l.stage,w->c.stale);
 w->parallelFrames=0;
 for(int k=1;k<PAR;k+=2)w->parallelFrames+=trial(i,w,&w->l.net,25*w->c.span,sd,k).steps;
}
static void learn(int i){
 double started=monotonicSeconds();int frames=0;
 School *w=schools+i;Course *c=&w->c;Learner *l=&w->l;
 int ticks=25*c->span;
 float sd=exploration(i,l->stage,c->stale);
 for(int k=0;k<PAR;k++)w->seeds[k]=random32(&c->rng)|1;
 int launched=twoWorlds&&launch(i+CAP,secondWorld);
 for(int k=0;k<PAR;k+=2)frames+=trial(i,w,&l->net,ticks,sd,k).steps;
 if(launched)joinJob(i+CAP);else secondWorld(i+CAP);
 frames+=w->parallelFrames;
 c->practices+=PAR;
 optimize(l,w->batch,outputs(i),ticks*PAR,sd,rates[i],&c->rng);
 Result base=trial(i,w,&l->champ,ticks,0,0);
 Result test=trial(i,w,&l->net,ticks,0,0);
 int select=beatsRecord(test,base);
 for(int run=1;select&&run<=2;run++){
  Result next=trial(i,w,&l->net,ticks,0,run),ref=trial(i,w,&l->champ,ticks,0,run);
  if((test.clean&&!next.clean)||(test.seconds&&!next.seconds)||beatsRecord(ref,next))select=0;
 }
 if(select){l->champ=l->net;base=test;c->changes++;}
 History *h=&w->history;
 Report item={test.dist,base.dist,test.seconds,base.seconds,test.steps*H,test.up,test.total,sd,test.fell,c->span};
 float progress=l->stage?test.dist:test.up;
 if(!h->count||progress>h->watermark+.002){h->watermark=progress;c->stale=0;}
 else c->stale++;
 h->log[h->count++%HISTORY]=item;
 l->best=test.merit;l->dist=test.dist;l->up=test.up;
 // From here only the live network sets curriculum, exploration and duration.
 base=test;
 if(l->stage<2){
  Result check=trial(i,w,&l->net,ticks,0,l->pass);
  int ok=check.clean&&(l->stage?(check.dist>=1.2&&(i>=SNAKE||check.up>=.35)):(check.up>=.92&&fabs(check.dist)<.5));
  l->pass=ok?l->pass+1:0;
  if(l->pass>=3){l->stage++;l->pass=0;c->stale=0;
   h->watermark=0;}
 }
 if(l->stage==2&&base.clean&&base.dist>0){
  c->peak=fmax(c->peak,base.dist);
  c->chain=c->goal<7&&base.dist>=goals[c->goal]?c->chain+1:0;
  int promoted=c->chain>=2;
  if(promoted){c->goal++;c->chain=0;}
  int target=durationFor(c->goal,base.dist/(base.seconds?base.seconds:ticks*.04));
  if(promoted||base.seconds||target>c->span+2)
   c->span=(int)clamp(target,spans[c->goal],fmax(spans[c->goal],2*c->span));
 }else c->chain=0;
 if(c->span!=item.span){h->watermark=0;c->stale=0;}
 w->throughput=frames/fmax(1e-6,monotonicSeconds()-started);
 c->round++;
}
static bool allocation(void){
 for(int i=0;i<TOTAL;i++){
  School *w=schools+i;
  w->m=loadWorld36(files[i],roster,errorMsg);
  if(!w->m||w->m->nu!=axes[i]||(i==SNAKE&&(w->m->neq!=1||w->m->nsite!=2))||!(w->d=mj_makeData(w->m))||!(w->second=mj_makeData(w->m)))return false;
  for(int j=0;j<COUNT;j++)w->batch[j]=w->samples+j;
 }return true;}
static void beginBatch(void){
 for(int i=0;i<roster;i++)if(!((active|frozen)&(1u<<i))){
  School *w=schools+i;w->history=model.history[i];w->l=model.l[i];w->c=model.c[i];w->gain=level(.32,.68,1.);w->smooth=level(.3,.55,.8);w->gap=startGap;
  active|=1u<<i;if(launch(i,learn))asyncMask|=1u<<i;else learn(i);
 }}
static double stepsPerSecond[CAP];
static int pollSchools(int wait){
 int changed=0;
 for(int i=0;i<roster;i++){
  unsigned bit=1u<<i;if(!(active&bit))continue;
  if(asyncMask&bit){if(!wait&&!ended(i))continue;joinJob(i);asyncMask&=~bit;}
  active&=~bit;School *w=schools+i;
  if(w->c.changes!=model.c[i].changes)model.teamAt=model.it+1;
  stepsPerSecond[i]=w->throughput;model.history[i]=w->history;model.l[i]=w->l;model.c[i]=w->c;bots[i].round=w->c.round;
  model.it++;changed++;
 }return changed;}
static void finishBatch(void){pollSchools(1);}
static void releaseWorkers(void){
 finishBatch();
 for(int i=0;i<roster;i++){mj_deleteData(schools[i].second);mj_deleteData(schools[i].d);mj_deleteModel(schools[i].m);}}
