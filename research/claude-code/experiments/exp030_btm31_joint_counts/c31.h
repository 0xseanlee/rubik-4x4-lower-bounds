// Common tools for BTM words of cost <= 30 conditioned on the corner state.
// Conventions as in ti.cpp: x[i] = slot of piece i, a syllable maps slot -> slot, words act left to right.
#pragma once
#include <bits/stdc++.h>
#include <omp.h>
#include <immintrin.h>
using namespace std; typedef double D; typedef uint32_t u32;
static const int NQ=3674160;
struct Syl{int a,c,r;alignas(32) uint8_t w[32],k[32];uint8_t cs[24];};
static vector<Syl> S; static vector<int> byc[3][4], bycr[3][4][4]; static int ncr[4][4];
struct RNG{ // xoshiro256+
 uint64_t s[4]; static uint64_t sm(uint64_t&x){uint64_t z=(x+=0x9e3779b97f4a7c15ULL);z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;z=(z^(z>>27))*0x94d049bb133111ebULL;return z^(z>>31);}
 RNG(uint64_t seed=1){for(int i=0;i<4;i++)s[i]=sm(seed);} static uint64_t rl(uint64_t x,int k){return(x<<k)|(x>>(64-k));}
 uint64_t next(){uint64_t r=s[0]+s[3],t=s[1]<<17;s[2]^=s[0];s[3]^=s[1];s[1]^=s[2];s[0]^=s[3];s[2]^=t;s[3]=rl(s[3],45);return r;}
 D u(){return (next()>>11)*0x1.0p-53;} int n(int m){return (int)(((unsigned __int128)next()*(uint64_t)m)>>64);} };
static vector<u32> RT[3][4]; // RT[a][r][h] = h * (layer-3 turn r about axis a)
static vector<array<uint8_t,8>> CS; // sticker slots of the 7 free cubies' reference stickers, per state
static int prank(const uint8_t*p){int r=0;for(int i=0;i<7;i++){int c=0;for(int j=i+1;j<7;j++)c+=p[j]<p[i];r=r*(7-i)+c;}return r;}
static u32 enc(const array<uint8_t,8>&x){uint8_t p[7];int o=0;for(int j=0;j<7;j++)p[j]=x[j]/3-1;for(int j=0;j<6;j++)o=o*3+x[j]%3;return prank(p)*729u+o;}
static void loadsyl(const char*fn="syl.bin"){ ifstream g(fn,ios::binary); vector<int> a(189*74); g.read((char*)a.data(),a.size()*4); if(!g){puts("no syl.bin");exit(1);} 
 for(int i=0;i<189;i++){Syl s;s.a=a[i*74];s.c=a[i*74+1];memset(s.w,0,32);memset(s.k,0,32);for(int j=0;j<24;j++){s.w[j]=a[i*74+2+j];s.k[j]=a[i*74+26+j];s.cs[j]=a[i*74+50+j];}s.r=-1;S.push_back(s);} }
static void corners(){ // find r of each syllable by comparing corner-sticker action with powers of the axis' layer-3 quarter turn
 array<uint8_t,24> q[3][4]; for(int a=0;a<3;a++){ for(int j=0;j<24;j++)q[a][0][j]=j; int f=-1; for(size_t i=0;i<S.size();i++)if(S[i].a==a){ // syllable t=(0,0,1): identified as index order Ts: first non-zero tuple (0,0,1)
     f=i;break;} for(int j=0;j<24;j++)q[a][1][j]=S[f].cs[j]; for(int r=2;r<4;r++)for(int j=0;j<24;j++)q[a][r][j]=S[f].cs[q[a][r-1][j]]; }
 for(auto&s:S){for(int r=0;r<4;r++)if(!memcmp(s.cs,q[s.a][r].data(),24))s.r=r;if(s.r<0){puts("bad r");exit(1);}}
 for(size_t i=0;i<S.size();i++){byc[S[i].a][S[i].c].push_back(i);bycr[S[i].a][S[i].c][S[i].r].push_back(i);} for(int c=1;c<4;c++)for(int r=0;r<4;r++){ncr[c][r]=bycr[0][c][r].size();for(int a=1;a<3;a++)if((int)bycr[a][c][r].size()!=ncr[c][r]){puts("axis asym");exit(1);}}
 CS.assign(NQ,{}); vector<char> seen(NQ,0); vector<u32> Q; Q.reserve(NQ); array<uint8_t,8> e{}; for(int j=0;j<7;j++)e[j]=3*(j+1); u32 h=enc(e); CS[h]=e;seen[h]=1;Q.push_back(h);
 for(int a=0;a<3;a++)for(int r=0;r<4;r++)RT[a][r].assign(NQ,0);
 for(size_t i=0;i<Q.size();i++){u32 v=Q[i];for(int a=0;a<3;a++)for(int r=0;r<4;r++){array<uint8_t,8> y=CS[v];for(int j=0;j<7;j++)y[j]=q[a][r][y[j]];u32 w=enc(y);RT[a][r][v]=w;if(!seen[w]){seen[w]=1;CS[w]=y;Q.push_back(w);}}}
 if(Q.size()!=NQ){printf("states %zu\n",Q.size());exit(1);} }
