// Monte Carlo histograms of the contact counts (n_cw, n_dd, n_cc, n_wc) for uniform canonical words of cost <= D and for
// uniform physical states. STATISTICAL EVIDENCE ONLY; used to see how the best ratio behaves for weights of high degree.
// usage: sample_contacts sampler.bin D millions seed out.bin   (writes two uint64 arrays [25][13][25][49]: words, uniform)
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <cmath>
#include <immintrin.h>
#include <omp.h>
using namespace std; typedef uint64_t u64; typedef uint8_t u8;
struct Rng{u64 s[4]; static u64 rotl(u64 x,int k){return (x<<k)|(x>>(64-k));}
  Rng(u64 z){for(int i=0;i<4;i++){z+=0x9e3779b97f4a7c15ULL;u64 t=z;t=(t^(t>>30))*0xbf58476d1ce4e5b9ULL;t=(t^(t>>27))*0x94d049bb133111ebULL;s[i]=t^(t>>31);}}
  u64 next(){u64 r=rotl(s[1]*5,7)*9,t=s[1]<<17;s[2]^=s[0];s[3]^=s[1];s[1]^=s[2];s[0]^=s[3];s[2]^=t;s[3]=rotl(s[3],45);return r;}
  uint32_t below(uint32_t n){return ((next()>>32)*n)>>32;} double u(){return (next()>>11)*0x1.0p-53;}};
