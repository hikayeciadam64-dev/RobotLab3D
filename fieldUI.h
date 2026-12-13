static const char *modes30[]={"Arsiv yarisi","Bilimsel deney","Govde evrimi"};
static int button30(int x,int y,int w,const char *label,int on){
 int hot=hitBox(GetMousePosition(),x,y,w,34);
 tile(x,y,w,34,on?MINT:hot?LINE:PANEL);
 int fs=16;while(fs>10&&MeasureText(label,fs)>w-6)--fs;
 DrawText(label,x+(w-MeasureText(label,fs))/2,y+17-fs/2,fs,on?DARK:WHITE);
 return hot&&IsMouseButtonPressed(0);
}
static int spin30(int x,int y,int w,const char *title,const char *value){
 DrawText(title,x,y,14,MUTED);
 int a=button30(x,y+21,34,"-",0),b=button30(x+w-34,y+21,34,"+",0);
 DrawText(value,x+(w-MeasureText(value,16))/2,y+30,16,WHITE);
 return b-a;
}
static void picks30(void){
 int n=stored[plan.body];
 plan.pick[0]=0;plan.pick[1]=n>=3?n/2:n>=2?n-1:n;plan.pick[2]=n>=3?n-1:n;plan.pick[3]=n+1;
}
static int run30(int phase,int *loops,int *watch,int *rate,int *hold,Color *colors){
 int w=GetScreenWidth(),h=GetScreenHeight(),x=w/2-428,y=h-54,id=plan.body;
 double low=1e5,high=-1e5;
 for(int j=0;j<4;j++){
  Agent *a=racers[j].group+id;low=fmin(low,position32(a)[1]);high=fmax(high,position32(a)[1]);
 }
 double z=(*watch<0)?(low+high)*.5:position32(racers[*watch].group+id)[1];
 float l=*watch<0?0:laneCenter(*watch),distance=*watch<0?fmax(10,6+(high-low)*1.25):id==3?2.5:4.;
 Camera3D cam={V(l+distance*.48,.62+distance*.47,-z+distance*.83),V(l,.45,-z),V(0,1,0),48,CAMERA_PERSPECTIVE};
 BeginMode3D(cam);track(cam,GetTime(),true);
 mjModel *m=racers[0].m;
 if(plan.surface>0&&plan.surface<=3){
  Color colors30[]={WHITE,COL(166,220,241),COL(53,140,90),COL(193,148,91)};
  for(int j=0;j<4;j++)DrawPlane(V(laneCenter(j),.002,-50),(Vector2){2.43,110},colors30[plan.surface]);
 }
 for(int j=1;j<m->ngeom;j++){
  const char *name=mj_id2name(m,mjOBJ_GEOM,j);if(!name||strncmp(name,"field",5))continue;
  double *d=m->geom_size+3*j;
  DrawCube(V(0,0,-m->geom_pos[3*j+1]),10,2*d[2],2*d[1],plan.surface==6?MUTED:PEACH);
 }
 for(int j=0;j<4;j++)drawRobot(racers[j].group+id,id,colors[j],laneCenter(j)-spawnX(id,2.5),1);
 EndMode3D();
 tile(x,12,856,39,DARK);
 DrawText(TextFormat("%s  /  %s  /  %s",modes30[plan.kind],names[id],surfaces[plan.surface]),x+14,23,17,MINT);
 DrawText(TextFormat("%d / 3    %.2f / %d sn",heat30+1,tick30*H,plan.seconds),x+425,23,16,WHITE);
 DrawText("Kartla takip et",x+693,23,15,MUTED);
 for(int j=0;j<4;j++){
  int b=x+215*j;Entry *e=racers+j;Agent *a=e->group+id;
  tile(b,58,211,62,*watch==j?LINE:DARK); if(IsMouseButtonPressed(0)&&hitBox(GetMousePosition(),b,58,211,62))*watch=*watch==j?-1:j;
  DrawText(e->label,b+10,66,16,colors[j]);
  DrawText(TextFormat("%.3f m  /  %d dusus",a->finished?100.:position32(a)[1],a->falls),b+10,92,15,WHITE);
 }
 if(button30(x,y,143,"Ayarlara don",0))return 0;
 if(button30(x+150,y,112,*hold?"Devam":"Duraklat",*hold)||IsKeyPressed(KEY_SPACE))*hold=!*hold;
 if(button30(x+269,y,110,TextFormat("Hiz %dx",*rate),0))*rate=*rate==16?1:*rate*2;
 if(button30(x+386,y,166,"Tumunu izle",0))*watch=-1;
 if(plan.kind&&button30(x+559,y,157,*loops?"Oto acik":"Oto kapali",*loops))*loops=!*loops;
 if(button30(x+724,y,132,"Ana pist",0))return -1;
 return phase;
}
static int configure30(int x,int y,int *duration,int *loops,int *rate,int *steps){
 DrawText("DENEYLER",x,y,30,WHITE);DrawText(ARCH,x+227,y+7,18,MINT);
 if(button30(x+675,y,181,"Ana piste don",0))return -1;
 for(int j=0;j<3;j++)if(button30(x+j*288,y+52,280,modes30[j],plan.kind==j))plan.kind=j;
 for(int j=0;j<roster;j++)if(button30(x+(864/roster)*j,y+98,864/roster-8,names[j],plan.body==j)){plan.body=j;picks30();}
 int id=plan.body;
 plan.surface=(plan.surface+8+spin30(x,y+152,205,"ZEMIN",surfaces[plan.surface]))%8;
 plan.gravity=(plan.gravity+4+spin30(x+217,y+152,205,"YER CEKIMI",TextFormat("%.2f m/s2",gravity30[plan.gravity])))%4;
 plan.wind=(plan.wind+5+spin30(x+434,y+152,205,"YAN RUZGAR",TextFormat("%+.0f m/s",winds30[plan.wind])))%5;
 int sec[]={1,4,10,15,30,60,90,120,180,210,240};
 *duration=(*duration+11+spin30(x+651,y+152,205,"TEST SURESI",TextFormat("%d sn",sec[*duration])))%11;plan.seconds=sec[*duration];
 plan.seed=(int)clamp(plan.seed+spin30(x,y+224,205,"DENEY TOHUMU",TextFormat("%d",plan.seed)),1,99999);
 if(button30(x+217,y+245,205,TextFormat("Izleme hizi    %dx",*rate),0))*rate=*rate==16?1:*rate*2;
 if(plan.kind&&button30(x+434,y+245,205,*loops?"Otomatik devam":"Tek seri",*loops))*loops=!*loops;
 if(plan.kind==1&&button30(x+651,y+245,205,TextFormat("Seri basina %d PPO",*steps),0))*steps=*steps==1?5:*steps==5?10:1;
 tile(x,y+300,856,125,PANEL);
 if(!plan.kind){
  int count=stored[id];
  DrawText(TextFormat("%d kayit   /   Dort seritte ayni baslangic kosullari",count),x+15,y+314,16,MINT);
  for(int j=0;j<4;j++){
   int k=plan.pick[j];int delta=spin30(x+14+210*j,y+349,196,TextFormat("SERIT %d",j+1),k<count?TextFormat("PPO %u",library30[id][k].round):k==count?"Canli":"Rekor");
   plan.pick[j]=(k+delta+count+2)%(count+2);
  }
 }else{
  DrawText(plan.kind==1?"4 BAGIMSIZ AG   /   AYNI EGITIM BUTCESI":"1 EBEVEYN   /   3 MUTASYON   /   6 OZELLIK",x+18,y+316,17,MINT);
  DrawText(plan.kind==1?"Dort farkli tohumla sifirdan baslar. Sonraki seride egitim surer.":id>=CUSTOM?"Olcek, genislik, ayak, kutle, motor ve eklem araligi degisir.":id==ORB?"Cap, kabuk kutlesi, surtunme, ic agirlik, motor ve ray yolu degisir.":id==SNAKE?"Boy, kalinlik, surtunme, kutle, motor ve eklem araligi degisir.":"Bacak, govde, ayak, kutle, motor ve eklem araligi degisir.",x+18,y+350,17,WHITE);
  DrawText(plan.kind==1?"Ayarlara donunce deney biter. Sonuclar CSV dosyasinda kalir.":"Kazanan ayni robot ve tohumla devam eder. Yeni soy icin tohumu degistir.",x+18,y+384,16,MUTED);
 }
 DrawText("3 tekrar   /   Temassiz karsilastirma   /   RobotLab30.csv",x,y+457,15,MUTED);
 return button30(x+612,y+447,244,"Deneyi baslat   >",1)?1:0;
}
static int result30(int x,int y,Color *colors){
 DrawText(TextFormat("%s    /    %s",modes30[plan.kind],names[plan.body]),x,y,26,WHITE);
 DrawText(TextFormat("%s  /  %d sn  /  3 tekrar",surfaces[plan.surface],plan.seconds),x+552,y+6,17,MINT);
 DrawText("Aday",x+14,y+65,15,MUTED);
 const char *heads[]={"Ort. metre","Ort. m/s","Dusus","Bitis","Is (J)","Skor"};
 for(int k=0;k<6;k++)DrawText(heads[k],x+187+111*k,y+65,15,MUTED);
 for(int j=0;j<4;j++){
  Entry *e=racers+j;int row=y+92+j*54;
  tile(x,row,856,48,j==best30?LINE:PANEL);DrawText(e->label,x+14,row+15,17,colors[j]);
  double v[]={e->distance/3,e->distance/e->elapsed,e->falls,e->finishes,e->energy/3,e->fitness/3};
  for(int k=0;k<6;k++)DrawText(TextFormat(k==2||k==3?"%.0f":"%.3f",v[k]),x+187+k*111,row+15,16,WHITE);
 }
 DrawText(TextFormat("Secilen   /   %s",racers[best30].label),x,y+321,19,MINT);
 if(plan.kind==2){
  Genes g=parent30.body;
  DrawText(TextFormat(plan.body==ORB?"Nesil %u   Cap %.2f   Kabuk %.2f   Surtunme %.2f   Yuk %.2f   Motor %.2f   Ray %.2f":plan.body==SNAKE?"Nesil %u   Boy %.2f   En %.2f   Surtunme %.2f   Kutle %.2f   Motor %.2f   Eklem %.2f":"Nesil %u     Bacak %.2f   Govde %.2f   Ayak %.2f   Kutle %.2f   Motor %.2f   Eklem %.2f",parent30.generation,g.leg,g.width,g.foot,g.mass,g.motor,g.range),x,y+356,16,WHITE);
 }else DrawText(plan.kind?TextFormat("Her ag icin %d PPO guncellemesi",trained30):"Agirliklar sabit tutuldu.",x,y+356,16,WHITE);
 DrawText(io30?"Kayit hatasi  /  Klasor yazma iznini kontrol et":"Sonuclar RobotLab30.csv dosyasina eklendi.",x,y+396,16,io30?PEACH:MUTED);
 if(button30(x,y+448,220,"Ayarlara don",0))return 0;
 if(button30(x+232,y+448,202,"Ana pist",0))return -1;
 if(button30(x+574,y+448,282,plan.kind==2?"Sonraki nesil":plan.kind?"Egitime devam":"Tekrarla",1))return 1;
 return 3;
}
static int fieldMenu(Color *colors){
 int phase=0,first=1,loops=0,rate=4,duration=2,watch=-1,hold=0,steps=1,remaining=0;
 int back=1;double acc=0,showUntil=0;
 picks30();
 while(1){
  if(WindowShouldClose()){back=0;break;}
  if(IsKeyPressed(KEY_ESCAPE))break;
  int w=GetScreenWidth(),h=GetScreenHeight(),x=w/2-428,y=h/2-240;
  if(phase==1){
   if(!prepare30(first))phase=5;
   else{
    first=0;hold=0;acc=0;phase=plan.kind?4:2;
    remaining=plan.kind==1?steps:1;
   }
  }
  if(phase==4){
   if(!training30){
    training30=launch(0,practice30);
    if(!training30)practice30(0);
   }
   if(!training30||ended(0)){
    if(training30)joinJob(0);
    training30=0;trained30++;
    if(!--remaining){startHeat();phase=2;}
   }
  }
  if(phase==2&&!hold){
   acc+=fmin(.08,GetFrameTime())*rate;
   while(acc>=H){
    acc-=H;
    if(advance30()&&finishHeat()){phase=3;showUntil=GetTime()+2;break;}
   }
  }
  BeginDrawing();ClearBackground(phase==2?COL(166,218,245):DARK);
  if(!phase){first=1;phase=configure30(x,y,&duration,&loops,&rate,&steps);}
  else if(phase==2)phase=run30(phase,&loops,&watch,&rate,&hold,colors);
  else if(phase==3){
   phase=result30(x,y,colors);
   if(phase==3&&plan.kind&&loops&&!io30&&GetTime()>showUntil)phase=1;
  }else if(phase==4){
   DrawText(TextFormat("%s   /   %s",names[plan.body],modes30[plan.kind]),x,y+135,28,MINT);
   DrawText(TextFormat("PPO egitimi    %d / %d",plan.kind==1?steps-remaining+1:1,plan.kind==1?steps:1),x,y+205,24,WHITE);
   DrawText("Ana pistin agirliklari korunuyor.",x,y+253,18,MUTED);
   if(button30(x,y+300,160,"Ana pist",0))phase=-1;
  }else if(phase==5){
   DrawText("Fizik modeli acilamadi.",x,y+160,24,PEACH);
   if(button30(x,y+214,212,"Geri don",1))phase=0;
  }
  EndDrawing();
  if(phase<0)break;
  if(!phase)clear30();
 }
 if(training30){joinJob(0);training30=0;}
 clear30();return back;
}
