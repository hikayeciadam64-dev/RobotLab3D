// Draw the compiled geometry, including MuJoCo's mesh orientation.
static int focusGeom37=-1;
static const Kit37 *visualKit37;
static const Color factory37[]={{11,167,229,255},{255,111,50,255},{36,195,122,255},{185,137,255,255},{255,61,82,255},{255,201,46,255}};
static Color racer37(int id){
 if(id>=TOTAL)return paint34[BODY36(id).p[TINT34]];
 int k=model.original[id].bodyColor;return k?paint34[k-1]:factory37[id];
}
static int index37(const mjModel *m,int g){
 if(m->geom_group[g]!=4)return -1;
 const char *s=mj_id2name(m,mjOBJ_GEOM,g);
 return s&&strlen(s)>8&&!strncmp(s+2,"add",3)?atoi(s+5):-1;
}
static void geometry37(mjModel *m,int g,Color c,int selected){
 double *s=m->geom_size+3*g;Color edge=selected?GOLD:ColorBrightness(c,-.29);
 Vector3 o=V(0,0,0);
 switch(m->geom_type[g]){
 case mjGEOM_BOX:
  DrawCube(o,2*s[0],2*s[1],2*s[2],c);DrawCubeWires(o,2*s[0]+.001,2*s[1]+.001,2*s[2]+.001,edge);break;
 case mjGEOM_CYLINDER:{
  Vector3 a=V(0,0,-s[1]),b=V(0,0,s[1]);
  DrawCylinderEx(a,b,s[0],s[0],28,c);
  DrawCircle3D(a,s[0]+.001,V(0,0,1),0,edge);DrawCircle3D(b,s[0]+.001,V(0,0,1),0,edge);
  if(selected)DrawCylinderWiresEx(a,b,s[0]+.001,s[0]+.001,12,GOLD);
  break;}
 case mjGEOM_ELLIPSOID:
  rlPushMatrix();rlScalef(s[0],s[1],s[2]);DrawSphereEx(o,1,16,22,c);
  if(selected)DrawSphereWires(o,1.012,6,10,GOLD);rlPopMatrix();break;
 case mjGEOM_MESH:{
  int id=m->geom_dataid[g];
  for(int k=0;k<m->mesh_facenum[id];k++){
   Vector3 face[3];
   for(int j=0;j<3;j++){
    int f=m->mesh_face[3*(m->mesh_faceadr[id]+k)+j];float *q=m->mesh_vert+3*(m->mesh_vertadr[id]+f);
    face[j]=V(q[0],q[1],q[2]);
   }
   DrawTriangle3D(face[0],face[1],face[2],c);
   for(int j=0;j<3;j++)DrawLine3D(face[j],face[(j+1)%3],edge);
  }break;}
 }
}
static void highlight37(const mjModel *m,int g){
 double *s=m->geom_size+3*g;int type=m->geom_type[g];
 if(type==mjGEOM_BOX)DrawCubeWires(V(0,0,0),2*s[0]+.009,2*s[1]+.009,2*s[2]+.009,GOLD);
 else if(type==mjGEOM_SPHERE)DrawSphereWires(V(0,0,0),s[0]+.013,8,14,GOLD);
 else if(type==mjGEOM_CAPSULE)DrawCapsuleWires(V(0,0,-s[1]),V(0,0,s[1]),s[0]+.008,10,3,GOLD);
}
