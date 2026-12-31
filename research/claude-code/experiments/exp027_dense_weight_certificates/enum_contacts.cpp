// Exhaustive check: enumerate every canonical word of cost <= D (OBTM, one corner fixed), build the full state and histogram the
// five contact counts. Output lines "n_cw n_dd n_cc n_wc1 n_wc2 count".  usage: enum_contacts sampler.bin D
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <map>
#include <omp.h>
using namespace std; typedef uint64_t u64; typedef uint8_t u8;
static u8 P[3][63][3][24],cw[24][2],dd[12][2],cc[24][2],w1[24][2],w2[24][2],pk[24],pw[24],c1[24],c2[24],face[24]; static int D; static const int off[4]={0,0,9,36},cnt[4]={0,9,27,27};
struct St{u8 w[24],c[24],k[24];};
static inline void app(const St&a,int ax,int s,St&b){ const u8*A=P[ax][s][0],*B=P[ax][s][1],*C=P[ax][s][2]; for(int i=0;i<24;i++){b.w[i]=a.w[A[i]];b.c[i]=a.c[B[i]];b.k[i]=a.k[C[i]];} }
static inline u64 key(const St&x){ int n[5]={0,0,0,0,0}; for(auto&t:cw)n[0]+=x.k[t[1]]==pk[x.w[t[0]]]; for(auto&t:dd)n[1]+=x.w[t[1]]==pw[x.w[t[0]]]; for(auto&t:cc)n[2]+=x.c[t[0]]==x.c[t[1]];
  for(auto&t:w1)n[3]+=x.c[t[1]]==c1[x.w[t[0]]]; for(auto&t:w2)n[4]+=x.c[t[1]]==c2[x.w[t[0]]]; return (((n[0]*13+n[1])*25+n[2])*25+n[3])*25+n[4]; }
static void rec(const St&x,int cost,int last,vector<u64>&h){ h[key(x)]++; St y; for(int a=0;a<3;a++) if(a!=last) for(int c=1;c<=3&&cost+c<=D;c++) for(int s=0;s<cnt[c];s++){ app(x,a,off[c]+s,y); rec(y,cost+c,a,h);} }
int main(int argc,char**argv){ FILE*f=fopen(argv[1],"rb"); size_t z=fread(P,1,sizeof P,f); for(auto*q:{&cw[0][0]})z+=fread(q,1,48,f); z+=fread(dd,1,24,f);z+=fread(cc,1,48,f);z+=fread(w1,1,48,f);z+=fread(w2,1,48,f); z+=fread(pk,1,24,f);z+=fread(pw,1,24,f);z+=fread(c1,1,24,f);z+=fread(c2,1,24,f);z+=fread(face,1,24,f); fclose(f); D=atoi(argv[2]);
  St s; for(int i=0;i<24;i++){s.w[i]=i;s.k[i]=i;s.c[i]=face[i];} const size_t H=25*13*25*25*25; vector<u64> h(H,0); h[key(s)]++;
  struct Job{int a,c,s;}; vector<Job> J; for(int a=0;a<3;a++)for(int c=1;c<=3&&c<=D;c++)for(int i=0;i<cnt[c];i++)J.push_back({a,c,i});
  #pragma omp parallel
  { vector<u64> l(H,0);
    #pragma omp for schedule(dynamic,1)
    for(size_t j=0;j<J.size();j++){ St y; app(s,J[j].a,off[J[j].c]+J[j].s,y); rec(y,J[j].c,J[j].a,l); }
    #pragma omp critical
    for(size_t i=0;i<H;i++)h[i]+=l[i]; }
  for(size_t i=0;i<H;i++) if(h[i]) printf("%zu %zu %zu %zu %zu %llu\n",i/25/25/25/13,i/25/25/25%13,i/25/25%25,i/25%25,i%25,(unsigned long long)h[i]); }
