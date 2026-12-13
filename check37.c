#include <assert.h>
#include <time.h>
#include "brain.h"
#include "storage.h"
#include "field.h"
#include "profiles34.h"
static void attach37(Kit37 *k,int type,const char *name){
 Piece37 p={{0},type,{0,0,405},{110,93,110},{0,0,0},2,100};strcpy(p.base,name);k->part[k->count++]=p;
}
int main(){
 setbuf(stdout,NULL);assert(loadAll(817)&&allocation());initialize(817);
 for(int i=0;i<6;i++){
  Kit37 k={0};const char *name=i==ORB?"shell":i==SNAKE?"seg0":"torso0";
  for(int j=0;j<4;j++){attach37(&k,j,name);k.part[j].mm[0]=(j-2)*135;}
  double base=schools[i].m->body_subtreemass[1];
  if(!applyKit37(i,&k,100)){printf("Error %s\n",errorMsg);return 2;}
  double mass=schools[i].m->body_subtreemass[1];
  printf("%d %.5f -> %.5f kg, %d mesh\n",i,base,mass,schools[i].m->nmesh);
  assert(fabs(mass-base-.4)<1e-5);
  assert(fabs(distanceNow(i))<.00001);
  mjModel *field=terrainModel(i,natural);assert(field&&field->nmesh==1);mj_deleteModel(field);
 }
 Design d=sample34;attach37(&d.kit,2,"core0");
 if(!edit36(6,&d,412,0)){puts(errorMsg);return 3;}
 assert(world->nmesh==7&&schools[6].m->nmesh==1);
 printf("Arena + 7 schools OK\n");
 releaseWorkers();mj_deleteData(state);mj_deleteModel(world);
}
