// Exact corner-class word counts modulo one prime below 2^61 (n x n x n modulo rotation, 3,674,160 anchored corner states).
// stdin: name L D prime ; L rows K[c][0..3] ; m class indices.  Prints (words of cost <= D in class) mod p, and the total over all classes mod p.
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; static const int N=3674160; typedef array<uint8_t,24> P; typedef uint64_t u64; typedef unsigned __int128 u128;
static P mv(int a){ P p{}; int u=(a+1)%3,v=(a+2)%3;
 for(int i=0;i<24;i++){int j=i/3,b=i%3; int x[3]={j>>2&1,j>>1&1,j&1};
  if(x[a]){ int xu=x[u],xv=x[v]; x[u]=1-xv; x[v]=xu; if(b==u)b=v; else if(b==v)b=u; }
  p[3*(4*x[0]+2*x[1]+x[2])+b]=i;} return p;}
static int rk(const P&p){int r=0; for(int i=3;i<24;i+=3){int d=0;for(int j=i+3;j<24;j+=3)d+=p[j]/3<p[i]/3; r=r*(8-i/3)+d;}
 for(int i=3;i<21;i+=3)r=3*r+p[i]%3; return r;}
int main(){
 vector<int> nx[3]; for(auto&v:nx)v.assign(N,-1);
 {vector<P> st(N); vector<char> seen(N,0); vector<int> q{0}; for(int i=0;i<24;i++)st[0][i]=i; seen[0]=1; P g[3]={mv(0),mv(1),mv(2)};
  for(size_t k=0;k<q.size();k++){int i=q[k];for(int a=0;a<3;a++){P y;for(int t=0;t<24;t++)y[t]=st[i][g[a][t]];int r=rk(y);nx[a][i]=r;if(!seen[r]){seen[r]=1;st[r]=y;q.push_back(r);}else if(st[r]!=y)abort();}}
  if((int)q.size()!=N)abort();}
 vector<int> c2[3],c3[3]; for(int a=0;a<3;a++){c2[a].resize(N);c3[a].resize(N); for(int i=0;i<N;i++){c2[a][i]=nx[a][nx[a][i]];c3[a][i]=nx[a][c2[a][i]];}}
 char name[64]; int L,D,m; u64 p; if(scanf("%63s %d %d %lu",name,&L,&D,&p)!=4)return 1; vector<array<u64,4>>K(L+1); for(int k=1;k<=L;k++)for(int r=0;r<4;r++) if(scanf("%lu",&K[k][r])!=1)return 1;
 if(scanf("%d",&m)!=1)return 1; vector<int> idx(m); for(int&i:idx) if(scanf("%d",&i)!=1)return 1;
 vector<vector<u64>> Pn((L+1)*3,vector<u64>(N,0)),X(3,vector<u64>(N)); vector<u64> cum(N,0); for(int a=0;a<3;a++)Pn[a][0]=1; cum[0]=1;
 for(int d=1;d<=D;d++){
  #pragma omp parallel for schedule(static)
  for(int i=0;i<N;i++) for(int a=0;a<3;a++){ u128 s=0; for(int k=1;k<=min(d,L);k++){auto&q=Pn[((d-k)%(L+1))*3+a]; s+=(u128)K[k][0]*q[i]+(u128)K[k][3]*q[nx[a][i]]+(u128)K[k][2]*q[c2[a][i]]+(u128)K[k][1]*q[c3[a][i]];} X[a][i]=(u64)(s%p); }
  #pragma omp parallel for schedule(static)
  for(int i=0;i<N;i++){ u128 s=(u128)X[0][i]+X[1][i]+X[2][i]; for(int a=0;a<3;a++)Pn[(d%(L+1))*3+a][i]=(u64)((s-X[a][i])%p); cum[i]=(u64)((s+cum[i])%p); }
 }
 u64 tot=0; for(int i=0;i<N;i++) tot=(u64)(((u128)tot+cum[i])%p);
 {FILE*f=fopen(getenv("DUMP"),"wb"); fwrite(cum.data(),8,N,f); fclose(f);} printf("%s D %d prime %lu total %lu classes",name,D,p,tot); for(int i:idx) printf(" %d:%lu",i,cum[i]); printf("\n");
}
