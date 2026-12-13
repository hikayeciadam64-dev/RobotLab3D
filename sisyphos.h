// Body-space cage and the three measured carriage positions.
// The rendered cutaway does not affect the closed collision surface.
static int inspect33;
static const Color ballast33[]={{255,99,77,255},{83,233,255,255},{255,209,57,255}};
static void hoop33(float radius,float width,int steps,Color main,Color accent){
 for(int j=0;j<steps;j++){
  float a=2*PI*j/steps,b=2*PI*(j+1)/steps;
  Vector3 u=V(radius*cosf(a),radius*sinf(a),0),v=V(radius*cosf(b),radius*sinf(b),0);
  DrawCylinderEx(u,v,width,width,8,j%8==0?accent:main);
 }
}
static void orb33(Agent *a,Color gold,double shift,int cut){
 mjModel *m=a->m;mjData *p=a->p;
 int id=a->root;
 float radius=m->geom_size[3*m->body_geomadr[id]],scale=radius/.36;
 double *q=p->xpos+3*id,*r=p->xmat+9*id;
 float transform[]={r[0],r[3],r[6],0,r[1],r[4],r[7],0,r[2],r[5],r[8],0,q[0],q[1],q[2],1};
 Color steel=COL(25,33,50),silver=COL(180,201,222),ink=COL(9,16,26);
 DrawCylinder(V(q[0]+shift,.008,-q[1]),radius*.91,radius*.91,.001,32,Fade(BLACK,.26));
 rlPushMatrix();rlTranslatef(shift,0,0);rlRotatef(-90,1,0,0);rlMultMatrixf(transform);
 if(cut){
  for(int i=0;i<3;i++){
   double *v=m->body_pos+3*(id+i+1);
   float rail[3]={v[0],v[1],v[2]},span=.269*scale;
   rail[i]=-span;Vector3 u=V(rail[0],rail[1],rail[2]);
   rail[i]=span;Vector3 w=V(rail[0],rail[1],rail[2]);
   DrawCylinderEx(u,w,.011*scale,.011*scale,10,ink);
   DrawSphereEx(u,.021*scale,6,10,silver);
   DrawSphereEx(w,.021*scale,6,10,silver);
   rail[i]=a->q[7+i];
   Vector3 ball=V(rail[0],rail[1],rail[2]);
   DrawSphereEx(ball,.055*scale,12,16,ballast33[i]);
   DrawSphereEx(V(ball.x-.018*scale,ball.y+.03*scale,ball.z+.036*scale),.01*scale,5,8,WHITE);
  }
 }else{
  DrawSphereEx(V(0,0,0),radius*.965,18,28,steel);
 }
 rlScalef(scale,scale,scale);
 for(int i=0;i<3;i++){
  rlPushMatrix();
  if(i==1)rlRotatef(90,1,0,0);
  if(i==2)rlRotatef(90,0,1,0);
  if(!cut)hoop33(.333,.029,32,ink,silver);
  hoop33(cut?.351:.355,cut?.009:.014,32,gold,WHITE);
  for(int sign=-1;sign<=1;sign+=2){
   float z=sign*.34;
   DrawCylinderEx(V(0,0,z),V(0,0,z*1.066),cut?.038:.092,cut?.034:.079,16,ink);
   DrawCylinderEx(V(0,0,z*1.066),V(0,0,z*1.078),cut?.023:.057,cut?.023:.055,16,cut?ballast33[i]:gold);
   if(!cut)DrawCylinderEx(V(0,0,z*1.078),V(0,0,z*1.09),.033,.033,12,steel);
  }
  rlPopMatrix();
 }
 if(cut)DrawSphereEx(V(0,0,0),.356,20,28,Fade(COL(98,174,213),.14));
 rlPopMatrix();
}
