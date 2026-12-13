// Rigid attachments use a named body surface. Keys ignore slot numbers.
#define EXTRA37 24
#define TUNES37 48
typedef struct {
 char base[24];
 int type,mm[3],whd[3],rot[3],color,grams;
} Piece37;
typedef struct {char base[24];int scale[3];} Size37;
typedef struct {int count,ns,bodyColor;Piece37 part[EXTRA37];Size37 sizes[TUNES37];} Kit37;
static int tag37(const char *s){
 if(!s[0]||!memchr(s,0,24))return 0;
 for(;*s;s++)if(!strchr("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-",*s))return 0;
 return strncmp(s,"add",3)!=0;
}
static int validKit37(const Kit37 *k){
 if(k->bodyColor<0||k->bodyColor>12||k->count<0||k->count>EXTRA37||k->ns<0||k->ns>TUNES37)return 0;
 for(int j=0;j<k->count;j++){
  const Piece37 *p=k->part+j;
  if(!tag37(p->base)||p->type<0||p->type>3||p->color<0||p->color>11||p->grams<5||p->grams>3000)return 0;
  for(int a=0;a<3;a++)if(p->mm[a]<-1500||p->mm[a]>1500||p->whd[a]<10||p->whd[a]>1200||p->rot[a]<-180||p->rot[a]>180)return 0;
 }
 for(int j=0;j<k->ns;j++){
  const Size37 *r=k->sizes+j;if(!tag37(r->base))return 0;
  for(int a=0;a<3;a++)if(r->scale[a]<40||r->scale[a]>220)return 0;
  for(int i=0;i<j;i++)if(!strcmp(r->base,k->sizes[i].base))return 0;
 }
 return 1;
}
static int tuned37(const Kit37 *k,const char *tag){
 for(int j=0;j<k->ns;j++)if(!strcmp(k->sizes[j].base,tag))return j;
 return -1;
}
static int kitChanged37(const Kit37 *x,const Kit37 *y){
 return x->bodyColor!=y->bodyColor||x->count!=y->count||x->ns!=y->ns||memcmp(x->part,y->part,sizeof(Piece37)*x->count)||memcmp(x->sizes,y->sizes,sizeof(Size37)*x->ns);
}
static int integer37(char **v,int *n){
 char *end;long x=strtol(*v,&end,10);if(end==*v||x< -10000||x>10000)return 0;
 *n=(int)x;*v=end;return 1;
}
static int readKit37(char **v,Kit37 *k){
 if(!integer37(v,&k->count)||!integer37(v,&k->ns)||k->count<0||k->count>EXTRA37||k->ns<0||k->ns>TUNES37)return 0;
 for(int j=0;j<k->count+k->ns;j++){
  int b=0;char tag[24]={0};if(sscanf(*v," %23s%n",tag,&b)!=1)return 0;*v+=b;
  if(j<k->count){
   Piece37 *p=k->part+j;strcpy(p->base,tag);
   if(!integer37(v,&p->type)||!integer37(v,&p->color)||!integer37(v,&p->grams))return 0;
   for(int a=0;a<3;a++)if(!integer37(v,p->mm+a)||!integer37(v,p->whd+a)||!integer37(v,p->rot+a))return 0;
  }else{
   Size37 *r=k->sizes+j-k->count;strcpy(r->base,tag);
   for(int a=0;a<3;a++)if(!integer37(v,r->scale+a))return 0;
  }
 }
 return validKit37(k);
}
static void writeKit37(FILE *f,const Kit37 *k){
 fprintf(f,"%d %d\n",k->count,k->ns);
 for(int j=0;j<k->count;j++){
  const Piece37 *p=k->part+j;fprintf(f,"%s %d %d %d",p->base,p->type,p->color,p->grams);
  for(int a=0;a<3;a++)fprintf(f," %d %d %d",p->mm[a],p->whd[a],p->rot[a]);
  fputc('\n',f);
 }
 for(int j=0;j<k->ns;j++){
  const Size37 *r=k->sizes+j;fprintf(f,"%s %d %d %d\n",r->base,r->scale[0],r->scale[1],r->scale[2]);
 }
}
