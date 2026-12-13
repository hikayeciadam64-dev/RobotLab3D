static int intensity=100;
static double level(double low,double mid,double high){
 if(intensity==0)return low;
 if(intensity==50)return mid;
 if(intensity==100)return high;
 return intensity<50?low+(mid-low)*intensity/50.:mid+(high-mid)*(intensity-50)/50.;
}
