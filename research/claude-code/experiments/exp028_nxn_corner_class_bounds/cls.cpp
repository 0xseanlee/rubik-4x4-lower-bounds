// Corner-class counts for the n x n x n cube modulo rotation (3,674,160 anchored corner states), any metric.
// input (stdin): L, then L rows K[c][0..3]; growth scale g; D; parity flag. Prints per budget: average and minimum of (words in class with budget <= d)/(mean over classes), all words and each length parity.
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; static const int N=3674160; typedef array<uint8_t,24> P;
static P mv(int a){ P p{}; int u=(a+1)%3,v=(a+2)%3;
 for(int i=0;i<24;i++){int j=i/3,b=i%3; int x[3]={j>>2&1,j>>1&1,j&1};
  if(x[a]){ int xu=x[u],xv=x[v]; x[u]=1-xv; x[v]=xu; if(b==u)b=v; else if(b==v)b=u; }
  p[3*(4*x[0]+2*x[1]+x[2])+b]=i;} return p;}
static int rk(const P&p){int r=0; for(int i=3;i<24;i+=3){int d=0;for(int j=i+3;j<24;j+=3)d+=p[j]/3<p[i]/3; r=r*(8-i/3)+d;}
 for(int i=3;i<21;i+=3)r=3*r+p[i]%3; return r;}
int main(int argc,char**argv){
 vector<int> nx[3]; for(auto&v:nx)v.assign(N,-1); vector<char> par(N,0);
 {vector<P> st(N); vector<char> seen(N,0); vector<int> q{0}; for(int i=0;i<24;i++)st[0][i]=i; seen[0]=1; P g[3]={mv(0),mv(1),mv(2)};
  for(size_t k=0;k<q.size();k++){int i=q[k];for(int a=0;a<3;a++){P y;for(int t=0;t<24;t++)y[t]=st[i][g[a][t]];int r=rk(y);nx[a][i]=r;if(!seen[r]){seen[r]=1;st[r]=y;par[r]=!par[i];q.push_back(r);}else if(st[r]!=y)abort();}}
  if((int)q.size()!=N)abort();}
 vector<int> c2[3]; for(int a=0;a<3;a++){c2[a].resize(N); for(int i=0;i<N;i++)c2[a][i]=nx[a][nx[a][i]];}
 int cases; if(scanf("%d",&cases)!=1)return 1;
 while(cases--){ char name[64]; int L,D,from; double g; if(scanf("%63s %d %lf %d %d",name,&L,&g,&D,&from)!=5)return 1; vector<array<double,4>>K(L+1);
  double s=1; for(int k=1;k<=L;k++){ s/=g; for(int r=0;r<4;r++){double x; if(scanf("%lf",&x)!=1)return 1; K[k][r]=x*s;} }
  vector<vector<double>> Pn((L+1)*3,vector<double>(N,0.0)); vector<double> cum[2]={vector<double>(N,0.0),vector<double>(N,0.0)};
  for(int a=0;a<3;a++)Pn[a][0]=1; cum[0][0]=1; vector<vector<double>> X(3,vector<double>(N));
  double t0=omp_get_wtime();
  for(int d=1;d<=D;d++){
   #pragma omp parallel for schedule(static)
   for(int i=0;i<N;i++) for(int a=0;a<3;a++){ int c1=nx[a][i],cc=c2[a][i],c3=c2[a][c1]; double s=0;
      for(int k=1;k<=min(d,L);k++){auto&p=Pn[((d-k)%(L+1))*3+a]; s+=K[k][0]*p[i]+K[k][3]*p[c1]+K[k][2]*p[cc]+K[k][1]*p[c3];} X[a][i]=s; }
   double ig=1/g; auto&C=cum[d&1]; auto&C0=cum[!(d&1)];
   #pragma omp parallel for schedule(static)
   for(int i=0;i<N;i++){ double s=X[0][i]+X[1][i]+X[2][i]; for(int a=0;a<3;a++)Pn[(d%(L+1))*3+a][i]=s-X[a][i]; C[i]=C[i]*ig*ig*1.0; C[i]=C[i]+s; (void)C0; }
   // cum[e] is kept relative to g^d of its own last update
   if(d>=from){ // words of budget <= d : cum[d&1] (scale g^d) + cum[other]/g
     double tot=0,mn=1e300,te=0,me=1e300; int am=0,ae=0; double tcp[2]={0,0},mcp[2]={1e300,1e300}; int acp[2]={0,0};
     for(int i=0;i<N;i++){ double v=C[i]+C0[i]*ig; tot+=v; if(v<mn)mn=v,am=i; te+=C[i]; if(C[i]<me)me=C[i],ae=i; int p=par[i]; tcp[p]+=v; if(v<mcp[p])mcp[p]=v,acp[p]=i; }
     printf("%s d=%d avg(log10 scaled words)=%.6f min/avg=%.6f at %d | words with length = d mod 2: total %.6f, min/avg %.6f at %d | corner parity classes: even share %.6f min/avg %.6f at %d, odd share %.6f min/avg %.6f at %d\n",name,d,log10(tot),mn/(tot/N),am,te/tot,me/(te/N),ae,tcp[0]/tot,mcp[0]/(tcp[0]/(N/2)),acp[0],tcp[1]/tot,mcp[1]/(tcp[1]/(N/2)),acp[1]); fflush(stdout); }
  }
  fprintf(stderr,"%s %.1fs\n",name,omp_get_wtime()-t0);
 }
}
