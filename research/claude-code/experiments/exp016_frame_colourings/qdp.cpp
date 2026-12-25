// exact-structure DP (double precision) of word counts over a colouring quotient, in an arbitrary anchor frame.
// usage: qdp gen.txt depth lx ly lz COLOURSPEC [parity]   COLOURSPEC: 56 chars for 8 corner positions, 24 wings, 24 centres
//   (same char = indistinguishable class; '.' chars are ordinary colours too).  parity=odd|even restricts word costs (SSQTM).
#include <bits/stdc++.h>
using namespace std; typedef unsigned long long u64;
int P=56; int perm[3][4][56]; map<array<int,3>,int> cst; 
int main(int ac,char**argv){
 ifstream f(argv[1]); for(int a=0;a<3;a++)for(int l=0;l<4;l++)for(int i=0;i<56;i++)f>>perm[a][l][i];
 string tok; while(f>>tok){ if(tok.find(':')==string::npos)break; cst[{tok[0]-'0',tok[1]-'0',tok[2]-'0'}]=stoi(tok.substr(4)); }
 int D=atoi(argv[2]); int lay[3]={atoi(argv[3]),atoi(argv[4]),atoi(argv[5])}; string spec=argv[6]; int par=ac>7?(string(argv[7])=="odd"?1:0):-1;
 // kinds: corners 0..7, wings 8..31, centres 32..55; colours per kind
 vector<int> start(56); map<char,int> cid; for(int i=0;i<56;i++){ if(!cid.count(spec[i])) {int k=cid.size(); cid[spec[i]]=k;} start[i]=cid[spec[i]]; }
 int K=cid.size();
 // state = colour per place; rank via multinomial over each kind separately (kinds never mix)
 int lo[3]={0,8,32},hi[3]={8,32,56};
 vector<vector<int>> cnt(3,vector<int>(K,0)); for(int k=0;k<3;k++)for(int i=lo[k];i<hi[k];i++)cnt[k][start[i]]++;
 // multinomial ranking per kind
 auto binom=[&](int n,int r)->u64{ if(r<0||r>n)return 0; u64 b=1; for(int i=1;i<=r;i++)b=b*(n-r+i)/i; return b;};
 auto multi=[&](vector<int> c)->u64{u64 r=1;int n=0;for(int x:c){n+=x;r*=binom(n,x);}return r;};
 vector<u64> sz(3); for(int k=0;k<3;k++)sz[k]=multi(cnt[k]);
 u64 S=sz[0]*sz[1]*sz[2]; fprintf(stderr,"classes %llu (%llu x %llu x %llu)\n",S,sz[0],sz[1],sz[2]); if(S>400000000ULL)return 1;
 // rank of a colour sequence of one kind: lexicographic multiset rank
 auto rank1=[&](const int*c,int n,vector<int> ct)->u64{ u64 r=0; u64 tot=multi(ct); for(int i=0;i<n;i++){ for(int x=0;x<c[i];x++) if(ct[x]){ ct[x]--; r+=multi(ct); ct[x]++; } ct[c[i]]--; } return r; };
 auto unrank1=[&](u64 r,int n,vector<int> ct,int*c){ for(int i=0;i<n;i++){ for(int x=0;x<K;x++) if(ct[x]){ ct[x]--; u64 m=multi(ct); if(r<m){c[i]=x;break;} r-=m; ct[x]++; } } };
 // per kind, per generator (a, l != lay[a]): transition table of inverse action: y -> y.g^{-1}
 vector<vector<vector<uint32_t>>> G(3,vector<vector<uint32_t>>(9));
 int gi=0; vector<pair<int,int>> gens; for(int a=0;a<3;a++)for(int l=0;l<4;l++)if(l!=lay[a])gens.push_back({a,l});
 for(int k=0;k<3;k++){ int n=hi[k]-lo[k]; for(int g=0;g<9;g++){ auto[a,l]=gens[g]; G[k][g].resize(sz[k]);
   // inverse permutation of places within kind
   vector<int> ip(n); for(int i=0;i<n;i++) ip[perm[a][l][lo[k]+i]]=i;
   #pragma omp parallel for
   for(u64 r=0;r<sz[k];r++){ int c[24],d[24]; unrank1(r,n,cnt[k],c); // colouring y: colour at place i. y.g^{-1}: colour at place i = y colour at place g(i)
     for(int i=0;i<n;i++) d[i]=c[perm[a][l][lo[k]+i]]; G[k][g][r]=rank1(d,n,cnt[k]); } } }
 auto idx=[&](u64 r0,u64 r1,u64 r2){return (r0*sz[1]+r1)*sz[2]+r2;};
 auto gather=[&](const vector<double>&x,int g,vector<double>&y){ const auto&t0=G[0][g];const auto&t1=G[1][g];const auto&t2=G[2][g];
   #pragma omp parallel for
   for(u64 r0=0;r0<sz[0];r0++)for(u64 r1=0;r1<sz[1];r1++){ u64 b=idx(r0,r1,0), bb=idx(t0[r0],t1[r1],0); for(u64 r2=0;r2<sz[2];r2++) y[b+r2]=x[bb+t2[r2]]; } };
 int s0[3]; for(int k=0;k<3;k++) s0[k]=rank1(&start[lo[k]],hi[k]-lo[k],cnt[k]);
 int mc=0; for(auto&[u,c]:cst)mc=max(mc,c);
 vector<double> zero(S,0.0), d0(S,0.0); d0[idx(s0[0],s0[1],s0[2])]=1;
 vector<array<vector<double>,3>> av(D+1); av[0]={d0,d0,d0}; vector<double> tot=(par==1)?zero:d0; double cw=(par==1)?0:1;
 vector<array<double,3>> cn(D+1); cn[0]={1,1,1};
 vector<double> t1(S),t2(S),acc(S),R(S),Tm(S);
 for(int m=1;m<=D;m++){ array<vector<double>,3> E; array<double,3> ce;
  for(int a=0;a<3;a++){ int g1=a*3,g2=a*3+1,g3=a*3+2; // the three non-anchor layers of axis a, in increasing layer order
   vector<int> L; for(int l=0;l<4;l++) if(l!=lay[a]) L.push_back(l);
   // syllable vector over the 4 layers relative to anchor layer: v[L[j]] = e_j, v[lay]=0 ; cost from table keyed by (v1-v0,v2-v0,v3-v0)
   auto costOf=[&](int e0,int e1,int e2)->int{ int v[4]; v[lay[a]]=0; v[L[0]]=e0;v[L[1]]=e1;v[L[2]]=e2; return cst[{(v[1]-v[0]+8)%4,(v[2]-v[0]+8)%4,(v[3]-v[0]+8)%4}]; };
   vector<double> Eout(S,0.0); double cc=0;
   // Horner over layer L[2] (g3), L[1] (g2), L[0] (g1)
   vector<double> T3acc(S,0.0);
   for(int e2=3;e2>=0;e2--){ vector<double> T2acc(S,0.0);
     for(int e1=3;e1>=0;e1--){ vector<double> T1acc(S,0.0);
       for(int e0=3;e0>=0;e0--){ if(e0<3){ gather(T1acc,g1,t1); T1acc.swap(t1);} int c=costOf(e0,e1,e2); if((e0|e1|e2) && c<=m){ const auto&src=av[m-c][a]; if(src.size()){ for(u64 i=0;i<S;i++) T1acc[i]+=src[i]; cc+=cn[m-c][a];} } }
       if(e1<3){ gather(T2acc,g2,t1); T2acc.swap(t1);} for(u64 i=0;i<S;i++) T2acc[i]+=T1acc[i]; }
     if(e2<3){ gather(T3acc,g3,t1); T3acc.swap(t1);} for(u64 i=0;i<S;i++) T3acc[i]+=T2acc[i]; }
   E[a].swap(T3acc); ce[a]=cc; }
  for(int a=0;a<3;a++){ av[m][a].resize(S); auto&x=E[(a+1)%3];auto&y=E[(a+2)%3]; for(u64 i=0;i<S;i++)av[m][a][i]=x[i]+y[i]; cn[m][a]=ce[(a+1)%3]+ce[(a+2)%3]; }
  if(par<0||m%2==par){ for(u64 i=0;i<S;i++) tot[i]+=E[0][i]+E[1][i]+E[2][i]; cw+=ce[0]+ce[1]+ce[2]; }
  if(m>mc) for(int a=0;a<3;a++){ vector<double>().swap(av[m-mc-1][a]); }
 }
 u64 reach=0; double mn=1e300; u64 am=0; for(u64 i=0;i<S;i++) if(tot[i]>0){reach++; if(tot[i]<mn){mn=tot[i];am=i;}}
 double check=0; for(u64 i=0;i<S;i++)check+=tot[i];
 { double mean=cw/reach, chi=0, sl=0, sl2=0; vector<float> ld; ld.reserve(reach);
   for(u64 i=0;i<S;i++) if(tot[i]>0){ double r=tot[i]/mean; chi+=(r-1)*(r-1); double l=log(r); sl+=l; sl2+=l*l; ld.push_back(l);} chi/=reach;
   sort(ld.begin(),ld.end()); auto q=[&](double f){return ld[(size_t)(f*(ld.size()-1))];};
   double m=sl/reach, sd=sqrt(max(0.0,sl2/reach-m*m));
   fprintf(stdout,"STATS chi2 %.6e  logdens mean %.5f sd %.5f  min %.5f  q1e-4 %.5f q1e-2 %.5f median %.5f max %.5f  gauss_pred_min %.5f\n",chi,m,sd,ld.front(),q(1e-4),q(1e-2),q(0.5),ld.back(),m-sd*sqrt(2*log((double)reach)));
   FILE*fo=getenv("QDP_DUMP")?fopen(getenv("QDP_DUMP"),"wb"):nullptr; if(fo){fwrite(tot.data(),8,S,fo);fclose(fo);} }
 const double N=7401196841564901869874093974498574336000000000.0; printf("%s d=%d anchor %d%d%d reached %llu/%llu words/N %.6f (sum check %.3e) min/mean %.6f  BOUND RATIO min*reach/N %.6f\n",spec.c_str(),D,lay[0],lay[1],lay[2],reach,S,cw/N,check/cw-1,mn*reach/cw,mn*reach/N);
}
