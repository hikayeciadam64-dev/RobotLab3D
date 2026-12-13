// Native workbench. A draft owns a private MuJoCo model and never edits a live worker.
typedef struct {
 Design d;
 int tab,grab,edit,drag,ok,fileIdx,slot,preset;
 float yaw,pitch,zoom;
 mjModel *m;mjData *p;
 char note[128];double until;
 FilePathList list;
} Studio34;
static void note34(Studio34 *s,const char *t){
 snprintf(s->note,sizeof s->note,"%s",t);s->until=GetTime()+3.;
}
static void discard34(Studio34 *s){
 if(s->p)mj_deleteData(s->p);if(s->m)mj_deleteModel(s->m);
 s->p=NULL;s->m=NULL;
}
static void refresh34(Studio34 *s){
 s->ok=0;Design copy=s->d;strcpy(copy.name,"Preview");
 if(!valid34(&copy))return;
 mjModel *m=compile34(&copy,0,errorMsg);
 if(!m)return;
 mjData *p=mj_makeData(m);
 if(!p){mj_deleteModel(m);return;}
 mj_forward(m,p);p->qpos[1]-=p->subtree_com[4];mj_forward(m,p);
 discard34(s);s->m=m;s->p=p;s->ok=1;
}
static void stage34(Studio34 *s){
 Color color=paint34[s->d.p[TINT34]];
 for(int j=-20;j<=20;j++){
  Color line=j%5?COL(30,47,65):COL(40,62,82);
  DrawLine3D(V(.25*j,-.05,-5),V(.25*j,-.05,5),line);
  DrawLine3D(V(-5,-.05,.25*j),V(5,-.05,.25*j),line);
 }
 DrawCylinder(V(0,-.041,0),1.37,1.37,.024,80,ColorBrightness(color,-.28));
 DrawCylinder(V(0,-.017,0),1.37,1.37,.026,80,COL(33,53,73));
 for(int j=0;j<64;j++){
  float a=j*PI/32,b=j%4?1.265f:1.22f;
  DrawLine3D(V(b*cosf(a),0,b*sinf(a)),V(1.30*cosf(a),0,1.30*sinf(a)),j%4?LINE:color);
 }
 DrawCircle3D(V(0,0,0),1.16,V(1,0,0),90,LINE);
 DrawCircle3D(V(0,0,0),.86,V(1,0,0),90,LINE);
 for(int j=-1;j<=1;j+=2)DrawCylinderEx(V(j*.10,.005,-1.04),V(0,.005,-1.14),.013,.013,6,color);
 if(s->p){
  Agent draft={.p=s->p,.m=s->m,.root=1,.q=s->p->qpos,.dog=CUSTOM};
  preview36=&s->d;drawRobot(&draft,CUSTOM,color,-2.5,1);preview36=NULL;
 }
}
static void loadDesign34(Studio34 *s,const char *path){
 Design d;
 if(parse34(path,&d)){s->d=d;s->edit=0;s->preset=-1;refresh34(s);note34(s,"Tasarim acildi");}
 else note34(s,"Gecersiz tasarim dosyasi");
}
static int field34(Studio34 *s,int key,int x,int y,int w,const char *title,const char *unit){
 int *v=s->d.p+key,old=*v,span=max34[key]-min34[key];
 int start=x+37,len=w-74;
 Vector2 m=GetMousePosition();
 DrawText(title,x,y,15,WHITE);
 const char *value=TextFormat("%d%s",*v,unit);
 DrawText(value,x+w-MeasureText(value,15),y,15,MINT);
 y+=20;
 if(IsMouseButtonPressed(0)){
  if(hitBox(m,x,y-3,28,27)&&*v>min34[key])--*v;
  if(hitBox(m,x+w-28,y-3,28,27)&&*v<max34[key])++*v;
  if(hitBox(m,start-6,y-3,len+12,26))s->grab=key+1;
 }
 if(s->grab==key+1)*v=clamp(round(min34[key]+(m.x-start)*span/len),min34[key],max34[key]);
 int dx=len*(*v-min34[key])/span;
 DrawRectangle(start,y+8,len,4,LINE);DrawRectangle(start,y+8,dx,4,MINT);
 DrawCircle(start+dx,y+10,5.5,s->grab==key+1?WHITE:MINT);
 for(int j=0;j<2;j++){
  int at=j?x+w-28:x;tile(at,y-2,28,24,hitBox(m,at,y-2,28,24)?LINE:PANEL);
  center31(j?"+":"-",at+14,y+2,16,WHITE);
 }
 return old!=*v;
}
static void list34(Studio34 *s){
 if(s->list.paths)UnloadDirectoryFiles(s->list);
 s->list=LoadDirectoryFilesEx(".",".rbt",false);s->fileIdx=-1;
}
#include "styles36.h"
#include "partsUI37.h"
static int editor34(Studio34 *s,int w,int h,int left){
 const char *labels[]={"Govde parcasi","Genislik","Uzunluk","Yukseklik","Ana kutle","Bacak","Tek parca boyu","Motor / bacak","Kol","Kol parcasi","Kuyruk","Kuyruk parcasi","Motor / kuyruk","Uzuv yaricapi","Motor siniri","Eklem acisi","Ileri odulu","Denge odulu","Dusus cezasi","Yana kayma cezasi","","Ek bacak acikligi","Diz konumu","Taban uzunluk farki","Taban genislik farki","Kol acisi farki","Kuyruk acisi"};
 const char *units[]={""," cm"," cm"," cm"," kg",""," cm","",""," cm",""," cm",""," cm"," Nm"," derece","","","","",""," cm"," cm","%","%"," derece"," derece"};
 const int tabs[5][6]={{BLOCKS,WIDTHCM,LENGTHCM,HEIGHTCM,KG,RADIUS},{LEGS,LEGSEG,LEGAXES,ARMS,ARMSEG,-1},{TAILS,TAILSEG,TAILAXES,POWER,SPAN,-1},{SPLAY36,KNEE36,SOLE36,FOOT36,ARM36,TAIL36},{FORWARD34,BALANCE34,FALL34,DRIFT34,-1,-1}};
 const char *tabNames[]={"Govde","Uzuvlar","Eklem","Durus","Odul","Estetik"};
 Vector2 m=GetMousePosition();int click=IsMouseButtonPressed(0);
 int x=left+20,b=w-left-40;
 Color color=paint34[s->d.p[TINT34]];
 int count=motors34(&s->d);
 DrawRectangle(left,0,w-left,h,DARK);
 DrawLine(left,0,left,h,LINE);
 DrawText("ROBOT ATOLYESI",24,20,16,MINT);
 if(click)s->edit=hitBox(m,21,44,204,36);
 tile(21,44,204,36,s->edit?LINE:PANEL);
 DrawText(TextFormat("%s%s",s->d.name,s->edit?"_":""),32,50,22,WHITE);
 DrawText("Ad",188,55,14,MUTED);
 if(button30(left-117,20,96,"Kapat",0))return 1;
 if(s->edit){
  int n=strlen(s->d.name);
  if(IsKeyPressed(KEY_BACKSPACE)&&n)s->d.name[--n]=0;
  int c;
  while((c=GetCharPressed())>0)if(n<11&&((c>='0'&&c<='9')||(c>='a'&&c<='z')||(c>='A'&&c<='Z')||c=='_'||c=='-')){
   s->d.name[n++]=c;s->d.name[n]=0;
  }
  if(IsKeyPressed(KEY_ENTER))s->edit=0;
 }
 if(s->ok)DrawText(TextFormat("%d girdi   /   %d motor   /   %.2f kg   /   %s",24+2*count+s->d.p[LEGS],count,s->m->body_subtreemass[1],ARCH),24,91,15,MUTED);
 else DrawText("Onizleme son gecerli tasarimi gosteriyor.",24,91,15,PEACH);
 DrawText("SABLON",248,24,13,MUTED);
 if(button30(246,45,32,"<",0)){s->preset=s->preset<0?7:(s->preset+7)%8;s->d=preset36(s->preset);refresh34(s);}
 if(button30(387,45,32,">",0)){s->preset=(s->preset+1)%8;s->d=preset36(s->preset);refresh34(s);}
 center31(s->preset<0?"Ozel":presets36[s->preset],333,55,15,WHITE);
 int step=(left-40)/5;
 DrawText(TextFormat("PIST     %d / 4 ozel robot",roster-TOTAL),23,h-151,14,MINT);
 DrawText("Surukle ve dondur",left-166,h-151,13,MUTED);
 for(int k=TOTAL;k<roster;k++){
  if(button30(20+(k-TOTAL)*step,h-127,step-4,names[k],s->slot==k))choose36(s,k);
 }
 if(roster<CAP&&button30(20+(roster-TOTAL)*step,h-127,step-4,"+ Yeni",s->slot==roster))choose36(s,roster);
 if(button30(20,h-76,86,"Sifirla",0))choose36(s,s->slot);
 if(button30(112,h-76,116,"Kaydet",0)){
  if(s->ok&&export34(&s->d)){list34(s);note34(s,".rbt dosyasi kaydedildi");}
  else note34(s,"Tasarim kaydedilemedi");
 }
 if(button30(234,h-76,118,TextFormat("Ac  (%d)  >",s->list.count),0)){
  if(s->list.count){s->fileIdx=(s->fileIdx+1)%s->list.count;loadDesign34(s,s->list.paths[s->fileIdx]);}
  else note34(s,"Kayit yok. Bir .rbt dosyasi birakabilirsin.");
 }
 if(s->slot<roster&&button30(358,h-76,left-378,"Pistten al",0))return 3;
 const char *hint=s->tab==5?"Estetik secimleri fizigi ve egitimi etkilemez.":"Bir .rbt dosyasini bu pencereye birakabilirsin.";
 DrawText(GetTime()<s->until?s->note:hint,22,h-29,14,GetTime()<s->until?color:MUTED);
 if(button30(x,7,b-122,"Parca editoru",1))return 5;
 const char *meter=TextFormat("%d / 41 motor",count);
 DrawText(meter,x+b-MeasureText(meter,15),23,15,count>41?PEACH:MUTED);
 for(int i=0;i<6;i++)if(button30(x+i%3*(b+4)/3,46+i/3*38,(b+4)/3-4,tabNames[i],s->tab==i))s->tab=i;
 int row=(int)fmin(79,(h-222)/6),changed=0,top=133;
 Design previous=s->d;
 if(s->tab==5)style36(s,x,top,b,row);
 else for(int k=0;k<6;k++){
  int id=tabs[s->tab][k];if(id<0)break;
  changed|=field34(s,id,x,top+row*k,b,labels[id],units[id]);
 }
 if(changed){
  refresh34(s);
  if(!s->ok&&(s->d.kit.ns||s->d.kit.count)&&motors34(&s->d)>0&&motors34(&s->d)<=41){
   s->d=previous;refresh34(s);note34(s,"Once bagli ekleri kaldir ve uzuv boyutunu sifirla.");
  }
 }
 if(s->tab==1)DrawText("Her kol 3 motora sahip.",x,top+5*row,14,MUTED);
 if(s->tab==2)DrawText("Aci siniri iki yone de uygulanir.",x,top+5*row,14,MUTED);
 if(s->tab==4){
  DrawText("Bacaksiz govdede zemin temasi normal.",x,top+4*row,14,MUTED);
  DrawText("Odul degisirse yeni egitim baslar.",x,top+4*row+26,14,MUTED);
 }
 count=motors34(&s->d);
 int match=match36(&s->d),exists=match==s->slot,other=match>=0&&!exists;
 int parts=exists&&kitChanged37(&s->d.kit,&BODY36(s->slot).kit);
 int ready=s->ok&&valid34(&s->d)&&!other;
 char file[96];path34(file,&s->d);
 int prior=FileExists(file);
 const char *msg=!s->d.name[0]?"Robota bir ad ver":count>41?"41 motor sinirini astin":!count?"En az bir hareketli parca ekle":other?"Bu tasarim pistte. Farkli bir ad ver.":!ready?"Tasarimi kontrol et":parts?"Egitim korunur, tur yeniden baslar.":exists?"Gorunum degisir, egitim korunur.":prior?"Kayitli egitim devam edecek.":"Yeni tasarim sifirdan ogrenecek.";
 DrawText(msg,x,h-79,14,ready?MUTED:PEACH);
 const char *go=parts?"Parcalari uygula":exists?"Gorunumu uygula":s->slot<roster?"Secili robotu degistir":prior?"Piste ekle ve devam et":"Piste ekle ve egit";
 if(button30(x,h-55,b,go,ready)&&ready)return 2;
 return 0;
}
static int studio34(int selected){
 Studio34 data={0},*s=&data;
 choose36(s,selected>=TOTAL&&selected<roster?selected:roster>TOTAL?TOTAL:roster);s->yaw=2.45;s->pitch=.38;s->zoom=1;
 list34(s);
 RenderTexture2D rt={0};int result=0,defaultsChanged=0;
 while(!WindowShouldClose()){
  int w=GetScreenWidth(),h=GetScreenHeight(),left=w-(int)clamp(w*.35,356,464);
  if(IsKeyPressed(KEY_ESCAPE)){result=1;break;}
  if(IsFileDropped()){
   FilePathList files34=LoadDroppedFiles();
   if(files34.count)loadDesign34(s,files34.paths[0]);
   UnloadDroppedFiles(files34);
  }
  if(rt.texture.width!=left||rt.texture.height!=h){
   if(rt.id)UnloadRenderTexture(rt);
   rt=LoadRenderTexture(left,h);
  }
  Vector2 m=GetMousePosition(),delta=GetMouseDelta();
  if(!IsMouseButtonDown(0))s->drag=s->grab=0;
  if(IsMouseButtonPressed(0))s->drag=m.x<left&&m.y>108&&m.y<h-155;
  if(s->drag){s->yaw-=.008*delta.x;s->pitch=clamp(s->pitch+.006*delta.y,.08,1.4);}
  if(m.x<left)s->zoom=clamp(s->zoom*pow(.89,GetMouseWheelMove()),.52,2.4);
  float dist=s->zoom*fmax(3.0,3.4*h/left),a=s->yaw,p=s->pitch;
  float center=s->p?fmax(.18,s->p->qpos[2]*.61):.35;
  Camera3D cam={V(dist*sinf(a)*cosf(p),center+dist*sinf(p),dist*cosf(a)*cosf(p)),V(0,center,0),V(0,1,0),40,CAMERA_PERSPECTIVE};
  BeginTextureMode(rt);ClearBackground(COL(16,28,44));BeginMode3D(cam);stage34(s);EndMode3D();EndTextureMode();
  BeginDrawing();ClearBackground(DARK);
  DrawTextureRec(rt.texture,(Rectangle){0,0,left,-h},(Vector2){0},WHITE);
  int req=editor34(s,w,h,left);
  EndDrawing();
  if(req==1){result=1;break;}
  if(req==5){
   s->edit=s->drag=s->grab=0;
   int applied=partsMode37(&s->d);
   if(applied){
    refresh34(s);
    if(applied==2)defaultsChanged=1;
    note34(s,applied==2?"Hazir robot kaydedildi. Egitim korundu.":"Taslak guncellendi. Piste uygulamak icin onayla.");
   }
   continue;
  }
  if(req>=2){
   int visual=!defaultsChanged&&req==2&&match36(&s->d)==s->slot&&!kitChanged37(&s->d.kit,&BODY36(s->slot).kit);
   if(edit36(s->slot,req==2?&s->d:NULL,(unsigned)time(NULL),0)){edited36=s->slot;result=visual?4:req;break;}
   note34(s,"Eklenemedi. Tasarimi ve kayit dosyalarini kontrol et.");
  }
 }
 if(rt.id)UnloadRenderTexture(rt);
 if(s->list.paths)UnloadDirectoryFiles(s->list);
 discard34(s);return result==1&&defaultsChanged?2:result;
}
