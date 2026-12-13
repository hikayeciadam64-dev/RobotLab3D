#ifdef CLASSIC
#define MODE "EVRIM"
#include "classic.h"
#else
#include "brain.h"
#include "storage.h"
#define MODE "PPO"
#endif
#include <time.h>
#include "raylib.h"
#define V(x,y,z) (Vector3){x,y,z}
#define COL(a,b,c) (Color){a,b,c,255}
#define INK COL(30,39,56)
#define ACCENT COL(23,102,219)
static void mark(float x,float z,float w,float h,Color c){DrawPlane(V(x,.003f,z),(Vector2){w,h},c);}
#include "rlgl.h"
#include "stadium.h"
static float lane(int i){return offset(i);}

#include "ouroboros.h"
#include "sisyphos.h"
#include "skin36.h"
#include "draw37.h"
static void drawRobot(Agent *a,int i,Color c,double shift,int isolated){
 if(i==ORB)orb33(a,c,shift,inspect33&&!isolated);
 if(i==SNAKE)snakeSkin32(a,c,shift);
 const Design *skin=i<CUSTOM?NULL:preview36?preview36:&BODY36(i);
 const Kit37 *kit=visualKit37?visualKit37:skin?&skin->kit:&model.original[i];
 int finish=skin?skin->p[TRIM36]:0;
 Color detail=skin?paint34[skin->p[ACCENT36]]:INK;
 mjData *d=a->p;mjModel *m=a->m;
 if(i!=SNAKE&&i!=ORB)DrawCylinder(V(shift+a->q[0],.009,-a->q[1]),i==3?.22:.41,i==3?.22:.41,.002,32,Fade(BLACK,.14));
 rlPushMatrix();rlTranslatef(shift,0,0);rlRotatef(-90,1,0,0);
 for(int j=1;j<m->ngeom;j++){if(isolated?!m->geom_bodyid[j]:owner[j]!=i)continue;
 double *q=d->geom_xpos+3*j,*r=d->geom_xmat+9*j,*s=m->geom_size+3*j;
 float t[]={r[0],r[3],r[6],0,r[1],r[4],r[7],0,r[2],r[5],r[8],0,q[0],q[1],q[2],1};
 rlPushMatrix();rlMultMatrixf(t);
 int element=index37(m,j);
 if(element>=0){
  geometry37(m,j,element<kit->count?paint34[kit->part[element].color]:c,focusGeom37==j);
  rlPopMatrix();continue;
 }
 if(j==focusGeom37)highlight37(m,j);
 if(i==SNAKE||i==ORB){rlPopMatrix();continue;}
 Color col=m->geom_group[j]==2?ColorBrightness(c,-.36):m->geom_group[j]?INK:c;
 if(skin&&m->geom_group[j]==2)col=finish==1?detail:finish==2?INK:finish==3?c:col;
 if(m->geom_type[j]==mjGEOM_BOX){
 DrawCube(V(0,0,0),2*s[0],2*s[1],2*s[2],col);
 DrawCubeWires(V(0,0,0),2*s[0],2*s[1],2*s[2],ColorBrightness(col,-.25));
 if(skin&&m->geom_group[j]==0){
  const char *name=mj_id2name(m,mjOBJ_GEOM,j);
  int front=name&&strlen(name)>6&&atoi(name+6)==skin->p[BLOCKS]-1;
  skin36(skin,c,s,front);
 }
 }else{
 DrawCapsule(V(0,0,-s[1]),V(0,0,s[1]),s[0],10,4,col);
 DrawSphereEx(V(0,0,s[1]),s[0]*1.11,8,12,finish>=2?detail:INK);}
 rlPopMatrix();}
 rlPopMatrix();}
