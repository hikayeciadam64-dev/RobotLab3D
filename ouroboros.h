// Draw from MuJoCo body frames. No procedural animation.
static void snakeSkin32(Agent *a,Color light,double shift){
 mjModel *m=a->m;mjData *p=a->p;
 Color shell=COL(15,19,31),plate=COL(45,54,70),edge=COL(85,97,116);
 for(int k=0;k<12;k++){
  int body=a->root+k,g=m->body_geomadr[body];
  double *q=p->xpos+body*3,*r=p->xmat+body*9;
  float s=m->geom_size[3*g]/.085;
  float len=k?fabs(m->body_pos[body*3+1]):fabs(m->body_pos[(body+1)*3+1]);
  float t[]={r[0],r[3],r[6],0,r[1],r[4],r[7],0,r[2],r[5],r[8],0,q[0],q[1],q[2],1};
  DrawCylinder(V(shift+q[0],.007,-q[1]),s*.092,s*.092,.002,10,Fade(BLACK,.22));
  rlPushMatrix();rlTranslatef(shift,0,0);rlRotatef(-90,1,0,0);rlMultMatrixf(t);
  if(k)DrawSphereEx(V(0,len*.5,0),s*.047,5,10,light);
  rlScalef(s,s,s);
  DrawCapsule(V(0,-.019,0),V(0,.019,0),.085,12,4,shell);
  DrawCylinderEx(V(0,-.045,0),V(0,-.025,0),.083,.087,14,light);
  DrawCylinderEx(V(0,-.025,0),V(0,.019,0),.087,.086,14,plate);
  if(k==0){
   DrawCube(V(0,.036,.038),.139,.081,.057,shell);
   for(int j=-1;j<=1;j+=2){
    rlPushMatrix();rlTranslatef(j*.041,.067,.045);rlRotatef(j*18,0,0,1);
    DrawCube(V(0,0,0),.056,.028,.029,light);
    DrawCube(V(0,.005,.015),.033,.008,.003,WHITE);rlPopMatrix();
   }
  }else{
   DrawCube(V(0,.004,.081),.064,.06,.009,edge);
   DrawCube(V(0,.004,.087),.026,.052,.005,light);
  }
  if(k==0||k==11)DrawSphereEx(V(0,k?-.094:.094,0),.019,6,10,p->eq_active[0]?GOLD:light);
  rlPopMatrix();
 }
}
