// A reusable, bounded morphology description. No raw XML and no scripts in .rbt files.
#include <stddef.h>
#include <stdarg.h>
#include <stdint.h>
#define CUSTOM 6
#define CAP 10
#define SLOTS36 (CAP-TOTAL)
#define ACTION_LIMIT 41
enum Param34 {BLOCKS,WIDTHCM,LENGTHCM,HEIGHTCM,KG,LEGS,LEGSEG,LEGAXES,ARMS,ARMSEG,TAILS,TAILSEG,TAILAXES,RADIUS,POWER,SPAN,FORWARD34,BALANCE34,FALL34,DRIFT34,TINT34,SPLAY36,KNEE36,SOLE36,FOOT36,ARM36,TAIL36,ACCENT36,PATTERN36,EYES36,CROWN36,TRIM36,NUM34};
typedef struct {char name[12];int p[21];} LegacyDesign34;
#include "kit37.h"
typedef struct {char name[12];int p[NUM34];} Design36;
typedef struct {char name[12];int p[NUM34];Kit37 kit;} Design;
static const int min34[]={1,24,38,10,2, 0,12,2, 0,10,0,10,2, 2,4,20,1,0,0,0,0, -5,-20,-50,-50,-30,0, 0,0,0,0,0};
static const int max34[]={4,64,140,40,50, 10,46,4, 6,32,4,38,4, 7,90,115,10,10,10,10,11, 34,20,140,140,50,65, 11,4,4,4,3};
static const Design sample34={"Nova",{1,42,74,18,12, 4,23,3, 0,17,1,21,2, 4,33,70,5,3,5,3,0}};
static int roster=TOTAL;
#include "layout36.h"
static int motors34(const Design *d){
 const int *p=d->p;
 return 2*(p[BLOCKS]-1)+p[LEGS]*p[LEGAXES]+p[ARMS]*3+p[TAILS]*p[TAILAXES];
}
static int valid34(const Design *d){
 int k=0;
 for(;k<11&&d->name[k];k++){
  char a=d->name[k];
  if(!(a>='a'&&a<='z')&&!(a>='A'&&a<='Z')&&!(a>='0'&&a<='9')&&a!='-'&&a!='_')return 0;
 }
 if(!k||d->name[k])return 0;
 for(int j=0;j<NUM34;j++)if(d->p[j]<min34[j]||d->p[j]>max34[j])return 0;
 return validKit37(&d->kit)&&motors34(d)>0&&motors34(d)<=ACTION_LIMIT;
}
static unsigned long long key34(const Design *d){
 unsigned long long h=14695981039346656037ULL;
 for(int j=0;j<11&&d->name[j];j++)h=(h^(unsigned char)d->name[j])*1099511628211ULL;
 for(int j=0;j<TINT34;j++)h=(h^d->p[j])*1099511628211ULL;
 // Preserve the V34 training key when optional mechanical parameters are neutral.
 for(int j=SPLAY36;j<=TAIL36;j++)if(d->p[j]){
  h=(h^(unsigned)(j*1024+d->p[j]))*1099511628211ULL;
 }
 return h;
}
static int parse34(const char *path,Design *dest){
 FILE *f=fopen(path,"rb");if(!f)return 0;
 char b[8192];size_t n=fread(b,1,sizeof b,f);fclose(f);
 if(n<8||n>=sizeof b||memchr(b,0,n))return 0;b[n]=0;
 Design a={0};int pos=0;
 int legacy=!strncmp(b,"RL34 ",5),parts=!strncmp(b,"RL37 ",5);
 if(sscanf(b,legacy?"RL34 %11s%n":parts?"RL37 %11s%n":"RL36 %11s%n",a.name,&pos)!=1)return 0;
 char *v=b+pos;
 for(int j=0;j<(legacy?21:NUM34);j++){
  char *e;long value=strtol(v,&e,10);if(v==e||value<min34[j]||value>max34[j])return 0;
  a.p[j]=(int)value;v=e;
 }
 if(parts&&!readKit37(&v,&a.kit))return 0;
 if(v[strspn(v," \n\r\t")]||!valid34(&a))return 0;
 *dest=a;return 1;
}
typedef struct {char text[110000];int used,err;} Builder34;
static Builder34 xml34,servo34;
static char base34[80000],solo34[SLOTS36][110000];
static int count34;
static void add34(Builder34 *b,const char *fmt,...){
 if(b->err)return;
 va_list ap;va_start(ap,fmt);
 int n=vsnprintf(b->text+b->used,sizeof b->text-b->used,fmt,ap);va_end(ap);
 if(n<0||n>=(int)sizeof b->text-b->used)b->err=1;else b->used+=n;
}
#define X34(...) add34(&xml34,__VA_ARGS__)
static void hinge34(int axis,double reach,const int *p,double x,double y,double z){
 const char *dir[]={"1 0 0","0 1 0","0 0 1"};
 double angle=p[SPAN]*.01745329252*reach;
 int k=count34++;
 X34("<joint name=\"drive%02d\" pos=\"%g %g %g\" axis=\"%s\" range=\"%g %g\" damping=\".85\" armature=\".014\"/>\n",k,x,y,z,dir[axis],-angle,angle);
 add34(&servo34,"<position joint=\"drive%02d\" kp=\"%.4f\" kv=\"%.4f\" forcerange=\"-%d %d\"/>\n",k,p[POWER]*2.7,sqrt(p[POWER])*.60,p[POWER],p[POWER]);
}
#define FILT34 " contype=\"128\" conaffinity=\"127\""
static void limb34(const int *p,int type,int j,double x,double y,double z,double dx,double dy,double dz,double radius,double unit){
 const char *label[]={"leg","arm","tail"};
 int n=type==0?p[LEGAXES]:type==1?3:p[TAILAXES];
 X34("<body pos=\"%g %g %g\">\n",x,y,z);
 hinge34(0,1,p,0,0,0);
 if(n>=3)hinge34(type==2?2:1,.8,p,0,0,0);
 X34("<geom name=\"6_%sA%d\" type=\"capsule\" fromto=\"0 0 0 %g %g %g\" size=\"%g\" mass=\"%.9g\"" FILT34 "/>\n",label[type],j,dx,dy,dz,radius,unit);
 X34("<body pos=\"%g %g %g\">\n",dx,dy,dz);
 hinge34(type==2&&n==3?2:0,1,p,0,0,0);
 if(n==4)hinge34(type==2?2:1,.8,p,0,0,0);
 double ex=type==1?dx:0,ey=type==0?-dy:dy,ez=dz;
 X34("<geom name=\"6_%sB%d\" type=\"capsule\" fromto=\"0 0 0 %g %g %g\" size=\"%g\" mass=\"%.9g\" group=\"2\"" FILT34 "/>\n",label[type],j,ex,ey,ez,radius*.84,type==0?unit*.7:unit);
 if(type==0)X34("<geom name=\"6_pad%d\" type=\"box\" pos=\"0 %g %g\" size=\"%g %g %g\" mass=\"%.9g\" group=\"1\"" FILT34 "/>\n",j,ey,ez-radius*.68,radius*1.27*(1+.01*p[FOOT36]),radius*1.5*(1+.01*p[SOLE36]),radius*.63,unit*.3);
 X34("</body>\n</body>\n");
}
// Sort appendages along the body. Each connection belongs to the nearest spine block.
static double station34(int j,int n){int rows=(n+1)/2;return ((j/2+.5)/rows-.5)*.94;}
static int build34(const Design *d,int combined){
 if(!valid34(d))return 0;
 const int *p=d->p;int blocks=p[BLOCKS],legs=p[LEGS],arms=p[ARMS],tails=p[TAILS];
 int parts=blocks+2*(legs+arms+tails);
 double unit=(double)p[KG]/(parts+blocks*3),W=p[WIDTHCM]*.01,L=p[LENGTHCM]*.01,D=p[HEIGHTCM]*.01;
 double part=L/blocks,leg=p[LEGSEG]*.01,arm=p[ARMSEG]*.01,tail=p[TAILSEG]*.01;
 double r=p[RADIUS]*.01;
 double tilt=p[ARM36]*.01745329252,tailTilt=p[TAIL36]*.01745329252;
 double ax=arm*(.72*cos(tilt)-.33*sin(tilt)),az=arm*(.72*sin(tilt)+.33*cos(tilt));
 double z=.005+fmax(D*.5,legs?2*leg+r*1.31+D*.26:fmax(r,.5*D));
 FILE *f=fopen("arena33.xml","rb");if(!f)return 0;
 size_t n=fread(base34,1,sizeof base34,f);fclose(f);if(n>=sizeof base34)return 0;base34[n]=0;
 char *start=strstr(base34,combined?"</worldbody>":"<body pos="),*motors=strstr(base34,"</actuator>");
 if(!start||!motors||start>=motors)return 0;
 xml34.err=servo34.err=xml34.used=servo34.used=count34=0;
 X34("%.*s",(int)(start-base34),base34);
 for(int b=0;b<blocks;b++){
  double center=((b+.5)/blocks-.5)*L;
  if(!b)X34("<body name=\"build0\" pos=\"2.5 %.9g %.9g\">\n<freejoint/>\n",center,z);
  else{
   X34("<body name=\"build%d\" pos=\"0 %g 0\">\n",b,part);
   hinge34(0,.60,p,0,-part/2,0);hinge34(2,.60,p,0,-part/2,0);
  }
  X34("<geom name=\"6_core%d\" type=\"box\" size=\"%g %g %g\" mass=\"%.9g\"" FILT34 "/>\n",b,W/2,part*.493,D/2,4*unit);
  for(int t=0;t<2;t++){
   int amount=t?arms:legs;
   for(int j=0;j<amount;j++){
    double sy=station34(j,amount);
    if((int)((sy+.5)*blocks)!=b)continue;
    int side=j%2?1:-1;
    if(j==amount-1&&amount%2)side=0;
    double x=side*(W*.48),y=sy*L-center;
    if(!t)limb34(p,0,j,x,y,-D*.26,side*(.054+p[SPLAY36]*.01),p[KNEE36]*.01,-leg,r,unit);
    else limb34(p,1,j,x,y,D*.44,side*ax,side?0:ax*.9027777778,az,r*.78,unit);
   }
  }
  if(b==0)for(int j=0;j<tails;j++){
   double side=(j+.5)/tails-.5;
   limb34(p,2,j,side*W,-part*.48,0,side*.17,-tail*cos(tailTilt),tail*sin(tailTilt),r*.8,unit);
  }
 }
 for(int b=0;b<blocks;b++)X34("</body>\n");
 if(combined)X34("%.*s%s%s",(int)(motors-start),start,servo34.text,motors);
 else X34("</worldbody>\n<actuator>\n%s</actuator>\n</mujoco>\n",servo34.text);
 return !xml34.err&&!servo34.err&&motors34(d)==count34;
}
static mjModel *compile34(const Design *d,int combined,char *err){
 if(!build34(d,combined))return NULL;
 buildKits37[CUSTOM]=&d->kit;
 mjModel *m=parseWorld36(xml34.text,roster,err);unset37();
 if(m&&(m->nu!=count34+(combined?177:0)||m->ngeom>256)){mj_deleteModel(m);return NULL;}
 return m;
}
#undef X34
#undef FILT34

