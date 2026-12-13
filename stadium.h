// Decorative scenery only. No changes to the physics models or training RNG.
static unsigned mix17(unsigned v){
 v^=v>>16;v*=0x7feb352du;v^=v>>15;v*=0x846ca68bu;return v^(v>>16);}
static void block(float x,float h,float z,float w,float y,float d,Color c){
 DrawCube(V(x,h,z),w,y,d,c);}
static const Color kits[]={{255,195,70,255},{40,196,177,255},{250,93,78,255},{55,132,221,255},{254,246,218,255},{150,106,226,255}};
static void fan(int side,float x,float y,float z,unsigned id,double t,bool detail){
 const Color skin[]={{247,192,142,255},{183,112,76,255},{127,78,54,255},{255,215,176,255}};
 Color shirt=kits[(id>>8)%6],face=skin[id%4];
 float wave=sinf(t*4.4+id%53),h=y+.78f+(id%7)*.017f+.035f*wave;
 block(x,h-.28,z,.29,.46,.41,shirt);
 block(x,h+.08,z,.30,.30,.30,face);
 if(!detail){block(x,y+.17,z,.27,.35,.29,INK);return;}
 block(x,h+.23,z,.32,.10,.32,(id&8)?INK:COL(111,65,44));
 block(x-side*.08,y+.19,z,.32,.38,.32,INK);
 if(id%5==0)block(x-side*.06,h+.27,z,.43,.09,.34,shirt);
 for(int j=-1;j<=1;j+=2){
  int cheer=(id%3==0||j==(id&16?1:-1));
  float height=cheer?.34f+.1f*wave:.21f;
  float b=cheer?h-.1f:h-.1f-height;
  block(x-side*.06,b+height*.5,z+j*.26,.13,height,.12,shirt);
  block(x-side*.06,cheer?b+height:b,z+j*.26,.14,.14,.14,face);
  block(x-side*.155,h+.10,z+j*.07,.018,.044,.036,INK);
 }
}
static void flag17(int s,float x,float z,Color c,double t){
 block(x,1.65,z,.045,3.3,.045,INK);
 for(int j=0;j<6;j++){
 float dx=j*.16f;
 block(x+s*(dx+.08),3.02+.048*sinf(t*3-dx*6),z+.065*sinf(t*4+dx*4),.17,.52,.065,j==1?WHITE:c);
 }}
static void number17(int n,float x,float z,Color c){
 static const int masks[]={63,6,91,79,102,109,125,7,127,111};
 for(int k=0;k<2;k++){
 int mask=masks[k?n%10:n/10];float a=x+(k?.185:-.185);
 for(int j=0;j<7;j++)if(mask&(1<<j)){
 float u[]={0,.127,.127,0,-.127,-.127,0},v[]={-.26,-.13,.13,.26,.13,-.13,0};
 mark(a+u[j],z+v[j],u[j]?.048:.29,u[j]?.26:.048,c);
 }}}
