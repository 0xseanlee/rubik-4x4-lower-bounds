// CLAUDE_EXP_001: corner-conditioned canonical-word counts, every metric, long double survey.
// Independent engine: corners as (perm rank, twist rank) built from facelet geometry.
// Survey only (floating point). Exact versions of any claimed inequality are separate.
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;
static const int N=3674160;
typedef array<uint8_t,24> P;            // corner stickers: 3*corner+axis ; pullback
static P mv(int a){ P p{}; int u=(a+1)%3,v=(a+2)%3;
 for(int i=0;i<24;i++){int j=i/3,b=i%3; int x[3]={j>>2&1,j>>1&1,j&1};
  if(x[a]){ int xu=x[u],xv=x[v]; x[u]=1-xv; x[v]=xu; if(b==u)b=v; else if(b==v)b=u; }
  p[3*(4*x[0]+2*x[1]+x[2])+b]=i;} return p;}
static int rk(const P&p){int r=0; for(int i=3;i<24;i+=3){int d=0;for(int j=i+3;j<24;j+=3)d+=p[j]/3<p[i]/3; r=r*(8-i/3)+d;}
 for(int i=3;i<21;i+=3)r=3*r+p[i]%3; return r;}
struct Metric{string name; vector<array<int,4>> g; int guess;};
int main(int argc,char**argv){
 string only=argc>1?argv[1]:"";
 // transitions
 vector<int> nx[3]; for(auto&v:nx)v.assign(N,-1);
 {vector<P> st(N); vector<char> seen(N,0); vector<int> q{0}; for(int i=0;i<24;i++)st[0][i]=i; seen[0]=1; P g[3]={mv(0),mv(1),mv(2)};
  for(size_t k=0;k<q.size();k++){int i=q[k];for(int a=0;a<3;a++){P y;for(int t=0;t<24;t++)y[t]=st[i][g[a][t]];int r=rk(y);nx[a][i]=r;if(!seen[r]){seen[r]=1;st[r]=y;q.push_back(r);}else if(st[r]!=y)abort();}}
  if((int)q.size()!=N)abort();}
 vector<Metric> M;
 auto gen=[&](function<bool(int,int)> ok,bool half,bool axial){vector<array<int,4>> g;
   if(axial){for(int m=1;m<256;m++)g.push_back({m&3,m>>2&3,m>>4&3,m>>6&3});return g;}
   for(int l=0;l<4;l++)for(int h=l;h<4;h++)if(!(l==0&&h==3)&&ok(l,h))for(int t=1;t<4;t++)if(half||t!=2){array<int,4>e{};for(int j=l;j<=h;j++)e[j]=t;g.push_back(e);}
   return g;};
 auto S=[](int l,int h){return l==h;};auto W=[](int l,int h){return l==0||h==3;};auto B=[](int,int){return true;};
 M.push_back({"SSTM",gen(S,1,0),32});M.push_back({"OBTM",gen(W,1,0),35});M.push_back({"BTM",gen(B,1,0),29});
 M.push_back({"SSQTM",gen(S,0,0),38});M.push_back({"OBQTM",gen(W,0,0),42});M.push_back({"BQTM",gen(B,0,0),33});M.push_back({"ATM",gen(B,1,1),22});
 long double F=1;for(int i=1;i<=24;i++)F*=i;F=F*F;for(int i=0;i<6;i++)F/=24;
 printf("fiber F = %.6Le\n",F);
 for(auto&m:M){ if(only.size()&&only!=m.name)continue;
  int dist[64];fill_n(dist,64,-1);dist[0]=0;vector<int>q{0};
  for(size_t k=0;k<q.size();k++)for(auto&e:m.g){int x=q[k];int a=((x&3)+e[3]-e[0]+4)&3,b=((x>>2&3)+e[2]-e[0]+4)&3,c=((x>>4)+e[1]-e[0]+4)&3;int y=a+4*b+16*c;if(dist[y]<0){dist[y]=dist[x]+1;q.push_back(y);}}
  int L=*max_element(dist,dist+64);vector<array<int,4>>K(L+1);for(auto&k:K)k={0,0,0,0};
  for(int x=1;x<64;x++)K[dist[x]][x&3]++;
  printf("== %s  generators/axis rows (cost: r0 r1 r2 r3)\n",m.name.c_str());for(int k=1;k<=L;k++)printf("   %d: %d %d %d %d\n",k,K[k][0],K[k][1],K[k][2],K[k][3]);
  // X[d%(L+1)][a][u]: exact weight d ending on axis a; Pn = exact weight d not ending on axis a
  vector<vector<double>> Pn((L+1)*3,vector<double>(N,0.0));vector<double> cum(N,0.0),cumprev(N,0.0),cumprev2(N,0);
  for(int a=0;a<3;a++)Pn[a][0]=1; cum[0]=1;
  vector<vector<double>> X(3,vector<double>(N));
  for(int d=1;d<=m.guess+3;d++){
   for(int a=0;a<3;a++){
    #pragma omp parallel for schedule(static)
    for(int i=0;i<N;i++){int c1=nx[a][i],c2=nx[a][c1],c3=nx[a][c2];double s=0;
      // word u = p * T^r  => p = u T^-r ; T^-1 = T^3
      for(int k=1;k<=min(d,L);k++){auto&p=Pn[((d-k)%(L+1))*3+a];s+=K[k][0]*p[i]+K[k][3]*p[c1]+K[k][2]*p[c2]+K[k][1]*p[c3];}
      X[a][i]=s;}
   }
   cumprev2=cumprev;cumprev=cum;double tot=0;
   #pragma omp parallel for reduction(+:tot)
   for(int i=0;i<N;i++){double s=X[0][i]+X[1][i]+X[2][i];for(int a=0;a<3;a++)Pn[(d%(L+1))*3+a][i]=s-X[a][i];cum[i]+=s;tot+=cum[i];}
   if(d>=m.guess-2){
     int arg=min_element(cum.begin(),cum.end())-cum.begin();
     // parity-class versions: exact weights d,d-2,... only meaningful for metrics with sign law
     printf("  d=%d  avg ratio %.5g  min ratio %.5g at %d  target123080 %.5g\n",d,tot/N/(double)F,cum[arg]/(double)F,arg,cum[123080]/(double)F);
     fflush(stdout);}
  }
 }
}
