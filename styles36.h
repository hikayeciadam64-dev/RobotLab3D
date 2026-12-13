static int edited36;
static const char *presets36[]={"Nova","Octa","Lynx","Manta","Dune","Iris","Draco","Pico"};
static Design preset36(int n){
 Design d=sample34;strcpy(d.name,presets36[n]);int *p=d.p;
 switch(n){
 case 1:p[LEGS]=8;p[TAILS]=3;p[TAILAXES]=4;break;
 case 2:p[BLOCKS]=2;p[LEGAXES]=4;p[KG]=18;p[LEGSEG]=32;p[SPLAY36]=9;p[KNEE36]=13;
  p[TAIL36]=35;p[TINT34]=4;p[ACCENT36]=2;p[PATTERN36]=1;p[EYES36]=3;p[CROWN36]=2;p[TRIM36]=2;break;
 case 3:p[WIDTHCM]=60;p[LEGS]=6;p[ARMS]=4;p[TAILS]=2;p[SPLAY36]=27;p[LEGSEG]=14;p[ARMSEG]=29;
  p[ARM36]=-20;p[TINT34]=5;p[ACCENT36]=0;p[PATTERN36]=2;p[EYES36]=1;p[TRIM36]=1;break;
 case 4:p[BLOCKS]=4;p[LEGS]=0;p[HEIGHTCM]=14;p[WIDTHCM]=28;p[LENGTHCM]=134;p[TAILS]=3;
  p[TAILAXES]=4;p[TINT34]=3;p[ACCENT36]=11;p[PATTERN36]=3;p[EYES36]=4;p[TRIM36]=2;break;
 case 5:p[LEGS]=2;p[ARMS]=2;p[WIDTHCM]=50;p[LENGTHCM]=42;p[HEIGHTCM]=31;p[LEGSEG]=19;p[LEGAXES]=4;
  p[KNEE36]=-6;p[FOOT36]=85;p[SOLE36]=110;p[TAILS]=0;p[ARM36]=12;p[CROWN36]=1;p[EYES36]=2;
  p[TINT34]=2;p[ACCENT36]=6;p[PATTERN36]=4;p[TRIM36]=1;break;
 case 6:p[BLOCKS]=3;p[LEGS]=6;p[ARMS]=2;p[TAILS]=2;p[TAILAXES]=4;p[TAIL36]=43;p[TAILSEG]=34;
  p[SPLAY36]=12;p[LENGTHCM]=118;p[TINT34]=6;p[ACCENT36]=8;p[CROWN36]=3;p[EYES36]=3;p[PATTERN36]=2;break;
 case 7:p[KG]=5;p[WIDTHCM]=32;p[LENGTHCM]=40;p[HEIGHTCM]=20;p[LEGS]=3;p[LEGSEG]=14;p[TAILS]=0;
  p[SPLAY36]=14;p[FOOT36]=45;p[CROWN36]=4;p[EYES36]=4;p[TINT34]=1;p[ACCENT36]=2;p[TRIM36]=3;break;
 }
 return d;
}
static void style36(Studio34 *s,int x,int y,int w,int row){
 const char *labels[]={"Ana renk","Detay rengi","Desen","Gozler","Aksesuar","Uzuvlar"};
 const char *opts[4][5]={{"Izgara","Cift serit","Oklar","Dama","Arti"},{"Cift","Vizor","Mercek","Keskin","Piksel"},
 {"Yok","Antenler","Kulaklar","Spoyler","Kulaklik"},{"Klasik","Iki renk","Koyu","Tek renk"}};
 int keys[]={TINT34,ACCENT36,PATTERN36,EYES36,CROWN36,TRIM36};
 Vector2 m=GetMousePosition();
 for(int j=0;j<6;j++){
  int t=y+j*row,*v=&s->d.p[keys[j]];
  if(j<2){
   DrawText(labels[j],x,t,14,MUTED);
   for(int k=0;k<12;k++){
    int u=x+12+(w-24)*k/11,b=t+32;
    if(IsMouseButtonPressed(0)&&hitBox(m,u-12,b-13,24,26))*v=k;
    if(*v==k){DrawCircle(u,b,12,WHITE);DrawCircle(u,b,10,DARK);}
    DrawCircle(u,b,8,paint34[k]);
   }
  }else{
   int n=j==5?4:5;
   DrawText(labels[j],x,t+14,15,MUTED);
   int l=x+w-200;
   if(button30(l,t+5,34,"<",0))*v=(*v+n-1)%n;
   if(button30(x+w-34,t+5,34,">",0))*v=(*v+1)%n;
   center31(opts[j-2][*v],l+100,t+14,15,WHITE);
  }
 }
}
static void choose36(Studio34 *s,int slot){
 s->slot=slot;s->edit=s->grab=0;s->preset=0;
 if(slot<roster){
  s->d=BODY36(slot);s->preset=-1;
  for(int j=0;j<8;j++)if(!strcmp(s->d.name,presets36[j]))s->preset=j;
 }
 else{
  s->d=sample34;
  while(match36(&s->d)>=0&&s->preset<7)s->d=preset36(++s->preset);
 }
 refresh34(s);
}