struct Mask{__m256i a,b;};
static Mask mk(const u8*ix){ u8 A[32],B[32]; for(int i=0;i<32;i++){ int j=i<24?ix[i]:i; bool same=(j>>4)==(i>>4); A[i]=same?(j&15):0x80; B[i]=same?0x80:(j&15);} Mask m; m.a=_mm256_loadu_si256((__m256i*)A); m.b=_mm256_loadu_si256((__m256i*)B); return m; }
static inline __m256i perm(__m256i v,const Mask&m){ return _mm256_or_si256(_mm256_shuffle_epi8(v,m.a),_mm256_shuffle_epi8(_mm256_permute2x128_si256(v,v,1),m.b)); }
// table lookup t[v[i]] for v[i] in 0..31
static inline __m256i look(__m256i t,__m256i v){ __m256i lo=_mm256_permute2x128_si256(t,t,0x00),hi=_mm256_permute2x128_si256(t,t,0x11); __m256i big=_mm256_cmpgt_epi8(v,_mm256_set1_epi8(15)); __m256i x=_mm256_and_si256(v,_mm256_set1_epi8(15)); return _mm256_blendv_epi8(_mm256_shuffle_epi8(lo,x),_mm256_shuffle_epi8(hi,x),big); }
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"rb"); vector<u8> buf(20000); size_t n=fread(buf.data(),1,buf.size(),f); fclose(f); (void)n; u8*p=buf.data();
  int D=atoi(argv[2]); u64 N=(u64)(atof(argv[3])*1e6); u64 seed=strtoull(argv[4],0,10);
  static Mask M[3][63][3]; for(int a=0;a<3;a++)for(int s=0;s<63;s++)for(int z=0;z<3;z++){M[a][s][z]=mk(p);p+=24;}
  const int off[4]={0,0,9,36},cnt[4]={0,9,27,27};
  u8 cw[24][2],dd[12][2],cc[24][2],w1[24][2],w2[24][2]; memcpy(cw,p,48);p+=48;memcpy(dd,p,24);p+=24;memcpy(cc,p,48);p+=48;memcpy(w1,p,48);p+=48;memcpy(w2,p,48);p+=48;
  u8 pk[32]={0},pw[32]={0},c1[32]={0},c2[32]={0},face[32]={0},cub[32]={0},tw[32]={0}; for(u8*q:{pk,pw,c1,c2,face,cub,tw}){memcpy(q,p,24);p+=24;}
  // ring successor of the centre slots
  u8 nx[24]; { bool ad[24][24]={}; for(auto&c:cc) ad[c[0]][c[1]]=ad[c[1]][c[0]]=true; vector<int> done(24,0); for(int s=0;s<24;s++) if(!done[s]){ int prev=-1,x=s; do{ done[x]=1; int y=-1; for(int t=0;t<24;t++) if(ad[x][t]&&t!=prev){y=t;break;} nx[x]=y; prev=x; x=y; }while(x!=s); } }
  u8 a1[24],a2[24]; for(auto&c:w1)a1[c[0]]=c[1]; for(auto&c:w2)a2[c[0]]=c[1];
  Mask mk_=mk(pk),mw=mk(pw),mn=mk(nx),m1=mk(a1),m2=mk(a2);
  auto ld=[](const u8*q){return _mm256_loadu_si256((const __m256i*)q);}; __m256i tk=ld(pk),tw_=ld(pw),tc1=ld(c1),tc2=ld(c2);
  u8 id[32]; for(int i=0;i<32;i++)id[i]=i; u8 col[32]={0}; for(int i=0;i<24;i++)col[i]=face[i];
  vector<double> R(D+1); for(int r=0;r<=D;r++){R[r]=1;for(int c=1;c<=3&&c<=r;c++)R[r]+=2.0*cnt[c]*R[r-c];}
  const size_t H=25*13*25*49; vector<u64> hw(H,0),hu(H,0); double t0=omp_get_wtime(); int base[8]; for(int q=0;q<8;q++) for(int i=23;i>=0;i--) if(cub[i]==q) base[q]=i;
  #pragma omp parallel
  { Rng g(seed*1000+omp_get_thread_num()); vector<u64> lw(H,0),lu(H,0);
    auto rec=[&](__m256i Wv,__m256i Cv,__m256i Kv,vector<u64>&h){
      const unsigned m24=0xffffff;
      int a=__builtin_popcount(_mm256_movemask_epi8(_mm256_cmpeq_epi8(perm(Kv,mk_),look(tk,Wv)))&m24);
      int b=__builtin_popcount(_mm256_movemask_epi8(_mm256_cmpeq_epi8(perm(Wv,mw),look(tw_,Wv)))&m24)/2;
      int c=__builtin_popcount(_mm256_movemask_epi8(_mm256_cmpeq_epi8(perm(Cv,mn),Cv))&m24);
      int d=__builtin_popcount(_mm256_movemask_epi8(_mm256_cmpeq_epi8(perm(Cv,m1),look(tc1,Wv)))&m24)+__builtin_popcount(_mm256_movemask_epi8(_mm256_cmpeq_epi8(perm(Cv,m2),look(tc2,Wv)))&m24);
      h[((a*13+b)*25+c)*49+d]++; };
    #pragma omp for schedule(static)
    for(u64 it=0;it<N;it++){
      __m256i Wv=ld(id),Kv=ld(id),Cv=ld(col); int r=D,last=3;
      for(;;){ double x=g.u(); int c=0; 
        if(last==3){ double tot=1; for(int k=1;k<=3&&k<=r;k++)tot+=3.0*cnt[k]*R[r-k]; x*=tot; x-=1; if(x<0)break; for(c=1;c<3&&c<r;c++){double w=3.0*cnt[c]*R[r-c]; if(x<w)break; x-=w;} last=g.below(3); }
        else { if(r==0)break; x*=R[r]; x-=1; if(x<0)break; for(c=1;c<3&&c<r;c++){double w=2.0*cnt[c]*R[r-c]; if(x<w)break; x-=w;} last=(last+1+(g.next()>>63))%3; }
        const Mask*q=M[last][off[c]+g.below(cnt[c])]; Wv=perm(Wv,q[0]);Cv=perm(Cv,q[1]);Kv=perm(Kv,q[2]); r-=c; }
      rec(Wv,Cv,Kv,lw);
      // uniform state
      alignas(32) u8 X[32],Y[32],Z[32]; memcpy(X,id,32);memcpy(Y,col,32);memcpy(Z,id,32);
      for(int i=23;i>0;i--){int j=g.below(i+1);swap(X[i],X[j]);} for(int i=23;i>0;i--){int j=g.below(i+1);swap(Y[i],Y[j]);}
      int s[8]; for(int i=0;i<8;i++)s[i]=i; for(int i=7;i>1;i--){int j=1+g.below(i);swap(s[i],s[j]);}   // cubie slot 0 keeps cubie 0
      int o[8],t=0; o[0]=0; for(int i=1;i<7;i++){o[i]=g.below(3);t+=o[i];} o[7]=(3-t%3)%3;
      for(int i=0;i<8;i++){ int slot=base[i],pc=base[s[i]]; for(int k=0;k<o[i];k++)pc=tw[pc]; for(int k=0;k<3;k++){Z[slot]=pc;slot=tw[slot];pc=tw[pc];} }
      rec(_mm256_load_si256((__m256i*)X),_mm256_load_si256((__m256i*)Y),_mm256_load_si256((__m256i*)Z),lu);
    }
    #pragma omp critical
    for(size_t i=0;i<H;i++){hw[i]+=lw[i];hu[i]+=lu[i];}
  }
  f=fopen(argv[5],"wb"); fwrite(hw.data(),8,H,f); fwrite(hu.data(),8,H,f); fclose(f); printf("%llu samples each, %.1fs\n",(unsigned long long)N,omp_get_wtime()-t0);
}
