// Usage caps for additive potentials: for a component type and every solved start, max over states x of E[#m], for t = 0..Tm.
// ./addcap MET kind k Tm out.txt ; kind w (k labelled wings, all starts), c (one colour, 6 faces), K (all corners; prefix uses corner-moving moves only)
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef long long ll; int NM;
int main(int c,char**a){ string met=a[1]; char kd=a[2][0]; int k=atoi(a[3]),Tm=atoi(a[4]); NM=met=="BTM"?54:27; vector<int> mv(3*NM*24); FILE*f=fopen(("mv_"+met+".bin").c_str(),"rb"); if(fread(mv.data(),4,mv.size(),f)!=mv.size())return 1; fclose(f);
 int off=(kd=='w'?0:kd=='c'?1:2)*NM*24; auto M=[&](int m,int p){return mv[off+m*24+p];};
 auto key=[&](const array<int,7>&s){ ll x=0; for(int i=0;i<k;i++) x=x*24+s[i]; return x; };
 vector<array<int,7>> starts; array<int,7> s{};
 if(kd=='w'){ function<void(int,int)> g=[&](int i,int lo){ if(i==k){starts.push_back(s);return;} for(int p=lo;p<24;p++){s[i]=p; g(i+1,p+1);} }; g(0,0); }
 else if(kd=='c'){ int F[6][4]; f=fopen("faces.bin","rb"); if(fread(F,4,24,f)!=24)return 1; fclose(f); for(auto&r:F){ for(int i=0;i<4;i++) s[i]=r[i]; starts.push_back(s);} }
 else { for(int i=0;i<7;i++) s[i]=atoi(a[6+i]); starts.push_back(s); }
 // closure
 unordered_map<ll,int> id; vector<array<int,7>> S; vector<vector<int>> T(NM); S.push_back(starts[0]); id[key(starts[0])]=0;
 for(size_t i=0;i<S.size();i++) for(int m=0;m<NM;m++){ array<int,7> t{}; for(int j=0;j<k;j++) t[j]=M(m,S[i][j]); if(kd=='c') sort(t.begin(),t.begin()+k); auto r=id.emplace(key(t),(int)S.size()); if(r.second) S.push_back(t); T[m].push_back(r.first->second); }
 int n=S.size(); vector<int> act; for(int m=0;m<NM;m++){ bool idn=true; for(int i=0;i<n&&idn;i++) idn=T[m][i]==i; if(!idn) act.push_back(m);} int A=act.size(); // moves that act on the component
 vector<vector<int>> Ti(A,vector<int>(n)); for(int j=0;j<A;j++) for(int i=0;i<n;i++) Ti[j][T[act[j]][i]]=i;
 fprintf(stderr,"%s %c%d states %d starts %zu acting moves %d\n",met.c_str(),kd,k,n,starts.size(),A);
 vector<vector<double>> R(Tm+1,vector<double>(A,0)); vector<double> tot(Tm+1,0); int diam=0;
 #pragma omp parallel for schedule(dynamic) if(kd!='K')
 for(int q=0;q<(int)starts.size();q++){ int s0=id.at(key(starts[q])); vector<int> d(n,-1); vector<float> u((size_t)n*A,0.f),v((size_t)n*A); vector<int> fr{s0}; d[s0]=0; int D=0;
  while(fr.size()){ D++; vector<int> nx; for(int x:fr) for(int j=0;j<A;j++){ int y=T[act[j]][x]; if(d[y]<0){d[y]=D;nx.push_back(y);} }
   for(int y:nx){ int ct=0; float*U=&u[(size_t)y*A]; for(int j=0;j<A;j++){ int p=Ti[j][y]; if(d[p]==D-1){ ct++; const float*V=&u[(size_t)p*A]; for(int z=0;z<A;z++) U[z]+=V[z]; U[j]+=1; } } for(int z=0;z<A;z++) U[z]/=ct; } fr=nx; }
  for(int y=0;y<n;y++) if(d[y]<0) abort();
  vector<vector<double>> r(Tm+1,vector<double>(A,0));
  for(int t=0;;t++){ for(int y=0;y<n;y++) for(int z=0;z<A;z++) r[t][z]=max(r[t][z],(double)u[(size_t)y*A+z]); if(t==Tm)break;
   for(int y=0;y<n;y++){ float*V=&v[(size_t)y*A]; fill(V,V+A,0.f); for(int j=0;j<A;j++){ const float*U=&u[(size_t)Ti[j][y]*A]; for(int z=0;z<A;z++) V[z]+=U[z]; } for(int z=0;z<A;z++) V[z]/=A; } swap(u,v); }
  #pragma omp critical
  { diam=max(diam,D-1); for(int t=0;t<=Tm;t++){ double x=0; for(int z=0;z<A;z++){ R[t][z]=max(R[t][z],r[t][z]); x+=r[t][z]; } tot[t]=max(tot[t],x+t);} } }
 f=fopen(a[5],"w"); for(int t=0;t<=Tm;t++){ vector<double> o(NM,0); for(int z=0;z<A;z++) o[act[z]]=R[t][z]+(double)t/A; for(double x:o) fprintf(f,"%.6f ",x*(1+1e-5)+1e-5); fprintf(f,"\n"); } fclose(f);
 printf("%s %c%d states %d starts %zu acting moves %d max diameter %d; worst single start cap by t:",met.c_str(),kd,k,n,starts.size(),A,diam); for(double x:tot) printf(" %.2f",x); puts(""); }
