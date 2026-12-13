// Native piece editor. All slots are drafts until the single Apply action.
#define DRAFT37 TOTAL
typedef struct {
 Kit37 work[TOTAL+1],undo[16];
 Design design;
 int id,selected,page,grab,tool,orbit,moving,depth,error;
 float yaw,pitch,zoom,center,dist;
 mjModel *m;mjData *data;
} Bench37;
static const char *shapes37[]={"Kutu","Yuvarlak","Ucgen","Silindir"};
static void free37(Bench37 *b){
 if(b->data)mj_deleteData(b->data);if(b->m)mj_deleteModel(b->m);
 b->m=NULL;b->data=NULL;
}
static int usable37(Bench37 *b,int g){
 if(g<1||g>=b->m->ngeom||b->m->geom_bodyid[g]==0)return 0;
 const char *tag=mj_id2name(b->m,mjOBJ_GEOM,g);
 return tag&&tag[0]-'0'==b->id&&(b->id!=ORB||strncmp(tag+2,"mass",4));
}
static int find37(Bench37 *b,int index,const char *suffix){
 for(int i=1;i<b->m->ngeom;i++)if(usable37(b,i)){
  if(index>=0&&index37(b->m,i)==index)return i;
  if(index<0&&(!suffix||!strcmp(mj_id2name(b->m,mjOBJ_GEOM,i)+2,suffix)))return i;
 }
 return -1;
}
static int refresh37(Bench37 *b,int index,const char *suffix){
 char name[64]={0};if(suffix)snprintf(name,sizeof name,"%s",suffix);
 mjModel *m=NULL;const Kit37 *k=&b->work[b->id];
 if(b->id==DRAFT37){
  Design copy=b->design;copy.kit=*k;strcpy(copy.name,"Preview");m=compile34(&copy,0,errorMsg);
 }else{
  buildKits37[b->id]=k;m=loadWorld36(files[b->id],roster,errorMsg);unset37();
 }
 if(!m)return 0;
 mjData *p=mj_makeData(m);if(!p){mj_deleteModel(m);return 0;}
 p->qpos[0]=0;mj_forward(m,p);
 p->qpos[1]-=p->subtree_com[4];mj_forward(m,p);
 free37(b);b->m=m;b->data=p;
 b->selected=find37(b,index,name[0]?name:NULL);
 if(b->selected<0)b->selected=find37(b,-1,NULL);
 return b->selected>=0;
}
static int switch37(Bench37 *b,int id){
 int prev=b->id;b->id=id;
 if(!refresh37(b,-1,NULL)){b->id=prev;b->error=1;return 0;}
 b->depth=b->page=b->grab=b->moving=b->tool=b->error=0;
 double top=0;
 for(int g=1;g<b->m->ngeom;g++)if(usable37(b,g)){
  double height=2*b->data->geom_xpos[3*g+2]-floor37(b->m,b->data,g);
  top=fmax(top,height);
 }
 b->center=fmax(.18,.50*top+.016);
 if(id==SNAKE)b->center=.16;
 b->dist=fmax(2.50*(top+.13),id==SNAKE?4.0:id==ORB?2.56:id==0?4.36:id==3?2.7:3.48);
 b->zoom=1;b->pitch=.39;b->yaw=id==SNAKE?1.84:2.52;
 return 1;
}
static void remember37(Bench37 *b){
 if(b->depth==16){memmove(b->undo,b->undo+1,15*sizeof(Kit37));b->depth--;}
 b->undo[b->depth++]=b->work[b->id];b->error=0;
}
static void undo37(Bench37 *b){
 if(!b->depth)return;b->work[b->id]=b->undo[--b->depth];b->page=0;b->error=0;
 refresh37(b,-1,NULL);
}
static void update37(Bench37 *b,int index,const char *suffix){
 if(!refresh37(b,index,suffix)){undo37(b);b->moving=b->grab=0;b->error=1;}
}
static const char *label37(int id,const char *tag){
 if(!strncmp(tag,"upper",5)||!strncmp(tag,"lower",5)){
  int j=atoi(tag+5),arm=id==0&&j>=2;
  return TextFormat("%s %s %d",tag[0]=='u'?"Ust":"Alt",arm?"kol":"bacak",j-(arm?2:0)+1);
 }
 if(!strncmp(tag,"foot",4)&&strstr(tag,"claw"))return TextFormat("Pence %s",tag+4);
 if(!strcmp(tag,"torso_belly"))return "Karin";
 if(!strcmp(tag,"torso_back"))return "Sirt";
 const char *raw[]={"torso","core","upper","lower","legA","legB","pad","foot","hand","armA","armB","tailA","tailB","wing","tip","seg","shell","head","eye","ear","nose","shin","hock","tail","neck"};
 const char *tr[]={"Govde","Govde","Ust uzuv","Alt uzuv","Ust bacak","Alt bacak","Ayak","Ayak","El","Ust kol","Alt kol","Kuyruk A","Kuyruk B","Kanat","Kanat ucu","Halka","Kabuk","Bas","Goz","Kulak","Burun","Baldir","Bilek","Kuyruk","Boyun"};
 for(int i=0;i<25;i++)if(!strncmp(tag,raw[i],strlen(raw[i]))){
  const char *t=tag+strlen(raw[i]);
  if(*t>='0'&&*t<='9'&&!t[strspn(t,"0123456789")])
   return TextFormat("%s %d",tr[i],atoi(t)+1-(id==0&&i==8?2:0));
  return *t?TextFormat("%s %s",tr[i],t):tr[i];
 }
 return tag;
}
static Camera3D camera37(Bench37 *b,int w,int h){
 float d=b->dist*b->zoom*fmax(1.,.94*h/w),a=b->yaw,p=b->pitch;
 return (Camera3D){V(d*sinf(a)*cosf(p),b->center+d*sinf(p),d*cosf(a)*cosf(p)),V(0,b->center,0),V(0,1,0),40,CAMERA_PERSPECTIVE};
}
static void view37(Bench37 *b){
 for(int j=-18;j<=18;j++){
  Color color=j%4?COL(29,48,68):COL(43,69,89);
  DrawLine3D(V(j*.25,-.04,-4.5),V(j*.25,-.04,4.5),color);
  DrawLine3D(V(-4.5,-.04,j*.25),V(4.5,-.04,j*.25),color);
 }
 DrawCylinder(V(0,-.038,0),1.51,1.51,.018,80,COL(37,86,108));
 DrawCylinder(V(0,-.017,0),1.51,1.51,.025,80,COL(32,54,74));
 for(int i=0;i<48;i++){float a=i*.130899694f,r=i%4?1.37f:1.30f;
  DrawLine3D(V(r*cosf(a),0,r*sinf(a)),V(1.42*cosf(a),0,1.42*sinf(a)),i%4?LINE:MINT);}
 Agent temp={.m=b->m,.p=b->data,.dog=b->id,.root=1,.q=b->data->qpos};
 const Kit37 *k=b->work+b->id;
 Color c=b->id==DRAFT37?paint34[b->design.p[TINT34]]:k->bodyColor?paint34[k->bodyColor-1]:factory37[b->id];
 focusGeom37=b->selected;visualKit37=k;
 preview36=b->id==DRAFT37?&b->design:NULL;
 drawRobot(&temp,b->id,c,0,1);
 focusGeom37=-1;visualKit37=NULL;preview36=NULL;
}
static int pick37(Bench37 *b,Ray ray,int baseOnly,double *point){
 double start[]={ray.position.x,-ray.position.z,ray.position.y};
 double dir[]={ray.direction.x,-ray.direction.z,ray.direction.y};
 mjtByte mask[]={1,1,1,1,!baseOnly,1};int g=-1;
 double t=mj_ray(b->m,b->data,start,dir,mask,0,0,&g);
 if(t<0||!usable37(b,g))return -1;
 for(int a=0;a<3;a++)point[a]=start[a]+t*dir[a];return g;
}
static void onSurface37(Bench37 *b,Piece37 *p,int g,const double *hit){
 const mjModel *m=b->m;mjData *d=b->data;
 const double *center=d->geom_xpos+3*g,*rot=d->geom_xmat+9*g,*size=m->geom_size+3*g;
 int body=m->geom_bodyid[g];
 const double *bp=d->xpos+3*body,*br=d->xmat+9*body;
 double pos[3],norm[3]={0,0,1};
 for(int a=0;a<3;a++)pos[a]=hit?hit[a]:center[a];
 if(!hit)pos[2]+=center[2]-floor37(m,d,g);
 else{
  double local[3]={0},v[3]={0};
  for(int a=0;a<3;a++)for(int j=0;j<3;j++)local[a]+=rot[3*j+a]*(hit[j]-center[j]);
  if(m->geom_type[g]==mjGEOM_BOX){
   int side=0;for(int a=1;a<3;a++)if(fabs(local[a]/size[a])>fabs(local[side]/size[side]))side=a;
   v[side]=local[side]<0?-1:1;
  }else{
   if(m->geom_type[g]==mjGEOM_CAPSULE)local[2]-=clamp(local[2],-size[1],size[1]);
   double length=fmax(1e-9,hypot(local[2],hypot(local[0],local[1])));
   for(int a=0;a<3;a++)v[a]=local[a]/length;
  }
  for(int a=0;a<3;a++)norm[a]=rot[3*a]*v[0]+rot[3*a+1]*v[1]+rot[3*a+2]*v[2];
 }
 strcpy(p->base,mj_id2name(m,mjOBJ_GEOM,g)+2);
 double extent=0;
 // Project the rotated shape along the contact normal in the parent frame.
 double t[3]={0},q[4],n[3]={0};orient37(q,p->rot);
 for(int a=0;a<3;a++)for(int j=0;j<3;j++)t[a]+=br[3*j+a]*norm[j];
 double dot=t[0]*q[1]+t[1]*q[2]+t[2]*q[3];
 for(int a=0;a<3;a++){
  int l=(a+1)%3,r=(a+2)%3;
  n[a]=((2*q[0]*q[0]-1)*t[a]+2*dot*q[a+1]-2*q[0]*(q[l+1]*t[r]-q[r+1]*t[l]))*p->whd[a]*.0005;
 }
 if(p->type==0)extent=fabs(n[0])+fabs(n[1])+fabs(n[2]);
 if(p->type==1)extent=hypot(n[0],hypot(n[1],n[2]));
 if(p->type==2)extent=fabs(n[1])+fmax(fabs(n[0])+n[2],-n[2]);
 if(p->type==3)extent=hypot(n[0],n[1])+fabs(n[2]);
 for(int a=0;a<3;a++){
  double x=0;
  for(int j=0;j<3;j++)x+=br[3*j+a]*(pos[j]-bp[j]+norm[j]*extent*.92);
  p->mm[a]=(int)clamp(round(x*1000),-1500,1500);
 }
}
static void insert37(Bench37 *b,int shape,int g,const double *hit){
 Kit37 *k=b->work+b->id;
 if(k->count==EXTRA37){b->error=2;return;}
 int idx=index37(b->m,g);
 if(idx>=0)g=find37(b,-1,k->part[idx].base);
 if(!usable37(b,g))return;
 remember37(b);
 Piece37 p={{0},shape,{0,0,0},{220,150,110},{0,0,0},4,100};
 if(shape==1)p.whd[0]=p.whd[1]=p.whd[2]=160;
 if(shape==2)p.whd[2]=170;if(shape==3)p.whd[0]=p.whd[1]=130;
 onSurface37(b,&p,g,hit);
 k->part[k->count++]=p;b->page=0;update37(b,k->count-1,NULL);
}
static void mouse37(Bench37 *b,Camera3D cam,int left,int h){
 Vector2 m=GetMousePosition(),delta=GetMouseDelta();
 int on=m.x>=0&&m.x<left&&m.y>92&&m.y<h-102;
 if(!IsMouseButtonDown(0)){b->moving=b->grab=0;}
 if(!IsMouseButtonDown(0)&&!IsMouseButtonDown(1))b->orbit=0;
 if(on&&IsMouseButtonPressed(1))b->orbit=1;
 if(on&&IsMouseButtonPressed(0)){
  double hit[3];int g=pick37(b,GetScreenToWorldRayEx(m,cam,left,h),0,hit);
  if(g<0)b->orbit=1;
  else{b->selected=g;b->page=0;if(index37(b->m,g)>=0)b->moving=1;}
 }
 if(b->tool&&IsMouseButtonReleased(0)){
  if(on){
   double hit[3];int g=pick37(b,GetScreenToWorldRayEx(m,cam,left,h),1,hit);
   if(g>=0)insert37(b,b->tool-1,g,hit);else b->error=3;
  }else if(m.x>=left&&m.y<100)insert37(b,b->tool-1,b->selected,NULL);
  b->tool=0;
 }
 if(on&&b->moving&&(delta.x||delta.y)&&!IsMouseButtonPressed(0)){
  double hit[3];int g=pick37(b,GetScreenToWorldRayEx(m,cam,left,h),1,hit);
  int idx=index37(b->m,b->selected);
  if(g>=0&&idx>=0){
   if(b->moving==1){remember37(b);b->moving=2;}
   onSurface37(b,b->work[b->id].part+idx,g,hit);update37(b,idx,NULL);
  }
 }
 if(b->orbit){b->yaw-=.008*delta.x;b->pitch=clamp(b->pitch+.007*delta.y,-.26,1.46);}
 if(on)b->zoom=clamp(b->zoom*pow(.89,GetMouseWheelMove()),.37,2.65);
}
static int value37(Bench37 *b,int row,int x,int y,int width,const char *txt,int value,int min,int max,const char *unit){
 int right=x+width,lo=x+36,hi=right-36,bar=y+30;
 DrawText(txt,x,y,14,MUTED);
 const char *v=TextFormat("%d%s",value,unit);
 DrawText(v,right-MeasureText(v,15),y,15,WHITE);
 Vector2 mouse=GetMousePosition();
 int press=IsMouseButtonPressed(0);
 if(press&&hitBox(mouse,lo-6,bar-11,hi-lo+12,22)){remember37(b);b->grab=row+1;}
 for(int j=0;j<2;j++){
  int a=j?right-24:x;
  int hot=hitBox(mouse,a,bar-11,24,22);
  tile(a,bar-11,24,22,hot?LINE:PANEL);
  center31(j?"+":"-",a+12,bar-8,15,WHITE);
  if(press&&hot){remember37(b);value=clamp(value+(j?1:-1),min,max);}
 }
 if(b->grab==row+1)value=(int)round(clamp(min+(mouse.x-lo)*(max-min)/(hi-lo),min,max));
 int dot=lo+(int)((hi-lo)*(value-min)/(double)(max-min));
 DrawRectangle(lo,bar-2,hi-lo,4,LINE);DrawRectangle(lo,bar-2,dot-lo,4,MINT);
 DrawCircle(dot,bar,6,b->grab==row+1?WHITE:MINT);
 return value;
}
static void shapeIcon37(int j,int cx,int cy,Color c){
 if(j==0){DrawRectangle(cx-13,cy-7,26,15,c);DrawRectangle(cx-13,cy+5,26,3,ColorBrightness(c,-.24));}
 if(j==1){DrawCircle(cx,cy,10,c);DrawCircle(cx-3,cy-4,3,Fade(WHITE,.56));}
 if(j==2)DrawTriangle((Vector2){cx,cy-11},(Vector2){cx-12,cy+9},(Vector2){cx+12,cy+9},c);
 if(j==3){
  DrawEllipse(cx,cy+7,10,4,c);DrawRectangle(cx-10,cy-7,20,14,c);DrawEllipse(cx,cy-7,10,4,ColorBrightness(c,.4));
 }
}
static void cycle37(Bench37 *b,int step){
 int ng=b->m->ngeom;
 for(int j=1;j<=ng;j++){
  int g=(b->selected+j*step+ng)%ng;
  if(usable37(b,g)){b->selected=g;b->page=0;break;}
 }
}
static void adjust37(Bench37 *b,int x,int y,int w,int h){
 Kit37 *k=b->work+b->id;
 if(button30(x,y,36,"<",0))cycle37(b,-1);
 if(button30(x+w-36,y,36,">",0))cycle37(b,1);
 int g=b->selected,idx=index37(b->m,g),row=(int)fmin(68,(h-300)/4);
 int color=-1;
 if(idx>=0){
  Piece37 *p=k->part+idx;
  center31(TextFormat("%s  %02d",shapes37[p->type],idx+1),x+w/2,y+8,18,GOLD);
  const char *page[]={"Boyut","Konum","Donus"};
  const char *xyz[]={"X  /  En","Y  /  Derinlik","Z  /  Yukseklik","Kutle"};
  for(int j=0;j<3;j++)if(button30(x+j*(w+4)/3,147,(w+4)/3-4,page[j],j==b->page))b->page=j;
  int *a=b->page==0?p->whd:b->page==1?p->mm:p->rot;
  int changed=0,slot=0;
  for(int j=0;j<4;j++){
   if(j==1&&p->type==3&&!b->page)continue;
   int lo=j==3?5:b->page==0?10:b->page==1?-1500:-180;
   int hi=j==3?3000:b->page==0?1200:b->page==1?1500:180;
   const char *u=j==3?" g":b->page==2?" derece":" mm";
   const char *t=j==0&&p->type==3&&!b->page?"Cap":xyz[j];
   int *target=j==3?&p->grams:a+j;
   int v=value37(b,j,x,191+slot++*row,w,t,*target,lo,hi,u);
   if(v!=*target){*target=v;changed=1;}
  }
  if(p->type==3)p->whd[1]=p->whd[0];
  if(changed){update37(b,idx,NULL);if(b->error)return;}
  color=p->color;
 }else{
  char tag[24];snprintf(tag,sizeof tag,"%s",mj_id2name(b->m,mjOBJ_GEOM,g)+2);
  center31(label37(b->id,tag),x+w/2,y+8,18,GOLD);
  int type=b->m->geom_type[g],t=tuned37(k,tag);
  Size37 sc={{0},{100,100,100}};strcpy(sc.base,tag);if(t>=0)sc=k->sizes[t];
  DrawText("ORIJINAL BOYUTA GORE",x,154,14,MINT);
  int changed=0,slot=0;
  const char *axes37[]={"En","Derinlik","Yukseklik"};
  for(int j=0;j<3;j++){
   if(type!=mjGEOM_BOX&&j>0&&(type!=mjGEOM_CAPSULE||j==1||b->id==SNAKE))continue;
   const char *txt=type==mjGEOM_BOX?axes37[j]:j?"Uzunluk":"Cap";
   int v=value37(b,j,x,187+slot++*row,w,txt,sc.scale[j],b->id==ORB?90:40,220,"%");
   if(v!=sc.scale[j]){sc.scale[j]=v;changed=1;}
  }
  if(changed){
   if(t<0&&k->ns>=TUNES37){b->error=2;return;}
   if(t<0)t=k->ns++;
   k->sizes[t]=sc;update37(b,-1,tag);
   if(b->error)return;
  }
  if(t>=0&&button30(x,187+slot*row,w,"Secili boyutu sifirla",0)){
   remember37(b);memmove(k->sizes+t,k->sizes+t+1,(--k->ns-t)*sizeof(Size37));update37(b,-1,tag);
  }
  if(b->id==DRAFT37){DrawText("Govde rengi Estetik sekmesinde.",x,h-111,14,MUTED);return;}
  color=k->bodyColor-1;
 }
 DrawText(idx<0?"ROBOT RENGI":"PARCA RENGI",x,h-116,13,MUTED);
 for(int j=0;j<12;j++){
  int cx=x+w*(2*j+1)/24,cy=h-84;
  int hot=hitBox(GetMousePosition(),cx-12,cy-12,24,24);
  if(color==j||hot)DrawCircle(cx,cy,12,WHITE);
  DrawCircle(cx,cy,10,paint34[j]);
  if(hot&&IsMouseButtonPressed(0)&&color!=j){
   remember37(b);
   if(idx<0)k->bodyColor=j+1;else k->part[idx].color=j;
  }
 }
}
static int builtChanged37(Bench37 *b){
 for(int i=0;i<TOTAL;i++)if(kitChanged37(b->work+i,model.original+i))return 1;
 return 0;
}
static int panel37(Bench37 *b,int w,int h,int left){
 int x=left+18,width=w-left-36;
 Vector2 m=GetMousePosition();
 DrawRectangle(left,0,w-left,h,DARK);DrawLine(left,0,left,h,LINE);
 DrawText("PARCA EDITORU",18,17,19,MINT);
 DrawText("Surukle ve modelin ustune birak",197,21,14,MUTED);
 if(button30(left-108,8,90,"Vazgec",0))return 1;
 for(int j=0;j<=TOTAL;j++){
  int id=j?j-1:DRAFT37,bw=(left-28)/(TOTAL+1);
  const char *name=j?names[id]:"Taslagim";
  if(button30(16+j*bw,51,bw-4,name,b->id==id)&&b->id!=id)switch37(b,id);
 }
 Kit37 *k=b->work+b->id;
 DrawText("PARCA EKLE",x,14,16,MINT);
 const char *cnt=TextFormat("%d / %d",k->count,EXTRA37);
 DrawText(cnt,x+width-MeasureText(cnt,15),15,15,MUTED);
 for(int j=0;j<4;j++){
  int bw=(width+4)/4,start=x+j*bw,cx=start+(bw-4)/2;
  int hot=hitBox(m,start,39,bw-4,56);
  tile(start,39,bw-4,56,hot||b->tool==j+1?LINE:PANEL);
  shapeIcon37(j,cx,57,MINT);center31(shapes37[j],cx,74,14,WHITE);
  if(hot&&IsMouseButtonPressed(0))b->tool=j+1;
 }
 adjust37(b,x,105,width,h);
 int idx=index37(b->m,b->selected);
 DrawRectangle(0,h-100,left,100,Fade(DARK,.92));
 const char *anchor=label37(b->id,idx<0?mj_id2name(b->m,mjOBJ_GEOM,b->selected)+2:k->part[idx].base);
 DrawText(TextFormat("%s   /   %s    %.2f kg",b->id==TOTAL?b->design.name:names[b->id],anchor,b->m->body_subtreemass[1]),18,h-91,16,WHITE);
 if(button30(16,h-66,100,"Geri al",0))undo37(b);
 if(button30(122,h-66,139,"Ilk govdeye don",0)){
  remember37(b);*k=(Kit37){0};update37(b,-1,NULL);
 }
 if(idx>=0){
  if(button30(left-213,h-66,112,"Kopyala",0)){
   if(k->count==EXTRA37)b->error=2;
   else{
    remember37(b);Piece37 p=k->part[idx];p.mm[0]+=p.mm[0]>1450?-50:50;
    k->part[k->count++]=p;update37(b,k->count-1,NULL);
   }
  }
  if(button30(left-94,h-66,76,"Sil",0)){
   remember37(b);k->count--;memmove(k->part+idx,k->part+idx+1,(k->count-idx)*sizeof(Piece37));update37(b,-1,NULL);
  }
 }
 const char *hint=b->error==1?"Degisiklik uygulanamadi. Govdeyi ve kayit klasorunu kontrol et.":
  b->error==2?"Parca sinirina ulastin.":b->error==3?"Bir govde veya uzuv ustune birak.":
  "Tikla ve sec    /    Sag tusla dondur    /    Tekerlekle yakinlas";
 DrawText(hint,18,h-23,14,b->error?PEACH:MUTED);
 int modified=builtChanged37(b);
 int draftEdit=kitChanged37(b->work+TOTAL,&b->design.kit);
 int apply=button30(x,h-53,width,modified?(draftEdit?"Robotlari kaydet ve taslaga aktar":"Hazir robotlari kaydet"):draftEdit?"Taslagima aktar":"Atolyeye don",1);
 if(b->tool){DrawCircle((int)m.x,(int)m.y,19,Fade(DARK,.9));shapeIcon37(b->tool-1,m.x,m.y,MINT);}
 return apply?2:0;
}
static int partsMode37(Design *draft){
 Bench37 data={0},*b=&data;
 b->design=*draft;memcpy(b->work,model.original,sizeof model.original);
 b->work[TOTAL]=draft->kit;
 if(!switch37(b,TOTAL)&&!switch37(b,0)){free37(b);return 0;}
 RenderTexture2D rt={0};int result=0;
 while(!WindowShouldClose()){
  if(IsKeyPressed(KEY_ESCAPE))break;
  int w=GetScreenWidth(),h=GetScreenHeight(),left=w-(int)clamp(w*.35,356,456);
  if(rt.texture.width!=left||rt.texture.height!=h){
   if(rt.id)UnloadRenderTexture(rt);rt=LoadRenderTexture(left,h);
  }
  mouse37(b,camera37(b,left,h),left,h);
  BeginTextureMode(rt);ClearBackground(COL(15,27,42));BeginMode3D(camera37(b,left,h));
  view37(b);EndMode3D();EndTextureMode();
  BeginDrawing();ClearBackground(DARK);
  DrawTextureRec(rt.texture,(Rectangle){0,0,left,-h},(Vector2){0},WHITE);
  int req=panel37(b,w,h,left);
  EndDrawing();
  if(req==1)break;
  if(req==2){
   int change=builtChanged37(b);
   if(change){
    int focus=0;for(int i=0;i<TOTAL;i++)if(kitChanged37(b->work+i,model.original+i))focus=i;
    if(!applySet37(b->work,(unsigned)time(NULL))){b->error=1;continue;}
    edited36=b->id<TOTAL?b->id:focus;
   }
   result=change?2:kitChanged37(b->work+TOTAL,&draft->kit);draft->kit=b->work[TOTAL];break;
  }
 }
 if(rt.id)UnloadRenderTexture(rt);free37(b);return result;
}
