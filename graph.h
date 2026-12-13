static Report *recent(int i,unsigned back){
 History *h=model.history+i;
 return h->count>back&&back<HISTORY?h->log+(h->count-1-back)%HISTORY:NULL;
}
static void drawHistory(int w,int h,Color *colors,int focus){
 int x=w/2-414,y=h/2-237,id=focus?focus-1:0;
 DrawRectangleRounded((Rectangle){x,y,828,474},.055,8,Fade(INK,.985f));
 DrawText("PPO   /   Son 100 test",x+20,y+16,21,WHITE);
 const char *labels[]={"Robot","Ort. m","Maks. m","Ort. m/s","Dusus","Destek","Odul/sn","Gurultu","Adim/sn"};
 int cols[]={20,128,208,298,393,475,553,644,734};
 for(int j=0;j<9;j++)DrawText(labels[j],x+cols[j],y+55,14,LIGHTGRAY);
 for(int i=0;i<roster;i++){
  int row=y+72+(roster>7?15:20)*i;
  if(i==id)DrawRectangle(x+12,row-2,804,roster>7?15:20,Fade(colors[i],.16));
  DrawText(names[i],x+20,row,MeasureText(names[i],15)>100?12:15,colors[i]);
  Report *last=recent(i,0);
  if(!last){DrawText("Ilk test bekleniyor",x+128,row,14,LIGHTGRAY);continue;}
  double dist=0,peak=-1e9,sec=0,falls=0,up=0,reward=0;int n=0;
  for(Report *r=last;r;r=recent(i,++n)){
   dist+=r->dist;peak=fmax(peak,r->dist);sec+=r->elapsed;
   falls+=r->fell;up+=r->support;reward+=r->reward;
  }
  sec=fmax(.001,sec);
  double data[]={0,dist/n,peak,dist/sec,100*falls/n,100*up/n,reward/sec,last->noise,stepsPerSecond[i]};
  for(int j=1;j<9;j++){
   const char *fmt=j==4||j==5?"%.0f%%":j==7?"%.3f":j==8?"%.0f":"%.2f";
   DrawText(((i==SNAKE||i==ORB||(i>=CUSTOM&&!BODY36(i).p[LEGS]))&&j==4)||(j==8&&data[j]<=0)?"-":TextFormat(fmt,data[j]),x+cols[j],row,15,WHITE);
  }
 }
 y+=26;DrawLine(x+20,y+196,x+808,y+196,Fade(WHITE,.22));
 Report *last=recent(id,0);if(!last)return;
 int n=(int)fmin(HISTORY,model.history[id].count);
 DrawText(TextFormat("%s    /    %d test",names[id],n),x+20,y+210,17,WHITE);
 DrawText(TextFormat("Egitim   %.3f m",last->dist),x+271,y+210,16,colors[id]);
 DrawText(TextFormat("Rekor modeli   %.3f m",last->record),x+522,y+210,16,GOLD);
 double lo=0,hi=.01;
 for(int t=0;t<n;t++){
  Report *r=recent(id,t);lo=fmin(lo,fmin(r->dist,r->record));hi=fmax(hi,fmax(r->dist,r->record));
 }
 for(int j=0;j<=4;j++){
  int row=y+251+32*j;
  DrawLine(x+98,row,x+804,row,Fade(WHITE,.18));
  DrawText(TextFormat("%.3f",hi-(hi-lo)*j/4.),x+19,row-6,13,LIGHTGRAY);
 }
 for(int line=1;line>=0;line--){
  Vector2 prev={0};Color col=line?GOLD:colors[id];
  for(int t=0;t<n;t++){
   Report *r=recent(id,n-1-t);
   Vector2 pt={x+98+706.f*t/(n>1?n-1:1),y+251+128*(hi-(line?r->record:r->dist))/(hi-lo)};
   if(t)DrawLineEx(prev,pt,line?3:2,col);
   if(t==n-1)DrawCircleV(pt,3,col);prev=pt;
  }
 }
 Report *first=recent(id,n-1);
 DrawText(TextFormat("Degisim   %+.3f m      |      Test suresi   %d -> %d sn      |      PPO   %u",last->dist-first->dist,first->span,last->span,model.c[id].round),x+20,y+406,15,SKYBLUE);
}
static void drawRaces(int w,int h,Color *colors){
 int x=w/2-363,y=h/2-145,n=model.races>50?50:model.races;
 DrawRectangleRounded((Rectangle){x,y,726,290},.12,8,Fade(INK,.98f));
 DrawText("100 m   /   Bitirme orani",x+20,y+17,21,WHITE);
 DrawText(TextFormat("Son %d yaris",n),x+382,y+21,15,SKYBLUE);
 for(int i=0;i<roster;i++){
 int top=y+54+(roster>7?20:27)*i,sum=0,count=0;
 DrawText(names[i],x+20,top,MeasureText(names[i],16)>100?12:16,colors[i]);
 for(int k=0;k<50;k++){
 int first=50-n,ok=k<first?2:model.results[(model.races-n+k-first)%50][i];
 if(ok!=2)count++;else {DrawRectangle(x+126+9*k,top,7,18,Fade(WHITE,.08f));continue;}
 sum+=ok;
 DrawRectangle(x+126+9*k,top,7,18,k<first?Fade(WHITE,.08f):ok?colors[i]:Fade(WHITE,.35f));}
 DrawText(count?TextFormat("%d/%d  %d%%",sum,count,(int)round(100.*sum/count)):"--",x+591,top,15,WHITE);
 }
 DrawText(n?"Eski > Yeni     Renkli = Bitirdi     Gri = Bitiremedi":"Yaris moduna gec. Tamamlanan turlar burada gorunecek.",x+20,y+258,15,LIGHTGRAY);
}
