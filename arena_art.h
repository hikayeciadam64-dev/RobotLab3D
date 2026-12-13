// Stadium coordinates are relative to the center of the current active track.
static bool lanePaint=true;
static Color team18[CAP]={{39,201,255,255},{255,130,58,255},{62,228,149,255},{202,141,255,255},{255,54,78,255},{255,201,46,255},{44,225,211,255}};
static float line32(int i,bool experiments){
 return experiments?-5+2.5*i:-half36(roster)+LANE36*i;
}
static void paint18(Camera3D cam,bool experiments){
 for(int i=0;i<(experiments?4:roster);i++){
  int id=experiments?i:order34(i);
  float x=(line32(i,experiments)+line32(i+1,experiments))*.5,width=line32(i+1,experiments)-line32(i,experiments);
  float factor=width/2.5f;
  Color c=team18[id];
  rlPushMatrix();rlTranslatef(x,0,0);rlScalef(factor,1,1);x=0;
  DrawPlane(V(x,.001,1.88),(Vector2){2.28,3.52},COL(29,55,90));
  mark(x,3.53,2.25,.13,c);
  for(int s=-1;s<2;s+=2){
   mark(x+s*1.075,1.81,.085,3.36,c);
   mark(x+s*.81,.18,.52,.085,c);
   mark(x+s*.84,3.26,.43,.09,c);
  }
  rlPushMatrix();rlTranslatef(x,0,2.59);
  if(cam.position.z<2.59)rlRotatef(180,0,1,0);
  rlScalef(1/factor,1,1);number17(id+1,0,0,WHITE);rlPopMatrix();
  for(int j=0;j<3;j++){
   mark(x,1.06+j*.24,1.04-j*.23,.108,c);
   mark(x,-98.5-j*.25,1.28-j*.27,.09,c);
  }
  for(int j=1;j<10;j++)mark(x,-j*10+.12,.8,.08,c);
  rlPopMatrix();
 }
}
static void fence18(int panels,double t,float len){
 const Color navy=COL(34,55,82),ice=COL(147,217,235);
 float pitch=len/panels;
 block(0,.27,0,.50,.54,len,navy);
 block(0,.56,0,.51,.065,len,ice);
 block(0,3.06,0,.065,.065,len,ice);
 for(int j=0;j<=panels;j++){
  float z=j*pitch-len*.5;
  block(0,1.8,z,.075,2.56,.07,navy);
  block(0,3.1,z,.13,.06,.13,WHITE);
  if(j==panels)break;
  Color glow=team18[(j/3)%roster];
  block(0,.29,z+pitch*.5,.51,.20,pitch-.12,glow);
  block(0,.29,z+pitch*.5,.52,.055,pitch-.18,ColorBrightness(glow,-.23));
  block(0,.29,z+.23+fmodf(j+t*1.1,2.6),.53,.16,.16,WHITE);
  for(int k=1;k<=3;k++)DrawLine3D(V(0,.55+.62*k,z),V(0,.55+.62*k,z+pitch),COL(168,215,224));
 }
}
static void perimeter18(Camera3D cam,double time,float edge,int lanes,bool exp){
 float rail=edge+1.55f,span=2*rail+.48f;
 for(int s=-1;s<=1;s+=2){
  if(cam.position.x*s<rail-.25||cam.position.y>10){
   rlPushMatrix();rlTranslatef(s*rail,0,-51);fence18(36,time,115);rlPopMatrix();}
  if((s<0?cam.position.z<6.3:cam.position.z>-108.3)||cam.position.y>10){
   rlPushMatrix();rlTranslatef(0,0,s<0?6.55:-108.55);rlRotatef(90,0,1,0);fence18((int)ceilf(rail*.63),time,2*rail);rlPopMatrix();}
 }
 // Finish bridge clears the full track and the spectator fence.
 if(cam.position.z>-99||cam.position.y>12||cam.target.z>-94){
  block(0,5.75,-100,span,1.26,.58,INK);
  for(int s=-1;s<=1;s+=2){
   block(rail*s,4.3,-100,.38,2.1,.48,INK);
   for(int j=0;j<8;j++)for(int k=0;k<4;k++)
    block(s*(rail-2.59+j*.32),5.28+k*.31,-100,.32,.31,.61,(j+k)%2?WHITE:INK);
  }
  for(int i=0;i<lanes;i++)block((i-(lanes-1)*.5)*span/lanes,5.07,-100,span/lanes-.04,.09,.61,team18[exp?i:order34(i)]);
  // Pixel lettering FINISH
  const int letters[6][5]={{7,4,6,4,4},{7,2,2,2,7},{9,13,11,9,9},{7,2,2,2,7},{7,4,7,1,7},{5,5,7,5,5}};
  for(int j=0;j<6;j++)for(int k=0;k<5;k++)for(int l=0;l<4;l++)
   if(letters[j][k]&(1<<l))block((j-2.5)*1.05+(1-l)*.21,6.15-k*.21,-100,.206,.206,.62,WHITE);
 }
 for(int j=0;j<17;j++){
  float a=j*2.4f,x=83*cosf(a),z=-50+96*sinf(a),y=11+(j%5)*2.8;
  block(x,y,z,13,1.3,8,COL(225,239,246));
  block(x+1,y+1.2,z,7,1.7,5,WHITE);
 }
}
