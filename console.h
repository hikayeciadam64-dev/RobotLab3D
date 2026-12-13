#define DARK COL(12,20,34)
#define PANEL COL(24,37,56)
#define LINE COL(53,73,94)
#define MINT COL(76,231,187)
#define PEACH COL(255,147,103)
#define MUTED COL(156,180,203)
#ifdef GRU_BUILD
#define ARCH "GRU 128 + 64"
#else
#define ARCH "PPO 32"
#endif
static void tile(int x,int y,int w,int h,Color col){
 DrawRectangleRounded((Rectangle){x,y,w,h},.15,8,col);
}
static bool hitBox(Vector2 m,int x,int y,int w,int h){
 return m.x>=x&&m.x<x+w&&m.y>=y&&m.y<y+h;
}
#if !defined(GRU_BUILD) || defined(TOOL_PREVIEW)
static void launchView(int w,int h,int choice,int dual,Vector2 mouse,bool old,bool memory){
 int x=w/2-422,y=h/2-233;
 ClearBackground(DARK);
 for(int j=0;j<h;j+=28)for(int i=0;i<w;i+=28)DrawPixel(i,j,LINE);
 DrawText("ROBOT LAB",x,y,48,WHITE);DrawText("3D",x+MeasureText("ROBOT LAB",48)+22,y,48,MINT);
 DrawText("100 METRE    /    V37",x+2,y+61,15,MUTED);
 for(int i=0;i<2;i++){
  int l=x+430*i,t=y+105;bool active=choice==i;
  Color tint=i?MINT:SKYBLUE;
  tile(l,t,414,204,active?tint:LINE);
  tile(l+2,t+2,410,200,active?COL(28,48,67):PANEL);
  DrawText(i?"02   /   HAFIZALI":"01   /   STANDART",l+23,t+22,15,tint);
  DrawText(i?"PPO + GRU":"PPO",l+22,t+51,31,WHITE);
  DrawText(i?"128 noron + 64 hafiza birimi":"32 noron",l+23,t+99,16,MUTED);
  DrawText(i?"Onceki adimlari kullanir":"Anlik gozlemlerle ogrenir",l+23,t+122,15,MUTED);
  DrawText((i?memory:old)?"Kayit bulundu":"Sifirdan basla",l+23,t+163,17,tint);
  for(int j=0;j<4;j++)for(int k=0;k<3;k++)DrawLine(l+286,t+30+j*12,l+318,t+36+k*12,Fade(tint,.35));
  for(int j=0;j<4;j++)DrawCircle(l+286,t+30+j*12,3,tint);
  for(int j=0;j<3;j++)DrawCircle(l+318,t+36+j*12,4,tint);
  if(i)DrawRing((Vector2){l+330,t+48},11,13,-120,120,32,tint);
  DrawCircleLines(l+382,t+30,9,active?tint:MUTED);if(active)DrawCircle(l+382,t+30,5,tint);
 }
 DrawText("PARALEL EGITIM",x,y+337,14,MUTED);
 for(int j=0;j<2;j++){
  tile(x+162+j*150,y+323,143,42,dual==j?MINT:PANEL);
  DrawText(j?"12-20 ortam":"6-10 ortam",x+197+j*150,y+336,16,dual==j?DARK:WHITE);
 }
 DrawText(dual?"Her robot icin iki fizik ortami":"Daha dusuk islemci yuku",x+479,y+337,15,MUTED);
 tile(x,y+385,844,53,hitBox(mouse,x,y+385,844,53)?WHITE:MINT);
 const char *msg="Baslat";DrawText(msg,x+422-MeasureText(msg,20)/2,y+401,20,DARK);
 DrawText("Kayitlar ayri tutulur",x+844-MeasureText("Kayitlar ayri tutulur",14),y+453,14,MUTED);
}
static int chooseMode(void){
 int choice=0,dual=1;
 bool old=FileExists("ppo37-A.bin")||FileExists("ppo37-B.bin")||FileExists("ppo36-A.bin")||FileExists("ppo36-B.bin")||FileExists("ppo34-A.bin")||FileExists("ppo34-B.bin")||FileExists("ppo33-A.bin")||FileExists("ppo33-B.bin")||FileExists("ppo32-A.bin")||FileExists("ppo32-B.bin")||FileExists("ppo25-A.bin")||FileExists("ppo25-B.bin")||FileExists("ppo24-A.bin")||FileExists("ppo24-B.bin");
 bool memory=FileExists("gru37-A.bin")||FileExists("gru37-B.bin")||FileExists("gru36-A.bin")||FileExists("gru36-B.bin")||FileExists("gru34-A.bin")||FileExists("gru34-B.bin")||FileExists("gru33-A.bin")||FileExists("gru33-B.bin")||FileExists("gru32-A.bin")||FileExists("gru32-B.bin")||FileExists("gru27-A.bin")||FileExists("gru27-B.bin");
 while(!WindowShouldClose()){
  int w=GetScreenWidth(),h=GetScreenHeight(),x=w/2-422,y=h/2-233;
  Vector2 m=GetMousePosition();bool click=IsMouseButtonPressed(0);
  for(int j=0;j<2;j++){
   if((click&&hitBox(m,x+430*j,y+105,414,204)))choice=j;
   if(click&&hitBox(m,x+162+j*150,y+323,143,42))dual=j;
  }
  if(IsKeyPressed(KEY_ENTER)||(click&&hitBox(m,x,y+385,844,53)))return choice+dual*2;
  BeginDrawing();launchView(w,h,choice,dual,m,old,memory);EndDrawing();
 }return -1;
}
#endif
static void signals(const float *value,int count,int x,int y,Vector2 mouse){
 for(int j=0;j<count;j++){
  int l=x+20*(j%16),t=y+16*(j/16);
  float v=value[j];Color color=v>=0?MINT:PEACH;
  DrawRectangle(l,t,17,13,LINE);DrawRectangle(l,t,17,13,Fade(color,clamp(fabs(v)*2,0,1)));
  if(hitBox(mouse,l,t,20,16)){
   DrawRectangleLines(l,t,17,13,WHITE);
   DrawText(TextFormat("#%d  %+.4f",j+1,v),x+187,y-22,14,WHITE);
  }
 }
}
static void monitor(int w,int h,int id,Vector2 mouse,bool record){
 int x=w/2-436,y=h/2-248,l=x+24,r=x+392;
 Agent *a=bots+id;int root=a->root;
 double *com=a->p->subtree_com+3*root;
 tile(x,y,872,496,Fade(DARK,.98f));
 DrawText(TextFormat("%s    /    %s",names[id],ARCH),l,y+17,22,WHITE);
 DrawText(record?"REKOR":"EGITIM",r,y+21,15,MINT);
 DrawLine(l,y+52,x+846,y+52,LINE);
 DrawText(TextFormat("KATMAN   /   %d",WIDTH),l,y+69,15,MUTED);
 signals(a->hidden,WIDTH,l,y+91,mouse);
#ifdef GRU_BUILD
 DrawText("GRU   /   64",l,y+234,15,MUTED);
 signals(a->memory,64,l,y+256,mouse);
#else
 DrawText("Anlik sinir agi",l,y+156,23,WHITE);
 DrawText("Bu modelin tekrarlayan katmani yok.",l,y+190,16,MUTED);
#endif
 DrawText("+ Pozitif",l,y+333,14,MINT);DrawText("- Negatif",l+90,y+333,14,PEACH);
 DrawText("Deger icin hucreye gel",l+181,y+333,13,MUTED);
 DrawLine(l,y+361,l+323,y+361,LINE);
 DrawText("KUTLE MERKEZI    /    X   Y   Z   (m)",l,y+377,14,MUTED);
 DrawText(TextFormat("%+.2f      %+.2f      %+.2f",com[0],com[1],com[2]),l,y+399,20,WHITE);
 DrawText(id>=SNAKE?"ZEMIN TEMASI":"AYAK DESTEGI",l,y+437,13,MUTED);
 DrawText(TextFormat("%.1f N",a->force),l,y+457,18,WHITE);
 DrawText("PIST PUANI",l+174,y+437,13,MUTED);
 DrawText(TextFormat("%+.2f / sn",a->rewardRate),l+174,y+457,18,a->rewardRate<0?PEACH:MINT);
 if(id==SNAKE)DrawText(TextFormat("Kilit %s   /   Uclar %.1f cm",a->p->eq_active[0]?"kapali":"acik",100*portGap(a->p)),r+101,y+21,14,PEACH);
 if(id>=CUSTOM)DrawText(TextFormat("%d girdi  /  %d motor",24+2*a->nu+BODY36(id).p[LEGS],a->nu),r+96,y+21,14,MINT);
 if(id==ORB){
  DrawText("HAREKETLI KUTLELER",r,y+69,16,MUTED);
  for(int i=0;i<3;i++){
   int row=y+106+i*74;
   double pos=a->q[7+i],target=a->p->ctrl[a->first+i];
   DrawText(TextFormat("%c     %+.1f cm",'X'+i,pos*100),r,row,17,ballast33[i]);
   DrawText(TextFormat("Hedef  %+.1f cm     %+.1f N",100*target,a->p->actuator_force[a->first+i]),r+175,row,15,WHITE);
   DrawRectangle(r,row+34,420,4,LINE);
   DrawRectangle(r+209,row+27,2,18,MUTED);
   DrawRectangle(r+209+target*900,row+28,3,16,WHITE);
   DrawCircle(r+210+clamp(pos,-.225,.225)*900,row+36,8,ballast33[i]);
  }
  DrawText("Beyaz cizgi hedefi, renkli nokta konumu gosterir.",r,y+338,14,MUTED);
  DrawText("KUTLE MERKEZI KAYMASI (cm)",r,y+377,14,MUTED);
  DrawText(TextFormat("%+.2f      %+.2f      %+.2f",100*(com[0]-a->q[0]),100*(com[1]-a->q[1]),100*(com[2]-a->q[2])),r,y+399,20,WHITE);
 }else{
 DrawText("MOTOR   /   HEDEF (rad)   +   TORK (Nm)",r,y+69,15,MUTED);
 int picked=0;
 for(int j=0;j<a->nu;j++){
  int m=a->first+j,px=r+(j/21)*230,py=y+98+j%21*14;
  double target=a->p->ctrl[m],force=a->p->actuator_force[m];
  if(hitBox(mouse,px,py-3,223,14)){picked=j;DrawRectangle(px,py-3,223,14,LINE);}
  DrawText(TextFormat("%02d",j+1),px,py-1,11,MUTED);
  double vals[2]={target,force};
  for(int k=0;k<2;k++){
   int base=px+65+95*k,len=(int)(41*tanh(vals[k]*(k?.1:1.5)));
   DrawRectangle(base-42,py+2,84,5,LINE);
   DrawRectangle(base+(len<0?len:0),py+2,abs(len),5,k?GOLD:SKYBLUE);
   DrawPixel(base,py+4,WHITE);
  }
 }
 int m=a->first+picked;
 const char *joint=mj_id2name(a->m,mjOBJ_JOINT,a->m->actuator_trnid[2*m]);
 char label[32];
 if(id>=CUSTOM){
  int k=a->m->actuator_trnid[2*m],body=a->m->jnt_bodyid[k];
  const char *n=mj_id2name(a->m,mjOBJ_GEOM,a->m->body_geomadr[body]);
  if(n){
   const double *axis=a->m->jnt_axis+3*k;
   char ch=axis[0]>.5?'X':axis[1]>.5?'Y':'Z';
   const char *part=n+2;
   if(!strncmp(part,"core",4))snprintf(label,sizeof label,"Govde %d / %c",atoi(part+4)+1,ch);
   else{
    int tail=!strncmp(part,"tail",4),arm=!strncmp(part,"arm",3),at=tail?4:3;
    snprintf(label,sizeof label,"%s %d%c / %c",tail?"Kuyruk":arm?"Kol":"Bacak",atoi(part+at+1)+1,part[at],ch);
   }
   joint=label;
  }
 }
 DrawText(TextFormat("%02d  %s   %+.3f rad   %+.3f Nm",picked+1,joint?joint:"-",a->p->ctrl[m],a->p->actuator_force[m]),r,y+399,16,WHITE);
 }
 DrawText("MEKANIK GUC",r,y+437,13,MUTED);DrawText("TOPLAM MUTLAK IS",r+230,y+437,13,MUTED);
 DrawText(TextFormat("%.2f W",a->power),r,y+457,18,WHITE);
 DrawText(TextFormat("%.2f J",a->work),r+230,y+457,18,WHITE);
}