#ifndef CLASSIC
#include "graph.h"
#endif
#include "console.h"
#include "field.h"
#include "fieldUI.h"
#include "simple.h"
#include "profiles34.h"
#include "studio34.h"
#ifdef GRU_BUILD
int memoryLab(int dual){
#else
extern int memoryLab(int);
static int standardLab(int dual);
int main(void){
 SetConfigFlags(FLAG_WINDOW_RESIZABLE|FLAG_MSAA_4X_HINT|FLAG_VSYNC_HINT);
 InitWindow(1280,760,"Robot Lab 3D  |  V37");SetWindowMinSize(920,540);SetTargetFPS(90);
 ChangeDirectory(GetApplicationDirectory());
 int mode=chooseMode();
 if(mode<0){CloseWindow();return 0;}
 BeginDrawing();ClearBackground(DARK);DrawText("Fizik ortamlari hazirlaniyor...",48,48,23,MINT);EndDrawing();
 return mode&1?memoryLab(mode>>1):standardLab(mode>>1);
}
static int standardLab(int dual){
#endif
 twoWorlds=dual;
 SetWindowTitle("Robot Lab 3D  |  V37  |  " ARCH);

 bool fixed=false;
 if(!loadAll((unsigned)time(NULL))){
 while(!WindowShouldClose()){BeginDrawing();ClearBackground(WHITE);DrawText("Model acilamadi. ZIP dosyasinin tamamini cikarin.",30,50,24,RED);DrawText(errorMsg,30,100,16,INK);EndDrawing();}CloseWindow();return 1;}
#ifndef CLASSIC
 initialize((unsigned)time(NULL));restore();
 if(!allocation()){
 while(!WindowShouldClose()){BeginDrawing();ClearBackground(WHITE);DrawText("Egitim dosyasi eksik. ZIP arsivinin tamamini cikarin.",30,50,22,RED);EndDrawing();}
 CloseWindow();return 2;}

 int needs37=total36(&model)>TOTAL;
 for(int j=0;j<TOTAL;j++)needs37|=model.original[j].count||model.original[j].ns;
 if(needs37&&!edit36(0,NULL,(unsigned)time(NULL),1))saveError=2;
 for(int k=0;k<roster;k++){loadArchive(k);if(!saveError)capture30(k,0);}
 bool watch=false;float savedTime=0;
 #endif
 Color colors[CAP]={COL(11,167,229),COL(255,111,50),COL(36,195,122),COL(185,137,255),COL(255,61,82),COL(255,201,46)};
 for(int i=0;i<roster;i++)team18[i]=colors[i]=racer37(i);
 bool race=false,pause=false,wide=false,drag=false;
 const char *stages[]={"Denge","Ilerle","Hiz"};

 int focus=0;double acc=0;
 float yaw=2.92,pitch=.35,dist=8;
 SetExitKey(KEY_NULL);
 int page=0,grab=0,selected=0,rate=0;
 bool experiment=false,workshop=false;
 while(!WindowShouldClose()){
 int w=GetScreenWidth(),h=GetScreenHeight();
 TrackBar35 bar=bar35(w,h);
 float dt=fmin(GetFrameTime(),.09);
 Vector2 m=GetMousePosition(),delta=GetMouseDelta();
 if(workshop){
  workshop=false;
  BeginDrawing();ClearBackground(DARK);DrawText("Atolye hazirlaniyor...",44,46,21,MINT);EndDrawing();
  finishBatch();if(!saveError)persist();
  int choice=studio34(selected);
  if(!choice)break;
  if(choice>=2){
   for(int i=0;i<roster;i++)team18[i]=colors[i]=racer37(i);
   if(choice==4){acc=0;continue;}
   selected=choice==2?edited36:0;focus=choice==2?edited36+1:0;
   pause=race=watch=wide=drag=false;dist=8;
  }
  acc=0;continue;
 }
 if(experiment){
  experiment=false;
  BeginDrawing();ClearBackground(DARK);DrawText("Egitim adimi tamamlaniyor...",48,52,21,MINT);EndDrawing();
  finishBatch();if(!saveError){persist();for(int k=0;k<roster;k++)capture30(k,0);}
  plan.body=selected;
  if(!fieldMenu(colors))break;
  acc=0;continue;
 }
 if(IsKeyPressed(KEY_ESCAPE))page=page>=HISTORY31?LAB31:page?TRACK31:MENU31;
 if(!IsMouseButtonDown(0)||page)drag=false;
 if(!IsMouseButtonDown(0)||page)grab=0;
 if(!page){
  if(IsKeyPressed(KEY_SPACE))pause=!pause;
  if(IsMouseButtonPressed(0)){
   drag=m.y>74&&m.y<bar.y&&!grab;
   int cw=(w-18)/(roster+1);
   for(int i=0;i<roster;i++){
    int left=cardX32(i,w);
    if(hitBox(m,left,12,cw-6,57)){focus=focus==i+1?0:i+1;selected=i;wide=false;}
   }
  }
  if(drag){yaw-=delta.x*.006;pitch=clamp(pitch+delta.y*.006,.04,1.53);wide=false;}
  float wheel=GetMouseWheelMove();if(wheel&&!grab&&!onBar35(bar,m)){dist=clamp(dist*pow(.88,wheel),2,130);wide=false;}
 }
 savedTime=fmax(0,savedTime-dt);
 bool stopped=pause||page==MENU31||page==LAB31;
 if(!stopped&&!race){
 unsigned before=model.it;
 if(pollSchools(0)){
 for(int k=0;k<roster;k++)if(!saveError)capture30(k,0);

 if(before/32!=model.it/32&&persist())savedTime=1.1;
 }
 beginBatch();
 }
 if(!stopped)acc+=dt*rates31[rate];
 while(!stopped&&acc>=H){acc-=H;
 #ifdef CLASSIC
 if(!timer&&!fixed){for(int i=0;i<roster;i++)bots[i].q[0]+=.04*rnd(bots+i);mj_forward(world,state);}
 advance(race);
 #else
 if(!timer){
 newStart(fixed);
 for(int i=0;i<roster;i++)shown[i]=(race||watch)?model.l[i].champ:model.l[i].net;
 }
 advance(race||watch);
 #endif

 #ifndef CLASSIC
 if(race&&!timer&&persist())savedTime=1.1;
 #endif
 }
 double *q=position32(bots+(focus?focus-1:0));
 double xl=1e6,xr=-1e6,yl=1e6,yr=-1e6;
 for(int i=0;i<roster;i++){double *b=position32(bots+i);xl=fmin(xl,b[0]+lane(i));xr=fmax(xr,b[0]+lane(i));yl=fmin(yl,b[1]);yr=fmax(yr,b[1]);}
 float X=wide?mid36(roster):focus?lane(focus-1)+q[0]:(xl+xr)/2,Z=wide?-50:focus?-q[1]:-(yl+yr)/2;
 float A=wide?PI/2:yaw,P=wide?1.49:pitch,D=wide?fmax(4*(EDGE+2),139.0*h/w):focus?(focus>=7?dist*.42:focus==6?fmax(1.18,dist*.227):focus==4?dist*.28:focus==5?dist*.43:dist*.56):fmax(dist,3+fmax(.88,1.48*h/w)*hypot(xr-xl,yr-yl)+.30*(yr-yl));
 inspect33=focus==6&&!wide;
 float targetY=focus>=7&&!wide?fmax(.22,q[2]*.67):inspect33?q[2]:focus==5&&!wide?fmax(.17,q[2]):.78;
 Camera3D cam={V(X+D*sin(A)*cos(P),targetY+D*sin(P),Z+D*cos(A)*cos(P)),V(X,targetY,Z),V(0,1,0),48,CAMERA_PERSPECTIVE};
 BeginDrawing();ClearBackground(COL(166,218,245));BeginMode3D(cam);track(cam,GetTime(),false);
 for(int i=0;i<roster;i++)drawRobot(bots+i,i,colors[i],lane(i),0);
 for(int i=0;i<roster;i++)for(int j=i+1;j<roster;j++)if(flash[i][j]){
 double *t=point[i][j];Vector3 pt=V(t[0],t[2],-t[1]);float age=1-flash[i][j]/90.f;
 for(int k=0;k<12;k++){
 float a=k*PI/6,dx=cosf(a),dz=sinf(a),dy=.4+.3*(k%3);
 float R=.08+.45*age,r=R-.09*(1-age);
 DrawLine3D(V(pt.x+r*dx,pt.y+r*dy,pt.z+r*dz),V(pt.x+R*dx,pt.y+R*dy,pt.z+R*dz),Fade(k%2?GOLD:WHITE,1-age));}
 DrawCircle3D(pt,.09+.42*age,V(1,0,0),90,Fade(GOLD,1-age));}
 EndMode3D();
 int order[CAP],rank[CAP];standings(order,rank);
 Vector2 badges[CAP];int count=0;
 for(int i=0;i<roster;i++){
 double *q=position32(bots+i);Vector2 s=GetWorldToScreen(V(q[0],q[2]+(i==0?1.1:i==3?.55:.65),-q[1]),cam);
 if(s.y>15&&s.y<bar.y-17&&s.x>18&&s.x<w-18){
 Vector2 base=s;
 if(s.y<90)s.y=90;
 for(int k=0;k<count;k++)if(fabs(s.x-badges[k].x)<31&&fabs(s.y-badges[k].y)<31){s.y=badges[k].y+32;k=-1;}
 if(s.y>=bar.y-17)continue;
 badges[count++]=s;DrawLineEx(base,s,2,colors[i]);
 DrawCircleV(s,15,colors[i]);DrawCircleV(s,12,INK);
 const char *digit=rank[i]?TextFormat("%d",rank[i]):"-";
 DrawText(digit,s.x-MeasureText(digit,18)/2,s.y-9,18,rank[i]==1?GOLD:WHITE);}}
 bool again=false,change=false;
 if(!page){
  cards31(w,focus,race,watch,pause,rank,colors);
  switch(trackControls35(bar,&grab,pause,rate,race,wide,race||model.it>0)){
   case PAUSE35:pause=!pause;break;
   case SPEED35:rate=(rate+1)%6;break;
   case RACE35:change=true;break;
   case RESTART35:again=true;winner=-1;break;
   case VIEW35:wide=!wide;focus=0;break;
   case MENU35:page=MENU31;break;
  }
  if(winner>=0&&timer*H<2.5){
   tile(w/2-123,82,246,32,INK);
   center31(winner==roster?"Berabere":TextFormat("Son tur   %s   %.2f m",names[winner],previous[winner]),w/2,90,16,GOLD);
  }
 }else{
  DrawRectangle(0,0,w,h,Fade(DARK,.55));
  int x=w/2-262,t=h/2-183;
  if(page==MENU31){
   t=h/2-64;
   tile(x-26,t-24,576,176,DARK);
   DrawText("Menu",x,t+3,26,WHITE);
   if(IsMouseButtonPressed(0)&&!hitBox(m,x-26,t-24,576,176))page=TRACK31;
   else if(button30(x,t+49,169,"Laboratuvar",0))page=LAB31;
   else if(button30(x+177,t+49,170,"Robot atolyesi",1)){page=TRACK31;workshop=true;}
   else if(button30(x+355,t+49,169,"Piste don",0))page=TRACK31;
   DrawText("Kayit otomatik. Pencereyi kapatarak cikabilirsin.",x,t+105,14,MUTED);
  }else if(page==LAB31){
   tile(x-26,t-24,576,414,DARK);
   DrawText("Laboratuvar",x,t+3,26,WHITE);
   if(button30(x+412,t,112,"Kapat",0)||(IsMouseButtonPressed(0)&&!hitBox(m,x-26,t-24,576,414)))page=TRACK31;
   else{
    for(int i=0;i<roster;i++){
     int cols=roster>7?(roster+1)/2:roster,step=528/cols;
     if(button30(x+step*(i%cols),t+(roster>7?40:57)+37*(i/cols),step-3,names[i],i==selected))selected=i;
    }
    DrawText(TextFormat("%s  (%s)    /    PPO %u    /    %s",names[selected],species32[selected],model.c[selected].round,stages[model.l[selected].stage]),x,t+117,16,colors[selected]);
    if(button30(x,t+141,170,"Gelisim",0))page=HISTORY31;
    if(button30(x+177,t+141,170,"Sinir agi",0))page=NET31;
    if(button30(x+354,t+141,170,"Son yarislar",0))page=RESULTS31;
    if(!race){
     if(button30(x,t+188,258,frozen&(1u<<selected)?"Egitimini surdur":"Egitimini durdur",0))frozen^=1u<<selected;
     if(button30(x+266,t+188,258,watch?"Canli egitimi izle":"Rekor modelini izle",0)){watch=!watch;again=true;page=0;}
    }else DrawText("Yaris sirasinda egitim durur.",x,t+196,16,MUTED);
    if(button30(x,t+235,258,fixed?"Baslangic sabit":"Baslangic degisken",0)){fixed=!fixed;again=true;page=0;}
    if(button30(x+266,t+235,258,savedTime>0?"Kaydedildi":"Kaydet ve arsivle",0)&&!saveError){
     finishBatch();if(persist()){for(int i=0;i<roster;i++)capture30(i,1);savedTime=1.5;}
    }
    if(button30(x,t+303,170,"Geri",0))page=MENU31;
    if(button30(x+177,t+303,347,"Deneyler",1)){experiment=true;page=0;}
   }
  }else{
   int right=w/2,top=h/2;
   if(page==NET31){monitor(w,h,selected,m,race||watch);right+=436;top-=248;}
   if(page==HISTORY31){drawHistory(w,h,colors,selected+1);right+=414;top-=237;}
   if(page==RESULTS31){drawRaces(w,h,colors);right+=363;top-=145;}
   if(button30(right-110,top+9,94,"Geri",0))page=LAB31;
  }
 }
 if(saveError){int sy=page?h-43:bar.y-42;tile(12,sy,172,34,DARK);DrawText(saveError==2?"Kayit bozuk":"Kayit hatasi",23,sy+9,16,PEACH);}
 if(change){
  if(!race&&active)finishBatch();
  race=!race;lap=1;winner=-1;memset(wins,0,sizeof wins);
 }
 if(change||again){restartRound();acc=0;pause=false;}
 EndDrawing();}
 releaseWorkers();persist();
 mj_deleteData(state);mj_deleteModel(world);
 CloseWindow();return 0;}
