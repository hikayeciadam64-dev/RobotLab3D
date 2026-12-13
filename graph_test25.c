#include "brain.h"
#include <assert.h>
typedef int Color;
typedef struct {float x,y;} Vector2;
typedef struct {float x,y,w,h;} Rectangle;
enum {INK,WHITE,SKYBLUE,LIGHTGRAY,GOLD};
#define Fade(a,b) 0
#define DrawRectangleRounded(...) ((void)0)
#define DrawRectangle(...) ((void)0)
#define DrawLine(...) ((void)0)
#define DrawText(...) ((void)0)
#define DrawCircleV(...) ((void)0)
static int lines;
static void DrawLineEx(Vector2 a,Vector2 b,float thick,Color c){assert(isfinite(a.y)&&isfinite(b.y));lines++;}
#include "graph.h"
int main(){
 Color c[4]={0};
 drawHistory(920,540,c,0);
 for(int i=0;i<4;i++){
 History *h=&model.history[i];
 for(int j=0;j<125;j++){
 h->log[h->count++%100]=(Report){.dist=j*.1,.record=j*.2,.elapsed=4};
 }
 assert(recent(i,0)->dist>12.3&&recent(i,99)->dist==2.5&&!recent(i,100));
 drawHistory(920,540,c,i+1);
 }
 assert(lines==4*2*99);puts("History data: empty and 125 samples, four robots, rolling 100, finite plot coordinates OK.");
}
