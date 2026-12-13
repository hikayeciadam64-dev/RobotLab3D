// All details in this file are drawn in the local frame of an existing rigid body.
static const Color paint34[]={
 {44,225,211,255},{255,124,180,255},{225,236,246,255},{194,239,83,255},
 {255,168,68,255},{129,149,255,255},{241,71,85,255},{72,160,255,255},
 {255,211,71,255},{186,120,255,255},{55,207,132,255},{91,106,131,255}};
static const Design *preview36;
static void skin36(const Design *d,Color c,const double *s,int front){
 const int *v=d->p;
 Color trim=paint34[v[ACCENT36]],shadow=ColorBrightness(c,-.32),lamp=v[EYES36]?trim:WHITE;
 float x=s[0],y=s[1],z=s[2];
 block(0,0,z+.003,1.6*x,1.61*y,.008,shadow);
 float top=z+.011;
 switch(v[PATTERN36]){
 case 0:
  for(int k=-1;k<=1;k++)block(k*x*.24,0,top,x*.096,y*.56,.008,INK);
  break;
 case 1:
  for(int k=-1;k<=1;k+=2)block(k*x*.36,0,top,x*.22,y*1.92,.009,trim);
  break;
 case 2:
  for(int j=-1;j<=1;j++)for(int k=-1;k<=1;k+=2){
   rlPushMatrix();rlTranslatef(k*.33*x,j*.49*y,top);rlRotatef(-k*21,0,0,1);block(0,0,0,x*.71,y*.16,.008,trim);rlPopMatrix();}
  break;
 case 3:
  for(int j=0;j<4;j++)for(int k=0;k<4;k++)block((k-1.5)*.36*x,(j-1.5)*.36*y,top,.35*x,.35*y,.009,(j+k)%2?trim:INK);
  break;
 case 4:
  block(0,0,top,x*.33,y*1.68,.009,trim);block(0,0,top+.001,x*1.56,y*.30,.009,trim);break;
 }
 for(int k=-1;k<=1;k+=2)block(k*(x+.003),0,-z*.08,.009,1.5*y,z*.23,trim);
 if(!front)return;
 block(0,y+.006,0,1.67*x,.014,z*1.17,INK);
 float f=y+.016;
 switch(v[EYES36]){
 case 0:for(int k=-1;k<=1;k+=2)block(k*x*.46,f,0,x*.33,.007,z*.36,lamp);break;
 case 1:block(0,f,0,x*1.37,.009,z*.26,lamp);break;
 case 2:DrawCylinderEx(V(0,f,0),V(0,f+.013,0),z*.43,z*.43,20,lamp);block(0,f+.015,0,z*.29,.012,z*.29,WHITE);break;
 case 3:
  for(int k=-1;k<=1;k+=2){rlPushMatrix();rlTranslatef(k*x*.43,f,0);rlRotatef(-k*18,0,1,0);block(0,0,0,.55*x,.008,.26*z,lamp);rlPopMatrix();}break;
 case 4:for(int j=-2;j<=2;j++)block(j*.28*x,f,0,x*.14,.008,z*(j%2?.37:.69),lamp);break;
 }
 float h=fmin(.23,x*.87);
 for(int k=-1;k<=1;k+=2){
  switch(v[CROWN36]){
   case 1:{
    Vector3 p=V(k*x*.71,y*.5,z+h);
    DrawCylinderEx(V(k*x*.52,y*.47,z),p,.015,.009,8,INK);DrawSphereEx(p,.031,8,10,trim);break;}
   case 2:DrawCylinderEx(V(k*x*.61,y*.52,z),V(k*x*.75,y*.5,z+h),x*.24,.004,4,trim);break;
   case 3:
    block(k*x*.87,-.38*y,z+h*.3,.027,y*.32,h*.6,INK);
    block(k*x*.87,-.38*y,z+h*.62,.026,y*.72,h*.26,trim);break;
   case 4:DrawCylinderEx(V(k*x*.91,0,0),V(k*(x+.037),0,0),z*.86,z*.86,16,INK);
    DrawCylinderEx(V(k*(x+.04),0,0),V(k*(x+.048),0,0),z*.56,z*.56,16,trim);break;
  }
 }
 if(v[CROWN36]==3)block(0,-.38*y,z+h*.67,1.91*x,.52*y,.025,trim);
}