#include "arena_art.h"
static void track(Camera3D cam,double t,bool experiments){
 float edge=experiments?5:half36(roster),mid=experiments?0:mid36(roster),ext=edge-5;
 rlPushMatrix();rlTranslatef(mid,0,0);cam.position.x-=mid;cam.target.x-=mid;
 const Color snow=COL(240,249,252),gold=COL(255,197,57),steel=COL(58,81,110);
 DrawPlane(V(0,-.025,-50),(Vector2){750,750},COL(98,175,121));
 for(int i=0;i<22;i++)DrawPlane(V(0,-.019,2.5-i*5),(Vector2){68,5},i%2?COL(107,189,126):COL(113,196,133));
 DrawPlane(V(0,-.01,-50),(Vector2){2*edge+2.6,110},COL(37,64,89));
 int lanes=experiments?4:roster;
 for(int i=0;i<lanes;i++){
  float left=line32(i,experiments),right=line32(i+1,experiments),x=(left+right)/2;
  DrawPlane(V(x,0,-50),(Vector2){right-left,110},i%2?COL(53,102,157):COL(60,112,168));
  mark(left,-50,i?.045:.10,110,snow);
  for(int j=10;j<100;j+=10)mark(x,-j,right-left-.15,.046,COL(143,199,225));
 }
 mark(edge,-50,.1,110,snow);
 for(int i=0;i<=100;i++){
 for(int s=-1;s<=1;s+=2){
 mark(s*(edge+.21),-i,i%5?.19:.34,i%5?.04:.09,i%5?snow:gold);
 if(i%10==0&&i<100)number17(i,s*(edge+.79),-i,snow);
 }}
 if(lanePaint)paint18(cam,experiments);
 perimeter18(cam,t,edge,lanes,experiments);
 mark(0,0,2*edge,.16,COL(74,247,203));
 for(int i=0;i<(int)(edge*4);i++)for(int j=0;j<2;j++)mark(-edge+.25+i*.5,-100.25-j*.5,.5,.5,(i+j)%2?WHITE:INK);
 for(int s=-1;s<=1;s+=2){
  for(int i=0;i<10;i++){
   float z=-5-i*10,x=s*(ext+9.6f);
   float r=hypotf(cam.position.x-x,cam.position.z-z);
   if(cam.position.x*s>ext+6.3&&cam.position.y<5&&fabsf(cam.position.z-z)<9)continue;
   Color club=kits[(i+(s>0?2:0))%6];
   for(int j=0;j<3;j++){
    float h=.44f+j*.53f;
    block(s*(ext+8.4+j*.94),h*.5,z,.96,h,8.8,steel);
    block(s*(ext+8.4+j*.94),h-.03,z,1,.07,8.84,snow);
    for(int k=0;k<11;k++){
     unsigned u=mix17(i*991+j*37+k+(s+1)*820);
     if(u%9==0)continue;
     fan(s,s*(ext+8.4+j*.94),h,z-4+k*.8,u,t,r<24);
    }
   }
   block(s*(ext+7.67),.38,z,.13,.76,8.95,INK);
   block(s*(ext+7.58),.73,z,.08,.07,8.95,club);
   for(int j=0;j<6;j++)block(s*(ext+7.59),.33,z-3.75+j*1.5,.06,.37,1.28,j%2?club:steel);
   flag17(s,s*(ext+9.55),z+4.54,club,t+i);
  }
  for(int i=0;i<26;i++){
   unsigned u=mix17(i+55*(s+1));float z=11-i*5,xx=s*(ext+15+u%9),h=3+.35*(u%8);
   if(cam.position.x*s>ext+11&&cam.position.y<8&&fabsf(cam.position.z-z)<10)continue;
   block(xx,h*.24,z,.41,h*.5,.41,COL(108,83,66));
   DrawCylinder(V(xx,h*.24,z),.15,h*.34,h*.84,7,COL(42,128,100));
   DrawCylinder(V(xx,h*.55,z),.02,h*.28,h*.72,7,COL(53,153,107));
  }
  for(int i=0;i<6;i++){
   float z=-20*i;
   if(s*cam.position.x>ext+8&&cam.position.y<11&&fabsf(cam.position.z-z)<8)continue;
   block(s*(ext+12),3.7,z,.16,7.4,.16,steel);
   block(s*(ext+12),7.6,z,.38,1,2.46,INK);
   for(int j=0;j<5;j++)for(int k=0;k<2;k++)block(s*(ext+11.79),7.4+.42*k,z-.94+.47*j,.08,.33,.36,COL(255,245,197));
  }
  for(int j=0;j<2;j++){
   float z=-j*100;
   block(s*(ext+6.54),1.7,z,.38,3.4,.48,INK);
   for(int k=0;k<7;k++)block(s*(ext+6.54),.33+k*.46,z,.41,.25,.50,j?(k%2?gold:WHITE):COL(74,247,203));
  }
 }
 // Behind the starting line. Hide the section between a low camera and its target.
 if(cam.position.z<6.6f||cam.position.y>13.f){
  rlPushMatrix();rlRotatef(-90,0,1,0);
  int sections=edge>12.5?2:1;
  for(int b=-sections;b<=sections;b++){
   float mid=b*8.35f;
   for(int j=0;j<4;j++){
    float h=.4f+j*.49f;
    block(9+j*.91,h*.5,mid,.93,h,8.14,steel);
    block(9+j*.91,h-.03,mid,.94,.07,8.14,snow);
    for(int k=0;k<10;k++){
     unsigned id=mix17(9031+b*313+j*17+k);
     if(id%15)fan(1,9+j*.91,h,mid-3.6+k*.8,id,t,cam.position.z>-16);
    }
   }
   block(8.23,.36,mid,.16,.72,8.18,INK);
   for(int j=0;j<6;j++)block(8.13,.37,mid-3.4+1.36*j,.06,.32,1.26,kits[(j+2*b+6)%6]);
   block(10.88,4.28,mid,4.65,.19,8.22,steel);
   block(8.51,4.27,mid,.15,.24,8.22,snow);
   block(8.42,4.15,mid,.08,.09,8.22,b?gold:COL(74,247,203));
   for(int j=-1;j<=1;j+=2){
    block(11.95,2.2,mid+j*3.97,.16,4.4,.16,INK);
    block(9.08,2.1,mid+j*3.97,.11,4.2,.12,steel);
    flag17(1,8.33,mid+j*3.5,kits[(b+2*j+6)%6],t);
   }
  }
  rlPopMatrix();
 }
 for(int i=0;i<40;i++){
  float a=i*PI/20,h=9+mix17(667+i)%15;
  DrawCylinder(V(116*cosf(a),-.1,-50+122*sinf(a)),.8,25,h,7,i%2?COL(120,168,173):COL(138,182,180));
 }
 rlPopMatrix();
}
