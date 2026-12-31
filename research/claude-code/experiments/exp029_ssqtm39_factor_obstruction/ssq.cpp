// SSQTM (4x4x4, anchored frame): every canonical word of cost <= 6 having another canonical spelling of equal or lower cost with the same labelled action
// ("unsafe"), its minimal elements under complete-syllable factors, and the class-wise count  R - J  on the full corner group (3,674,160 states):
// R = words of odd cost <= D in the class, J = marked occurrences of a minimal unsafe factor.  R - J <= words that avoid all of them.
#include <bits/stdc++.h>
#include <parallel/algorithm>
#include <omp.h>
using namespace std; typedef uint64_t u64; typedef uint32_t u32;
struct V3{int x[3];};
static V3 rot(V3 p,int a,int k,int n){ for(;k--;){int b=(a+1)%3,c=(a+2)%3; int t=p.x[b]; p.x[b]=n-1-p.x[c]; p.x[c]=t;} return p; }
int F=72; // points: 24 wings (by position), 24 centres, 24 corner stickers
vector<array<int,3>> Wp,Cp; map<array<int,3>,int> iW,iC; map<array<int,4>,int> iK; vector<array<int,4>> Kp; // corner stickers: position + axis
typedef array<uint8_t,72> Pm;
struct Syl{Pm p; int cost,axis,e3;}; vector<Syl> S;
struct Rec{u64 h1,h2,w; u32 info;}; // w: 8 bits per syllable (index+1), info: cost | len<<8
int main(int argc,char**argv){
  int D=argc>1?atoi(argv[1]):37, KM=argc>2?atoi(argv[2]):6;
  for(int x=0;x<4;x++)for(int y=0;y<4;y++)for(int z=0;z<4;z++){ array<int,3>p{x,y,z}; int o=0; for(int v:p)o+=(v==0||v==3); if(o==2){iW[p]=Wp.size();Wp.push_back(p);} if(o==1){iC[p]=Cp.size();Cp.push_back(p);} if(o==3)for(int a=0;a<3;a++){iK[{x,y,z,a}]=Kp.size();Kp.push_back({x,y,z,a});} }
  assert(Wp.size()==24&&Cp.size()==24&&Kp.size()==24);
  for(int a=0;a<3;a++)for(int m=1;m<64;m++){ int e[4]={0,m&3,m>>2&3,m>>4&3}; Syl s; s.axis=a; s.e3=e[3]; s.cost=99; for(int c=0;c<4;c++){int t=0;for(int l=0;l<4;l++){int v=(e[l]+c)&3;t+=min(v,4-v);} s.cost=min(s.cost,t);}
    for(int i=0;i<24;i++){ V3 q=rot({{Wp[i][0],Wp[i][1],Wp[i][2]}},a,e[Wp[i][a]],4); s.p[i]=iW[{q.x[0],q.x[1],q.x[2]}]; q=rot({{Cp[i][0],Cp[i][1],Cp[i][2]}},a,e[Cp[i][a]],4); s.p[24+i]=24+iC[{q.x[0],q.x[1],q.x[2]}];
      int k=e[Kp[i][a]]; q=rot({{Kp[i][0],Kp[i][1],Kp[i][2]}},a,k,4); int ax=Kp[i][3]; if(k&1&&ax!=a) ax=3-a-ax; s.p[48+i]=48+iK[{q.x[0],q.x[1],q.x[2],ax}]; }
    S.push_back(s); }
  int nS=S.size(); { map<int,int> c; for(auto&s:S)c[s.cost]++; printf("syllables"); for(auto&x:c)printf(" %d:%d",x.first,x.second/3); printf("\n"); }
  mt19937_64 g(20261228); vector<array<u64,72>> z1(72),z2(72); for(auto&r:z1)for(auto&x:r)x=g(); for(auto&r:z2)for(auto&x:r)x=g();
  double t0=omp_get_wtime(); vector<vector<Rec>> loc(nS+1); 
  auto hsh=[&](const Pm&p,Rec&r){r.h1=r.h2=0;for(int i=0;i<72;i++){r.h1+=z1[i][p[i]];r.h2+=z2[i][p[i]];}};
  Pm I; for(int i=0;i<72;i++)I[i]=i; { Rec r; hsh(I,r); r.w=0;r.info=0; loc[nS].push_back(r);} 
  #pragma omp parallel for schedule(dynamic,1)
  for(int f=0;f<nS;f++){ auto&L=loc[f]; function<void(const Pm&,int,int,u64,int)> go=[&](const Pm&p,int ax,int c,u64 w,int len){ Rec r; hsh(p,r); r.w=w; r.info=c|len<<8; L.push_back(r);
      for(int s=0;s<nS;s++) if(S[s].axis!=ax&&c+S[s].cost<=KM){ Pm q; for(int i=0;i<72;i++)q[i]=S[s].p[p[i]]; go(q,S[s].axis,c+S[s].cost,w|(u64)(s+1)<<(8*len),len+1);} };
    if(S[f].cost<=KM) go(S[f].p,S[f].axis,S[f].cost,f+1,1); }
  size_t tot=0; for(auto&l:loc)tot+=l.size(); vector<Rec> A; A.reserve(tot); for(auto&l:loc){A.insert(A.end(),l.begin(),l.end()); vector<Rec>().swap(l);} 
  printf("words of cost <= %d: %zu  (%.1fs)\n",KM,A.size(),omp_get_wtime()-t0); fflush(stdout);
  __gnu_parallel::sort(A.begin(),A.end(),[](const Rec&a,const Rec&b){return a.h1!=b.h1?a.h1<b.h1:a.h2!=b.h2?a.h2<b.h2:(a.info&255)<(b.info&255);},__gnu_parallel::balanced_quicksort_tag());
  vector<pair<u64,u32>> U; map<int,long> dist,fresh;
  for(size_t i=0;i<A.size();){ size_t j=i; while(j<A.size()&&A[j].h1==A[i].h1&&A[j].h2==A[i].h2)j++; int m=A[i].info&255; size_t e=i; while(e<j&&(int)(A[e].info&255)==m)e++; fresh[m]++; set<int> cs; for(size_t k=i;k<j;k++)cs.insert(A[k].info&255); for(int c:cs)dist[c]++;
    if(e-i>=2) for(size_t k=i;k<e;k++)U.push_back({A[k].w,A[k].info}); for(size_t k=e;k<j;k++)U.push_back({A[k].w,A[k].info}); i=j; }
  for(auto&x:fresh)printf("cost %d first seen %ld, distinct within the cost %ld\n",x.first,x.second,dist[x.first]); vector<Rec>().swap(A);
  // minimal unsafe words
  sort(U.begin(),U.end(),[](auto&a,auto&b){return (a.second&255)<(b.second&255);}); unordered_set<u64> bad; vector<pair<u64,u32>> M; map<int,long> mc,uc;
  function<bool(u64,int)> has=[&](u64 w,int len)->bool{ if(len==0)return false; if(bad.count(w))return true; if(len==1)return false; return has(w>>8,len-1)||has(w&((1ULL<<8*(len-1))-1),len-1); };
  for(auto&u:U){ int len=u.second>>8; uc[u.second&255]++; bool b=has(u.first>>8,len-1)||has(u.first&((1ULL<<8*(len-1))-1),len-1); if(!b){M.push_back(u);mc[u.second&255]++;} bad.insert(u.first); }
  printf("unsafe:"); for(auto&x:uc)printf(" %d:%ld",x.first,x.second); printf("  minimal:"); for(auto&x:mc)printf(" %d:%ld",x.first,x.second); printf("  (%.1fs)\n",omp_get_wtime()-t0); fflush(stdout);
  // corner group: state = (which cubie sits in slot l, twist of slot l), slots 0..7 with slot 0 (0,0,0) fixed. A factor acts on slots, so it maps the arrangement index and the twist index separately.
  vector<array<int,3>> K; for(int i=0;i<8;i++)K.push_back({i>>2&1,i>>1&1,i&1}); auto fr=[&](int l,int t){ // t-th sticker axis of slot l in cyclic order starting with x
     int par=(K[l][0]+K[l][1]+K[l][2])&1; int f1[2][3]={{0,1,2},{0,2,1}}; return f1[par][t]; };
  auto cact=[&](const Pm&p){ array<uint8_t,16> r; for(int l=0;l<8;l++){ int i=iK[{K[l][0]*3,K[l][1]*3,K[l][2]*3,0}]; auto q=Kp[p[48+i]-48]; int s=(q[0]/3)<<2|(q[1]/3)<<1|(q[2]/3); int tw=0; while(fr(s,tw)!=q[3])tw++; r[l]=s; r[8+l]=tw; } return r; }; // slot l -> s, x-sticker goes to local index tw
  // consistency: a twist added on arrival is a constant per slot
  map<tuple<int,int,int,array<uint8_t,16>>,long> G; map<tuple<int,int,int,array<uint8_t,16>>,long> T; for(auto&s:S)T[{s.cost,s.axis,s.axis,cact(s.p)}]++;
  long ident=0; for(auto&u:M){ int len=u.second>>8; Pm p=I; int a0=-1,a1=-1; for(int k=0;k<len;k++){ auto&s=S[(u.first>>(8*k)&255)-1]; if(k==0)a0=s.axis; a1=s.axis; Pm q; for(int i=0;i<72;i++)q[i]=s.p[p[i]]; p=q; } auto c=cact(p); G[{(int)(u.second&255),a0,a1,c}]++; ident+=(c==cact(I)); }
  printf("groups by (cost, first axis, last axis, corner action): %zu factors with trivial corner action %ld\n",G.size(),ident); fflush(stdout);
  const int NP=5040,NT=729; vector<array<uint8_t,7>> perms; {array<uint8_t,7> q; iota(q.begin(),q.end(),1); do perms.push_back(q); while(next_permutation(q.begin(),q.end()));} map<array<uint8_t,7>,int> ip; for(int i=0;i<NP;i++)ip[perms[i]]=i;
  auto twv=[&](int t){array<int,7>v;int s=0;for(int i=0;i<6;i++){v[i]=t%3;t/=3;s+=v[i];}v[6]=(21-s)%3;return v;};
  auto twi=[&](const array<int,7>&v){int t=0;for(int i=5;i>=0;i--)t=3*t+v[i];return t;};
  struct Tr{int k,a,b;double m;vector<int> P,Tw;}; auto mk=[&](const map<tuple<int,int,int,array<uint8_t,16>>,long>&Q){ vector<Tr> v; for(auto&x:Q){ Tr t; array<uint8_t,16> c; tie(t.k,t.a,t.b,c)=x.first; t.m=x.second; assert(c[0]==0&&c[8]==0); t.P.resize(NP);t.Tw.resize(NT);
      for(int i=0;i<NP;i++){array<uint8_t,7>q; for(int l=1;l<8;l++)q[c[l]-1]=perms[i][l-1]; t.P[i]=ip[q];} for(int i=0;i<NT;i++){auto w=twv(i);array<int,7>r;for(int l=1;l<8;l++)r[c[l]-1]=(w[l-1]+c[8+l])%3;int s=0;for(int y:r)s+=y;assert(s%3==0);t.Tw[i]=twi(r);} v.push_back(t);} return v; };
  auto TS=mk(T),TG=mk(G); size_t N=(size_t)NP*NT; typedef vector<double> Vec; double sc=1/18.5; // scale per cost unit
  vector<array<Vec,3>> R(KM+1),J(KM+1); for(auto&x:R)for(auto&y:x)y.assign(N,0); for(auto&x:J)for(auto&y:x)y.assign(N,0); // index d mod (KM+1): words not ending on axis a
  int id0=ip[perms[0]]; for(int a=0;a<3;a++)R[0][a][(size_t)id0*NT]=1; Vec cr(N,0),cj(N,0); 
  auto push=[&](Vec&dst,const Vec&src,const Tr&t,double m){ for(int p=0;p<NP;p++){ const double*s=&src[(size_t)p*NT]; double*d=&dst[(size_t)t.P[p]*NT]; for(int w=0;w<NT;w++)d[t.Tw[w]]+=m*s[w]; } };
  for(int d=1;d<=D;d++){ array<Vec,3> E,H; 
    #pragma omp parallel for schedule(dynamic,1)
    for(int q=0;q<6;q++){ int b=q%3; Vec&X=q<3?E[b]:H[b]; X.assign(N,0); auto&src=q<3?R:J; for(auto&t:TS) if(t.b==b&&t.k<=d) push(X,src[(d-t.k)%(KM+1)][t.a],t,t.m*pow(sc,t.k)); if(q>=3) for(auto&t:TG) if(t.b==b&&t.k<=d) push(X,R[(d-t.k)%(KM+1)][t.a],t,t.m*pow(sc,t.k)); }
    #pragma omp parallel for schedule(static)
    for(size_t i=0;i<N;i++){ for(int a=0;a<3;a++){ R[d%(KM+1)][a][i]=E[(a+1)%3][i]+E[(a+2)%3][i]; J[d%(KM+1)][a][i]=H[(a+1)%3][i]+H[(a+2)%3][i]; } cr[i]=cr[i]*sc*(1)+0; cj[i]=cj[i]*sc; if((D-d)%2==0){cr[i]+=E[0][i]+E[1][i]+E[2][i]; cj[i]+=H[0][i]+H[1][i]+H[2][i];} }
  }
  if(getenv("DUMP")){ FILE*f=fopen(getenv("DUMP"),"wb"); fwrite(cr.data(),8,N,f); fwrite(cj.data(),8,N,f); fclose(f);} 
  // class population: odd positions per corner state = 24!/2 * 24!/(4!)^6
  long double f=1; for(int i=1;i<=24;i++)f*=i; long double pop=f/2*(f/powl(24,6)); long double un=powl(18.5L,D); double mr=1e300,ms=1e300; size_t ir=0,is=0; long double sr=0,sj=0; double worst=0;
  for(size_t i=0;i<N;i++){ sr+=cr[i]; sj+=cj[i]; if(cr[i]<mr){mr=cr[i];ir=i;} if(cr[i]-cj[i]<ms){ms=cr[i]-cj[i];is=i;} worst=max(worst,cj[i]/cr[i]); }
  printf("D %d: mean words/position %.6Lf, marked occurrences per word %.6Lf\n",D,sr*un/N/pop,sj/sr);
  printf("coldest class: words/position %.6Lf, marked/word there %.6f\n",mr*un/pop,cj[ir]/cr[ir]);
  printf("min over all 3,674,160 classes of (R-J)/population = %.6Lf ; largest J/R in any class %.6f   (%.1fs)\n",ms*un/pop,worst,omp_get_wtime()-t0);
}
