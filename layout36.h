// The six original lanes never move. New lanes alternate on the outside.
#define LANE36 3.0
#define MAX_GEOM36 768
#include "forge37.h"
static int laneIndex36(int i){
 static const int base[]={0,2,4,5,3,1};
 return i<CUSTOM?base[i]:(i-CUSTOM)%2?-1-(i-CUSTOM)/2:TOTAL+(i-CUSTOM)/2;
}
static double spawnX(int i,double unused){return (laneIndex36(i)-2.5)*LANE36;}
static double mid36(int n){return (n-TOTAL)%2?LANE36*.5:0;}
static double half36(int n){return .5*n*LANE36;}
static int order34(int lane){
 for(int i=0;i<roster;i++)if(laneIndex36(i)+(roster-TOTAL)/2==lane)return i;
 return 0;
}
// Keep the original policy's lateral reference at its previous start coordinate.
static double sensorX36(int i,double x){
 double ref=i<4?(i-1.5)*2.5:0;
 return x-spawnX(i,0)+ref;
}
// Resize the actual collision geometry before compilation, including MuJoCo BVHs.
static mjModel *parseWorld36(const char *xml,int n,char *err){
 static char out[390000];
 const char *a=strstr(xml,"<geom name=\"rail_end\""),*b=strstr(xml,"<geom name=\"rail_west\"");
 if(!a||!b||a>=b||!(b=strchr(b,'>')))return NULL;
 int off=snprintf(out,sizeof out,"%.*s",(int)(a-xml),xml);
 if(off<0||off>=(int)sizeof out)return NULL;
 for(int k=0;k<4;k++){
  double c=mid36(n),r=half36(n)+1.55;
  const char *id[]={"end","back","east","west"};
  int len=snprintf(out+off,sizeof out-off,
    "<geom name=\"rail_%s\" type=\"box\" pos=\"%.5f %.5f 1.5\" size=\"%.5f %.5f 1.6\" contype=\"1\" conaffinity=\"2046\" friction=\".55 .01 .001\" solref=\".009 1\"/>\n",
    id[k],k<2?c:c+(k==2?r:-r),k==0?108.55:k==1?-6.55:51.,k<2?r+.25:.25,k<2?.25:57.8);
  if(len<=0||len>=(int)sizeof out-off)return NULL;
  off+=len;
 }
 if(strlen(b+1)>=sizeof out-off)return NULL;
 strcpy(out+off,b+1);
 mjSpec *spec=mj_parseXMLString(out,NULL,err,1024);if(!spec)return NULL;
 if(!forge37(spec,err)){mj_deleteSpec(spec);return NULL;}
 mjModel *m=mj_compile(spec,NULL);
 if(!m)snprintf(err,1024,"%s",mjs_getError(spec));else lift37(m);
 mj_deleteSpec(spec);return m;
}
static mjModel *loadWorld36(const char *path,int n,char *err){
 static char xml[120000];FILE *f=fopen(path,"rb");if(!f)return NULL;
 size_t len=fread(xml,1,sizeof xml,f);fclose(f);if(len>=sizeof xml)return NULL;xml[len]=0;
 return parseWorld36(xml,n,err);
}
