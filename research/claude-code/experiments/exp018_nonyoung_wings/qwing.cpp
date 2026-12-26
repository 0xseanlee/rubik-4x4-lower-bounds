// qwing: double-precision dynamic program of OBTM/BTM/SSTM word counts over a coset space of the
// wings that is NOT a colouring: k tracked wings (labels 0..k-1), all others indistinguishable, and
// the labels taken modulo a permutation group H on the labels (H = S_k gives the plain k-subset
// quotient, a Young subgroup gives a colouring, AGL(3,2) or a wreath product give other spaces).
// A class is (set of k places occupied by tracked wings, H-orbit of the labelling of those places).
// usage: qwing gen.txt depth lx ly lz "w0 w1 ... w(k-1)" "Hgen1;Hgen2;..."   (Hgen = images of 0..k-1)
// The DP core (syllables by Horner over the three non-anchor layers, costs from the table) is the
// one of qdp.cpp (EXP_016), with corners and centres untracked.
#include <bits/stdc++.h>
using namespace std; typedef unsigned long long u64;
int perm[3][4][56]; map<array<int,3>,int> cst;
int main(int ac,char**argv){
 ifstream f(argv[1]); for(int a=0;a<3;a++)for(int l=0;l<4;l++)for(int i=0;i<56;i++)f>>perm[a][l][i];
 string tok; while(f>>tok){ if(tok.find(':')==string::npos)break; cst[{tok[0]-'0',tok[1]-'0',tok[2]-'0'}]=stoi(tok.substr(4)); }
 int D=atoi(argv[2]); int lay[3]={atoi(argv[3]),atoi(argv[4]),atoi(argv[5])};
 vector<int> tw; { stringstream ss(argv[6]); int x; while(ss>>x) tw.push_back(x); } int k=tw.size();
 vector<vector<int>> hg; { string s=argv[7]; stringstream ss(s); string part; while(getline(ss,part,';')){ stringstream t(part); vector<int> v; int x; while(t>>x) v.push_back(x); if((int)v.size()==k) hg.push_back(v);} }
 // patterns: orbits of labellings lam (slot -> label, a permutation of 0..k-1) under lam -> h o lam
 vector<int> fac(k+1,1); for(int i=1;i<=k;i++) fac[i]=fac[i-1]*i;
 auto prank=[&](const vector<int>&p){ int r=0; vector<int> used(k,0); for(int i=0;i<k;i++){ int c=0; for(int j=0;j<p[i];j++) if(!used[j]) c++; r+=c*fac[k-1-i]; used[p[i]]=1;} return r; };
 auto punrank=[&](int r){ vector<int> p(k), used(k,0); for(int i=0;i<k;i++){ int c=r/fac[k-1-i]; r%=fac[k-1-i]; for(int j=0;j<k;j++) if(!used[j]){ if(c==0){p[i]=j;used[j]=1;break;} c--; } } return p; };
 int NPm=fac[k]; vector<int> pid(NPm,-1); vector<vector<int>> rep; int NP=0;
 for(int r=0;r<NPm;r++) if(pid[r]<0){ rep.push_back(punrank(r)); deque<int> q{r}; pid[r]=NP; while(!q.empty()){ int u=q.front(); q.pop_front(); auto lam=punrank(u); for(auto&h:hg){ vector<int> m(k); for(int i=0;i<k;i++) m[i]=h[lam[i]]; int v=prank(m); if(pid[v]<0){pid[v]=NP; q.push_back(v);} } } NP++; }
 // k-subsets of 24 places, colex rank
 const int n=24; vector<vector<u64>> B(n+1,vector<u64>(k+1,0)); for(int i=0;i<=n;i++){B[i][0]=1; for(int j=1;j<=k&&j<=i;j++) B[i][j]=B[i-1][j-1]+(j<=i-1?B[i-1][j]:0);}
 u64 NSub=B[n][k]; u64 S=NSub*NP; fprintf(stderr,"k %d |H| %d patterns %d subsets %llu classes %llu\n",k,NPm/NP,NP,NSub,S);
 auto srank=[&](const int*pos){ u64 r=0; for(int j=0;j<k;j++) r+=(pos[j]>=j+1? B[pos[j]][j+1]:0); return r; };
 auto sunrank=[&](u64 r,int*pos){ int x=n-1; for(int j=k-1;j>=0;j--){ while(B[x][j+1]>r) x--; pos[j]=x; r-=B[x][j+1]; x--; } };
 vector<pair<int,int>> gens; for(int a=0;a<3;a++)for(int l=0;l<4;l++)if(l!=lay[a])gens.push_back({a,l});
 vector<vector<uint32_t>> G(9,vector<uint32_t>(S));
 for(int g=0;g<9;g++){ auto[a,l]=gens[g];
  #pragma omp parallel for schedule(static)
  for(u64 sr=0;sr<NSub;sr++){ int pos[16]; sunrank(sr,pos);
   for(int p=0;p<NP;p++){ int c[24]; for(int i=0;i<24;i++)c[i]=-1; for(int j=0;j<k;j++) c[pos[j]]=rep[p][j];
     int d[24]; for(int i=0;i<24;i++) d[i]=c[perm[a][l][8+i]];
     int np_[16]; vector<int> lam(k); int t=0; for(int i=0;i<24;i++) if(d[i]>=0){ np_[t]=i; lam[t]=d[i]; t++; }
     G[g][sr*NP+p]=srank(np_)*NP+pid[prank(lam)]; } } }
 // start: tracked wings at their home places, identity labelling
 int pos0[16]; vector<pair<int,int>> hp; for(int j=0;j<k;j++) hp.push_back({tw[j],j}); sort(hp.begin(),hp.end());
 vector<int> lam0(k); for(int j=0;j<k;j++){ pos0[j]=hp[j].first; lam0[j]=hp[j].second; }
 u64 s0=srank(pos0)*NP+pid[prank(lam0)];
 auto gather=[&](const vector<double>&x,int g,vector<double>&y){ const auto&t=G[g];
   #pragma omp parallel for schedule(static)
   for(u64 i=0;i<S;i++) y[i]=x[t[i]]; };
 int mc=0; for(auto&[u,c]:cst)mc=max(mc,c);
 vector<double> d0(S,0.0); d0[s0]=1;
 vector<array<vector<double>,3>> av(D+1); av[0]={d0,d0,d0}; vector<double> tot=d0; double cw=1;
 vector<array<double,3>> cn(D+1); cn[0]={1,1,1}; vector<double> t1(S);
 for(int m=1;m<=D;m++){ array<vector<double>,3> E; array<double,3> ce;
  for(int a=0;a<3;a++){ int g1=a*3,g2=a*3+1,g3=a*3+2; vector<int> L; for(int l=0;l<4;l++) if(l!=lay[a]) L.push_back(l);
   auto costOf=[&](int e0,int e1,int e2)->int{ int v[4]; v[lay[a]]=0; v[L[0]]=e0;v[L[1]]=e1;v[L[2]]=e2; return cst[{(v[1]-v[0]+8)%4,(v[2]-v[0]+8)%4,(v[3]-v[0]+8)%4}]; };
   double cc=0; vector<double> T3acc(S,0.0);
   for(int e2=3;e2>=0;e2--){ vector<double> T2acc(S,0.0);
     for(int e1=3;e1>=0;e1--){ vector<double> T1acc(S,0.0);
       for(int e0=3;e0>=0;e0--){ if(e0<3){ gather(T1acc,g1,t1); T1acc.swap(t1);} int c=costOf(e0,e1,e2); if((e0|e1|e2) && c<=m){ const auto&src=av[m-c][a]; if(src.size()){
           #pragma omp parallel for schedule(static)
           for(u64 i=0;i<S;i++) T1acc[i]+=src[i];
           cc+=cn[m-c][a];} } }
       if(e1<3){ gather(T2acc,g2,t1); T2acc.swap(t1);}
       #pragma omp parallel for schedule(static)
       for(u64 i=0;i<S;i++) T2acc[i]+=T1acc[i]; }
     if(e2<3){ gather(T3acc,g3,t1); T3acc.swap(t1);}
     #pragma omp parallel for schedule(static)
     for(u64 i=0;i<S;i++) T3acc[i]+=T2acc[i]; }
   E[a].swap(T3acc); ce[a]=cc; }
  for(int a=0;a<3;a++){ av[m][a].resize(S); auto&x=E[(a+1)%3];auto&y=E[(a+2)%3];
   #pragma omp parallel for schedule(static)
   for(u64 i=0;i<S;i++)av[m][a][i]=x[i]+y[i]; cn[m][a]=ce[(a+1)%3]+ce[(a+2)%3]; }
  #pragma omp parallel for schedule(static)
  for(u64 i=0;i<S;i++) tot[i]+=E[0][i]+E[1][i]+E[2][i];
  cw+=ce[0]+ce[1]+ce[2];
  if(m>mc) for(int a=0;a<3;a++){ vector<double>().swap(av[m-mc-1][a]); }
 }
 u64 reach=0; double mn=1e300; double check=0; for(u64 i=0;i<S;i++){ check+=tot[i]; if(tot[i]>0){reach++; if(tot[i]<mn)mn=tot[i];} }
 const double N=7401196841564901869874093974498574336000000000.0;
 printf("wings [%s] H [%s] |H| %d d=%d anchor %d%d%d classes %llu reached %llu words/N %.6f (sum check %.3e) min/mean %.6f  BOUND RATIO min*reach/N %.6f\n",
   argv[6],argv[7],NPm/NP,D,lay[0],lay[1],lay[2],S,reach,cw/N,check/cw-1,mn*reach/cw,mn*reach/N);
}
