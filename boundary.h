// Same world-space boundary in the renderer, both scoring modes and PPO.
#define EDGE (half36(roster))
static bool inside(int dog,double x){return fabs(offset(dog)+x-mid36(roster))<=EDGE;}
static void assessEdge(Agent *a,double before,double after){
 if(inside(a->dog,after))return;
 double cost=2*H;
 if(inside(a->dog,before))cost+=3;
 a->offCost+=cost;
 a->score-=cost;
}
