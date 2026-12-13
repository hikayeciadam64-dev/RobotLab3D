enum { TRACK31, MENU31, LAB31, HISTORY31, NET31, RESULTS31 };
static const float rates31[]={1,2,4,8,16,.25};
static void center31(const char *s,int x,int y,int size,Color c){
 DrawText(s,x-MeasureText(s,size)/2,y,size,c);
}
static const char *species32[CAP]={"Insan","Kopek","Bocek","Serce","Yilan","Kure","Ozel","Ozel","Ozel","Ozel"};
static int cardX32(int i,int w){
 int col=roster-(laneIndex36(i)+(roster-TOTAL)/2);
 return 12+col*((w-18)/(roster+1));
}
static void cards31(int w,int focus,int race,int watch,int pause,int *rank,Color *colors){
 int cw=(w-18)/(roster+1),mid=9+cw/2;
 for(int i=0;i<roster;i++){
  int x=cardX32(i,w),b=cw-6;
  bool hot=hitBox(GetMousePosition(),x,12,b,57);
  Color c=colors[i];
  if(focus==i+1)tile(x-2,10,b+4,61,c);
  tile(x,12,b,57,hot?LINE:DARK);
  const char *title=rank[i]?TextFormat("%d. %s",rank[i],names[i]):names[i];
  int fs=b<140?13:b<173?15:17;while(fs>10&&MeasureText(title,fs)>b-12)fs--;DrawText(title,x+7,20,fs,c);
  const char *d=TextFormat("%.2f m",fabs(distanceNow(i))<.005?0.:distanceNow(i));
  int size=b<104?12:14;DrawText(d,x+b-6-MeasureText(d,size),41,size,WHITE);
  Agent *a=bots+i;
  const char *status=a->finished?TextFormat("%.2f sn",a->ticks*H):!rank[i]?"Pist disi":a->reason?"Yerde":hot?species32[i]:race?TextFormat("%d galibiyet",wins[i]):TextFormat("%s %u",frozen&(1u<<i)?"Durdu":"PPO",model.c[i].round);
  if(i==SNAKE&&a->p->eq_active[0]&&!a->finished)status="Kilitli";

  int avail=b-15-MeasureText(d,size),ss=13;
  if(MeasureText(status,ss)>avail)status=a->finished?TextFormat("%.1fs",a->ticks*H):race?TextFormat("%d",wins[i]):TextFormat("%u",model.c[i].round);
  while(ss>10&&MeasureText(status,ss)>avail)ss--;
  if(MeasureText(status,ss)>avail)status="";
  DrawText(status,x+5,41,ss,a->finished?GOLD:!rank[i]||a->reason?PEACH:MUTED);
  DrawRectangle(x+11,59,b-22,3,LINE);
  DrawRectangle(x+11,59,(b-22)*clamp(distanceNow(i)*.01,0,1),3,c);
 }
 tile(12,12,cw-6,57,DARK);
 if(cw<104)center31(pause?"DURDU":race?"YARIS":watch?"REKOR":"EGITIM",mid,20,11,MUTED);
 else center31(TextFormat(cw<145?"%s  %d":"%s   /   TUR %d",pause?"DURDU":race?"YARIS":watch?"REKOR":"EGITIM",lap),mid,20,cw<145?11:cw<175?12:14,MUTED);
 center31(TextFormat("%.2f sn",(ROUND_STEPS-timer)*H),mid,39,cw<104?14:cw<140?17:22,timer>=ROUND_STEPS-500?PEACH:MINT);
}

// All positions are shared by painting, slider capture and camera exclusion.
typedef struct {
 int x,y,w,sw;
 int bx[6],bw[6];
} TrackBar35;
enum {PAUSE35, SPEED35, RACE35, RESTART35, VIEW35, MENU35};
static TrackBar35 bar35(int w,int h){
 TrackBar35 b={0};
 b.w=(int)fmin(w-24,1240);
 b.x=(w-b.w)/2;b.y=h-76;
 int extra=b.w-896;
 b.sw=160+extra*88/344;
 int at=b.x+10+2*b.sw+16+18;
 const int widths[]={78,48,95,130,88,53};
 const int grow[]={26,18,31,46,30,17};
 for(int k=0;k<6;k++){
  b.bx[k]=at;
  b.bw[k]=k==5?b.x+b.w-10-at:widths[k]+grow[k]*extra/344;
  at+=b.bw[k]+6;
 }
 return b;
}
static int onBar35(TrackBar35 b,Vector2 m){
 return hitBox(m,b.x,b.y,b.w,64);
}
static int step35(int x,int y,int positive,Vector2 m){
 int hot=hitBox(m,x,y,26,26);
 tile(x,y,26,26,hot?LINE:PANEL);
 DrawRectangle(x+8,y+12,10,2,WHITE);
 if(positive)DrawRectangle(x+12,y+8,2,10,WHITE);
 return hot&&IsMouseButtonPressed(0);
}
static void adjust35(TrackBar35 b,int id,int *grab){
 int time=id==1,x=b.x+10+(id-1)*(b.sw+16),y=b.y+7,w=b.sw;
 int lo=time?1:0,hi=time?240:100;
 int *v=time?&nextSeconds:&intensity;
 int left=x+37,len=w-74,cy=y+34;
 Vector2 m=GetMousePosition();
 int hover=hitBox(m,left-8,cy-13,len+16,26);
 if(IsMouseButtonPressed(0)&&hover)*grab=id;
 if(*grab==id)*v=(int)clamp(round(lo+(m.x-left)*(hi-lo)/len),lo,hi);
 if(step35(x,cy-13,0,m)&&*v>lo)--*v;
 if(step35(x+w-26,cy-13,1,m)&&*v<hi)++*v;
 int pending=time&&nextSeconds!=seconds;
 Color tint=pending?GOLD:MINT;
 const char *label=time?(pending?"Sonraki tur":"Tur suresi"):"Hareket";
 const char *s=TextFormat(time?"%d sn":"%d / 100",*v);
 DrawText(label,x+2,y+1,14,MUTED);
 DrawText(s,x+w-2-MeasureText(s,15),y,15,tint);
 int offset=(int)round((double)(*v-lo)*len/(hi-lo));
 DrawRectangle(left,cy-2,len,4,LINE);
 DrawRectangle(left,cy-2,offset,4,tint);
 DrawCircle(left+offset,cy,hover||*grab==id?7:5.5,*grab==id?WHITE:tint);
}
static int trackControls35(TrackBar35 b,int *grab,int paused,int rate,int race,int wide,int ready){
 tile(b.x,b.y,b.w,64,DARK);
 int split=b.x+10+b.sw+8;
 DrawLine(split,b.y+11,split,b.y+53,LINE);
 DrawLine(b.bx[0]-9,b.y+11,b.bx[0]-9,b.y+53,LINE);
 adjust35(b,1,grab);
 adjust35(b,2,grab);
 const char *labels[]={paused?"Devam":"Duraklat",TextFormat("%gx",rates31[rate]),
   race?"Egitime don":ready?"Yaris":"Hazirlaniyor","Turu yeniden baslat",wide?"Normal kamera":"Kus bakisi","Menu"};
 int action=-1;
 for(int j=0;j<6;j++){
  int activeButton=(j==PAUSE35&&paused)||(j==RACE35&&ready)||(j==VIEW35&&wide);
  if(button30(b.bx[j],b.y+15,b.bw[j],labels[j],activeButton)&&(j!=RACE35||ready))action=j;
 }
 return action;
}