// Each robot has a separate collision bit. Keep servo and geometry namespaces unique.
static int part36(Builder34 *dst,const char *a,const char *end,int id){
 while(a<end){
  if(!strncmp(a,"6_",2)&&a[-1]=='"'){add34(dst,"%d_",id);a+=2;}
  else if(!strncmp(a,"drive",5)||!strncmp(a,"build",5)){add34(dst,"r%d%.5s",id,a);a+=5;}
  else if(!strncmp(a,"contype=\"128\" conaffinity=\"127\"",strlen("contype=\"128\" conaffinity=\"127\""))){
   int bit=1<<(id+1);add34(dst,"contype=\"%d\" conaffinity=\"%d\"",bit,2047^bit);
   a+=strlen("contype=\"128\" conaffinity=\"127\"");
  }else{
   if(dst->used+1>=(int)sizeof dst->text)return 0;
   dst->text[dst->used++]=*a++;dst->text[dst->used]=0;
  }
 }
 return !dst->err;
}
static char pendingXML36[SLOTS36][110000];
static mjModel *assemble36(const Design *list,int n,char *err){
 if(n==TOTAL)return loadWorld36("arena33.xml",n,err);
 static Builder34 bodies,drives,solo;
 static char full[340000];
 bodies.used=bodies.err=drives.used=drives.err=0;bodies.text[0]=drives.text[0]=0;
 for(int j=0;j<n-TOTAL;j++){
  if(!build34(list+j,0))return NULL;
  solo.used=solo.err=0;solo.text[0]=0;
  if(!part36(&solo,xml34.text,xml34.text+xml34.used,TOTAL+j))return NULL;
  strcpy(pendingXML36[j],solo.text);
  const char *p=strstr(solo.text,"<body name="),*q=strstr(solo.text,"</worldbody>"),*r=strstr(solo.text,"<actuator>"),*s=strstr(solo.text,"</actuator>");
  if(!p||!q||!r||!s||p>=q||r>=s)return NULL;
  add34(&bodies,"%.*s",(int)(q-p),p);
  add34(&drives,"%.*s",(int)(s-r-10),r+10);
 }
 const char *q=strstr(base34,"</worldbody>"),*r=strstr(base34,"</actuator>");
 if(bodies.err||drives.err||!q||!r)return NULL;
 int z=snprintf(full,sizeof full,"%.*s%s%.*s%s%s",(int)(q-base34),base34,bodies.text,(int)(r-q),q,drives.text,r);
 if(z<=0||z>=(int)sizeof full)return NULL;
 return parseWorld36(full,n,err);
}
