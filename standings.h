// Current position, not the furthest point previously visited.
static double distanceNow(int i){
 return bots[i].finished?100.0:fmin(99.99,position32(bots+i)[1]);
}
static int eligible(int i){
 return bots[i].finished||(inside(i,position32(bots+i)[0])&&position32(bots+i)[1]<100);
}
static long positionKey(int i){
 if(!eligible(i))return -100000000;
 if(bots[i].finished)return 1000000-bots[i].ticks;
 return lround(distanceNow(i)*100);
}
static void standings(int *order,int *rank){
 for(int i=0;i<roster;i++){
 int j=i;
 while(j>0&&positionKey(i)>positionKey(order[j-1])){
 order[j]=order[j-1];j--;}
 order[j]=i;}
 for(int j=0;j<roster;j++){
 int i=order[j];
 rank[i]=!eligible(i)?0:(j>0&&positionKey(i)==positionKey(order[j-1])?rank[order[j-1]]:j+1);}
}
