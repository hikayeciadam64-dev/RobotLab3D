// These pointers only exist during synchronous model compilation on the UI thread.
static const Kit37 *buildKits37[CAP];
static void unset37(void){memset(buildKits37,0,sizeof buildKits37);}
static void orient37(double *q,const int *rot){
 double x=rot[0]*.00872664626,y=rot[1]*.00872664626,z=rot[2]*.00872664626;
 double a=cos(x),b=sin(x),c=cos(y),d=sin(y),e=cos(z),f=sin(z);
 q[0]=a*c*e+b*d*f;q[1]=b*c*e-a*d*f;q[2]=a*d*e+b*c*f;q[3]=a*c*f-b*d*e;
}
static int addPart37(mjSpec *spec,mjsBody *body,int id,int j,const Piece37 *u){
 mjsGeom *g=mjs_addGeom(body,NULL);if(!g)return 0;
 char name[64];snprintf(name,sizeof name,"%d_add%02d_%s",id,j,u->base);
 mjs_setName(g->element,name);g->group=4;
 for(int a=0;a<3;a++){g->pos[a]=u->mm[a]*.001;g->size[a]=u->whd[a]*.0005;}
 orient37(g->quat,u->rot);
 g->mass=u->grams*.001;g->contype=1<<(id+1);g->conaffinity=2047^g->contype;
 g->friction[0]=1.1;g->solref[0]=.012;g->solref[1]=1;
 if(u->type==0)g->type=mjGEOM_BOX;
 if(u->type==1)g->type=mjGEOM_ELLIPSOID;
 if(u->type==3){g->type=mjGEOM_CYLINDER;g->size[1]=g->size[2];}
 if(u->type==2){
  g->type=mjGEOM_MESH;
  mjsMesh *mesh=mjs_addMesh(spec,NULL);if(!mesh)return 0;
  mjs_setName(mesh->element,name);mjs_setString(g->meshname,name);
  float x=g->size[0],y=g->size[1],z=g->size[2];
  float v[]={-x,-y,-z,x,-y,-z,0,-y,z,-x,y,-z,x,y,-z,0,y,z};
  mjs_setFloat(mesh->uservert,v,18);
 }
 return 1;
}
static void scalePart37(mjsGeom *g,mjsBody *b,const char *tag,const Size37 *r,int i){
 double x=.01*r->scale[0],y=.01*r->scale[1],z=.01*r->scale[2];
 if(g->type==mjGEOM_BOX){g->size[0]*=x;g->size[1]*=y;g->size[2]*=z;}
 if(g->type==mjGEOM_SPHERE)g->size[0]*=i==ORB?fmax(.90,x):x;
 if(g->type!=mjGEOM_CAPSULE)return;
 g->size[0]*=x;
 if(i==SNAKE||!isfinite(g->fromto[0]))return;
 double delta[3];
 for(int a=0;a<3;a++){
  delta[a]=(z-1)*(g->fromto[a+3]-g->fromto[a]);
  g->fromto[a+3]+=delta[a];
 }
 // The end of the capsule is the anchor for its child joint.
 if(!strncmp(tag,"upper",5)||!strncmp(tag,"lower",5)||!strncmp(tag,"shin",4)||!strncmp(tag,"hock",4)||
    !strncmp(tag,"legA",4)||!strncmp(tag,"armA",4)||!strncmp(tag,"tailA",5)||!strcmp(tag,"neck")){
  for(mjsElement *e=mjs_firstChild(b,mjOBJ_BODY,0);e;e=mjs_nextChild(b,e,0)){
   mjsBody *child=mjs_asBody(e);for(int a=0;a<3;a++)child->pos[a]+=delta[a];
  }
 }
 if(!strncmp(tag,"legB",4)){
  for(mjsElement *e=mjs_firstChild(b,mjOBJ_GEOM,0);e;e=mjs_nextChild(b,e,0)){
   const char *n=mjs_getString(mjs_getName(e));if(n&&strlen(n)>4&&!strncmp(n+2,"pad",3))
    for(int a=0;a<3;a++)mjs_asGeom(e)->pos[a]+=delta[a];
  }
 }
}
static int forge37(mjSpec *spec,char *err){
 mjsGeom *orig[800];int ng=0;
 for(mjsElement *e=mjs_firstElement(spec,mjOBJ_GEOM);e;e=mjs_nextElement(spec,e)){
  if(ng==800)return 0;orig[ng++]=mjs_asGeom(e);
 }
 for(int i=0;i<CAP;i++){
  const Kit37 *k=buildKits37[i];if(!k||(!k->count&&!k->ns))continue;
  if(!validKit37(k))return 0;
  int seen=0,added=0,tuned=0;
  for(int n=0;n<ng;n++){
   mjsGeom *g=orig[n];const char *name=mjs_getString(mjs_getName(g->element));
   if(!name||name[0]!='0'+i||name[1]!='_')continue;
   seen=1;const char *tag=name+2;
   if(i==ORB&&strcmp(tag,"shell"))continue;
   mjsBody *b=mjs_getParent(g->element);if(!b)return 0;
   int t=tuned37(k,tag);
   if(t>=0){scalePart37(g,b,tag,k->sizes+t,i);tuned++;}
   if(i==ORB){
    // A modified shell retains its 2 kg baseline. Include extras in the inertia calculation.
    g->mass=b->mass;b->explicitinertial=0;b->ipos[0]=NAN;
   }
   for(int j=0;j<k->count;j++)if(!strcmp(k->part[j].base,tag)){
    if(!addPart37(spec,b,i,j,k->part+j))return 0;
    added++;
   }
  }
  if(seen&&(added!=k->count||tuned!=k->ns)){
   snprintf(err,1024,"Baglanti parcasi yok. Once ona bagli ekleri kaldir.");return 0;
  }
 }
 return 1;
}
static double floor37(const mjModel *m,const mjData *d,int j){
 const double *s=m->geom_size+3*j,*v=d->geom_xmat+9*j+6;
 double z=d->geom_xpos[3*j+2];
 switch(m->geom_type[j]){
 case mjGEOM_BOX:return z-fabs(s[0]*v[0])-fabs(s[1]*v[1])-fabs(s[2]*v[2]);
 case mjGEOM_CAPSULE:return z-s[0]-fabs(s[1]*v[2]);
 case mjGEOM_ELLIPSOID:return z-hypot(hypot(v[0]*s[0],v[1]*s[1]),v[2]*s[2]);
 case mjGEOM_CYLINDER:return z-s[0]*hypot(v[0],v[1])-s[1]*fabs(v[2]);
 case mjGEOM_MESH:{
  int id=m->geom_dataid[j];double low=1e6;
  for(int k=0;k<m->mesh_vertnum[id];k++){
   float *pt=m->mesh_vert+3*(m->mesh_vertadr[id]+k);
   low=fmin(low,z+pt[0]*v[0]+pt[1]*v[1]+pt[2]*v[2]);
  }
  return low;
 }
 default:return z-s[0];
 }
}
static void lift37(mjModel *m){
 int any=0;
 for(int i=0;i<CAP;i++)if(buildKits37[i]&&(buildKits37[i]->count||buildKits37[i]->ns))any=1;
 if(!any)return;
 mjData *d=mj_makeData(m);if(!d)return;
 mj_forward(m,d);
 for(int j=0;j<m->njnt;j++)if(m->jnt_type[j]==mjJNT_FREE){
  int root=m->jnt_bodyid[j],adr=m->jnt_qposadr[j];
  const char *name=mj_id2name(m,mjOBJ_GEOM,m->body_geomadr[root]);
  if(!name||name[0]<'0'||name[0]>'9')continue;
  const Kit37 *k=buildKits37[name[0]-'0'];if(!k||(!k->count&&!k->ns))continue;
  // The serpent's race coordinate is its centre of mass. An asymmetric load
  // must not confer any starting distance.
  if(name[0]-'0'==SNAKE&&k->count)m->qpos0[adr+1]-=d->subtree_com[3*root+1];
  double low=1e6;
  for(int g=1;g<m->ngeom;g++)if(m->body_rootid[m->geom_bodyid[g]]==root&&m->geom_contype[g])low=fmin(low,floor37(m,d,g));
  if(low<.002)m->qpos0[adr+2]+=.002-low;
 }
 mj_deleteData(d);
}
