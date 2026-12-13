// Explore correlated policy weights. The observation clock drives hidden units;
// accepting any proposed network requires passing the normal unassisted tests.
static void rhythm(Net *n,int i,unsigned *seed){
 memset(n,0,sizeof *n);
 int k=random32(seed)%2?122:124;
 n->w[k]=.75;n->w[DIM+k+1]=.75;
 float swing=.038+.032*randUnit(seed),lift=.057+.045*randUnit(seed);
 float lean=.026*randUnit(seed),roll=.024*randUnit(seed);
 float offset=.014*randUnit(seed);
 if(i==3){swing*=1.35;lift*=2.1;roll*=1.6;}
 for(int j=0;j<(i==1?4:2);j++){
  int u=j*(i==3?11:4),side=(j==0||j==3)?1:-1,flex=j>=2?-1:1;
  float *hip=head(n,u),*knee=head(n,u+(i==3?3:2)),*ankle=head(n,u+(i==3?4:3));
  hip[0]=side*swing;hip[1]=side*lift*.50*flex;hip[WIDTH]=offset+lift*.30*flex;
  knee[1]=-side*lift*flex;knee[WIDTH]=-.62*lift*flex;
  ankle[0]=-side*swing*1.35;ankle[1]=side*lift*.7*flex;ankle[WIDTH]=lift*.38*flex+lean;
  head(n,u+1)[1]=roll;
 }
}