static u32 E0(){array<uint8_t,8> e{};for(int j=0;j<7;j++)e[j]=3*(j+1);return enc(e);}
static const D LAM=38.0; static vector<vector<float>> FF; // FF[c][h*3+a] = (#words of cost exactly c, last axis a, product h)/LAM^c
static vector<D> TOT; // number of words of cost <= DD per corner state
static void dp(int DD,bool keep){ vector<vector<D>> F(4); // ring buffer of doubles
 vector<vector<D>> G(4); for(int i=0;i<4;i++){F[i].assign(3*(size_t)NQ,0);G[i].assign(3*(size_t)NQ,0);} u32 e=E0(); for(int a=0;a<3;a++)G[0][3*(size_t)e+a]=1; TOT.assign(NQ,0);TOT[e]=1; if(keep){FF.assign(DD+1,{});FF[0].assign(3*(size_t)NQ,0);} D sc=1;
 for(int c=1;c<=DD;c++){ auto&f=F[c&3];auto&g=G[c&3]; sc/=LAM; if(keep)FF[c].resize(3*(size_t)NQ);
  #pragma omp parallel for schedule(static)
  for(int h=0;h<NQ;h++){ D v[3]; for(int a=0;a<3;a++){D t=0; for(int k=1;k<=min(3,c);k++){const D*gg=G[(c-k)&3].data(); for(int r=0;r<4;r++)if(ncr[k][r])t+=ncr[k][r]*gg[3*(size_t)RT[a][(4-r)&3][h]+a];} v[a]=t;} D s=v[0]+v[1]+v[2]; for(int a=0;a<3;a++){f[3*(size_t)h+a]=v[a];} TOT[h]+=s; if(keep)for(int a=0;a<3;a++)FF[c][3*(size_t)h+a]=v[a]*sc; }
  #pragma omp parallel for schedule(static)
  for(int h=0;h<NQ;h++){D*v=&f[3*(size_t)h];D s=v[0]+v[1]+v[2];for(int a=0;a<3;a++)g[3*(size_t)h+a]=s-v[a];} } }
// sample a word of cost exactly c with product h, last axis != fl (3: free); appended in order. returns false if none
static bool sampw(RNG&r,u32 h,int c,int fl,vector<uint8_t>&out,u32 e){ uint8_t tmp[40];int m=0; int f=fl; while(c>0){ const float*v=&FF[c][3*(size_t)h]; D p[3],t=0; for(int a=0;a<3;a++){p[a]=(a==f)?0:v[a];t+=p[a];} if(!(t>0))return false; D x=r.u()*t; int a=0; while(a<2&&x>=p[a]){x-=p[a];a++;} if(p[a]<=0){a=(p[0]>0)?0:(p[1]>0?1:2);} 
   D w[4][4];D tt=0; D lam=1; for(int k=1;k<=min(3,c);k++){lam/=LAM;for(int q=0;q<4;q++){w[k][q]=0;if(!ncr[k][q])continue;u32 hh=RT[a][(4-q)&3][h];D g; if(c==k)g=(hh==e)?1:0; else {const float*vv=&FF[c-k][3*(size_t)hh];g=(D)vv[(a+1)%3]+vv[(a+2)%3];} w[k][q]=ncr[k][q]*g*lam;tt+=w[k][q];}}
   if(!(tt>0))return false; x=r.u()*tt; int bk=0,bq=0; for(int k=1;k<=min(3,c)&&!bk;k++)for(int q=0;q<4;q++){if(!ncr[k][q])continue;if(x<w[k][q]){bk=k;bq=q;break;}x-=w[k][q];} if(!bk){for(int k=1;k<=min(3,c)&&!bk;k++)for(int q=0;q<4;q++)if(ncr[k][q]&&w[k][q]>0){bk=k;bq=q;break;}}
   tmp[m++]=bycr[a][bk][bq][r.n(ncr[bk][bq])]; h=RT[a][(4-bq)&3][h]; c-=bk; f=a; }
 while(m--)out.push_back(tmp[m]); return true; }
struct Pos{alignas(32) uint8_t W[32],C[32];};
static inline void ident(Pos&p){for(int i=0;i<32;i++)p.W[i]=p.C[i]=i<24?i:0;}
static inline void evalw(const uint8_t*v,int n,Pos&p){ __m256i a,b; alignas(32) uint8_t id[32]; for(int i=0;i<32;i++)id[i]=i<24?i:0; a=b=_mm256_load_si256((__m256i*)id); for(int i=0;i<n;i++){const Syl&s=S[v[i]]; a=_mm256_permutexvar_epi8(a,_mm256_load_si256((__m256i*)s.w)); b=_mm256_permutexvar_epi8(b,_mm256_load_si256((__m256i*)s.k));} _mm256_store_si256((__m256i*)p.W,a);_mm256_store_si256((__m256i*)p.C,b); }
static u32 cornerof(const uint8_t*v,int n,u32 h){for(int i=0;i<n;i++)h=RT[S[v[i]].a][S[v[i]].r][h];return h;}
