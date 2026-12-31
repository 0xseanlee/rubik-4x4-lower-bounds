// Exact word counts for sets of k contacts (OBTM, block twists, budget D).
//
// State: a k-tuple of pair configurations (types given on the command line), modulo the 8 rotations that keep the
// z axis and modulo permutations of equal types. phi = indicator that every pair is in its final set.
//   Tot(s) = #{canonical words w of cost <= D : s.w is final}.
// Recursion (cost j, first syllable on the z axis; T_i = sum over the three non-trivial twists of interface i):
//   Y_j = T2 W_j,  U_j = W_j + Y_{j-1},  V_j = Y_{j-1} + (T1 + T3) U_{j-1} + T1 T3 U_{j-2},  W_j = V_j(rx) + V_j(ry),
//   W_0 = U_0 = phi;  Tot = phi + sum_j (V_j + W_j).
// Every stored function must be invariant under the rotations that keep the z axis as a line. Those that reverse the axis
// exchange interfaces 1 and 3, so partial products such as T1 W are not allowed as stored functions (an earlier version
// stored them and gave wrong values for two or more contacts; brute_words.py found it).
// All arithmetic is exact modulo three primes below 2^60; combine.py applies the Chinese remainder theorem.
// Output: per prime, the sum of Tot over ordered start tuples (also the partial sums for budgets 3..7, which check_enum.py
// compares with an exhaustive enumeration of the words); the same sum for each query group; and the uniform value
// (exact fractions per connected component of the state graph).
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <omp.h>
using namespace std; typedef uint64_t u64; typedef uint32_t u32; typedef __int128 i128;
struct Type{int n; vector<vector<int>> g; vector<int> st,fi;};   // g: 0..8 twists, 9..16 stabiliser, 17 rx, 18 ry
static const char*names[5]={"cw","dd","cc","wc1","wc2"};
static const u64 PR[3]={1152921504606846883ULL,1152921504606846869ULL,1152921504606846803ULL}; // below 2^60, checked by combine.py
int main(int argc,char**argv){
  if(argc<4){fprintf(stderr,"usage: kdp types.bin D type... [@queries]\n");return 1;}
  FILE*f=fopen(argv[1],"rb"); int nt; if(fread(&nt,4,1,f)!=1)return 1; vector<Type>T(nt);
  for(auto&t:T){ if(fread(&t.n,4,1,f)!=1)return 1; t.g.assign(19,vector<int>(t.n)); for(auto&v:t.g) if((int)fread(v.data(),4,t.n,f)!=t.n)return 1;
    t.st.resize(t.n);t.fi.resize(t.n); if((int)fread(t.st.data(),4,t.n,f)!=t.n||(int)fread(t.fi.data(),4,t.n,f)!=t.n)return 1; }
  fclose(f);
  int D=atoi(argv[2]); vector<int>ty; const char*qf=0;
  for(int i=3;i<argc;i++){ if(argv[i][0]=='@'){qf=argv[i]+1;continue;} int k=-1; for(int j=0;j<5;j++) if(!strcmp(argv[i],names[j]))k=j; if(k<0){fprintf(stderr,"type?\n");return 1;} ty.push_back(k);}
  sort(ty.begin(),ty.end()); int k=ty.size(); vector<u64>mul(k+1,1); for(int i=k-1;i>=0;i--) mul[i]=mul[i+1]*T[ty[i]].n; u64 raw=mul[0];
  // permutations of equal types
  vector<vector<int>> pm; {vector<int>p(k); for(int i=0;i<k;i++)p[i]=i; do{bool ok=true;for(int i=0;i<k;i++) if(ty[p[i]]!=ty[i])ok=false; if(ok)pm.push_back(p);}while(next_permutation(p.begin(),p.end()));}
  int mult=pm.size();
  auto dec=[&](u64 r,int*c){for(int i=0;i<k;i++){c[i]=r/mul[i+1]; r%=mul[i+1];}};
  auto enc=[&](const int*c){u64 r=0;for(int i=0;i<k;i++) r+=mul[i+1]*c[i]; return r;};
  double t0=omp_get_wtime();
  vector<u32> id(raw,0xffffffffu); vector<u64> rep; vector<u32> osz;
  // orbit enumeration: representative = smallest raw index
  {
    int nth=omp_get_max_threads(); vector<vector<u64>> loc(nth); vector<vector<u32>> los(nth);
    #pragma omp parallel
    { int th=omp_get_thread_num(); vector<u64>&L=loc[th]; vector<u32>&S=los[th];
      #pragma omp for schedule(static)
      for(u64 r=0;r<raw;r++){ int c[8],d[8]; dec(r,c); bool dup=false; for(int i=0;i<k;i++)for(int j=i+1;j<k;j++) if(ty[i]==ty[j]&&c[i]==c[j])dup=true; if(dup)continue;
        bool mn=true; int cnt=0; u64 im[256]; int m=0;
        for(int g=9;g<17&&mn;g++){ int e[8]; for(int i=0;i<k;i++) e[i]=T[ty[i]].g[g][c[i]]; for(auto&p:pm){ for(int i=0;i<k;i++) d[i]=e[p[i]]; u64 q=enc(d); if(q<r){mn=false;break;} im[m++]=q; } }
        if(!mn)continue; sort(im,im+m); cnt=unique(im,im+m)-im; L.push_back(r); S.push_back(cnt); }
    }
    for(int t=0;t<nth;t++){ rep.insert(rep.end(),loc[t].begin(),loc[t].end()); osz.insert(osz.end(),los[t].begin(),los[t].end()); }
  }
  u64 n=rep.size();
  #pragma omp parallel for schedule(static)
  for(u64 o=0;o<n;o++){ int c[8],d[8]; dec(rep[o],c); for(int g=9;g<17;g++){ int e[8]; for(int i=0;i<k;i++) e[i]=T[ty[i]].g[g][c[i]]; for(auto&p:pm){ for(int i=0;i<k;i++) d[i]=e[p[i]]; id[enc(d)]=o; } } }
  // neighbour tables: 0-8 single twists (T1: 0-2, T2: 3-5, T3: 6-8), 9 rx, 10 ry, 11-19 the products T1^a T3^b
  vector<vector<u32>> nb(20,vector<u32>(n));
  #pragma omp parallel for schedule(static)
  for(u64 o=0;o<n;o++){ int c[8],d[8]; dec(rep[o],c);
    for(int g=0;g<20;g++){ for(int i=0;i<k;i++){ auto&G=T[ty[i]].g; d[i]= g<9?G[g][c[i]] : g<11?G[g+8][c[i]] : G[6+(g-11)%3][G[(g-11)/3][c[i]]]; } nb[g][o]=id[enc(d)]; } }
  // start/final flags per orbit (sets are rotation invariant)
  vector<uint8_t> S(n),F(n); u64 cs=0,cf=0;
  for(u64 o=0;o<n;o++){ int c[8]; dec(rep[o],c); int a=1,b=1; for(int i=0;i<k;i++){a&=T[ty[i]].st[c[i]]; b&=T[ty[i]].fi[c[i]];} S[o]=a;F[o]=b; cs+=a?osz[o]:0; cf+=b?osz[o]:0; }
  // components
  vector<u32> comp(n,0xffffffffu); vector<u32> stk; vector<u64> csz,csS,csF; 
  for(u64 o=0;o<n;o++) if(comp[o]==0xffffffffu){ u32 q=csz.size(); csz.push_back(0);csS.push_back(0);csF.push_back(0); comp[o]=q; stk.push_back(o);
    while(!stk.empty()){ u32 v=stk.back(); stk.pop_back(); csz[q]+=osz[v]; if(S[v])csS[q]+=osz[v]; if(F[v])csF[q]+=osz[v]; for(int g=0;g<11;g++){u32 w=nb[g][v]; if(comp[w]==0xffffffffu){comp[w]=q;stk.push_back(w);} } } }
  printf("types"); for(int t:ty)printf(" %s",names[t]); printf(" D %d mult %d raw %llu orbits %llu start %llu final %llu setup %.1fs\n",D,mult,(unsigned long long)raw,(unsigned long long)n,(unsigned long long)cs,(unsigned long long)cf,omp_get_wtime()-t0);
  printf("uniform"); for(size_t q=0;q<csz.size();q++) if(csS[q]&&csF[q]) printf(" %llu*%llu/%llu",(unsigned long long)csS[q],(unsigned long long)csF[q],(unsigned long long)csz[q]); printf("\n");
  // queries
  vector<string> qn; vector<vector<u64>> qv; if(qf){ FILE*h=fopen(qf,"r"); char nm[64]; int m; while(fscanf(h,"%63s %d",nm,&m)==2){ qn.push_back(nm); qv.push_back({}); for(int i=0;i<m;i++){ int c[8]; for(int j=0;j<k;j++) if(fscanf(h,"%d",&c[j])!=1)return 1; qv.back().push_back(enc(c)); } } fclose(h); }
  vector<u32>().swap(comp);
  for(int pi=0;pi<3;pi++){ const u64 P=PR[pi]; const u64 C=(1ULL<<60)-P; const u64 M60=(1ULL<<60)-1;
    auto red=[&](u64 x){ x=(x&M60)+(x>>60)*C; return x>=P?x-P:x; };
    vector<u64> W(n),U1(n),U2(n,0),Y(n),V(n),Tot(n);          // W_{j-1}, U_{j-1}, U_{j-2}
    #pragma omp parallel for
    for(u64 o=0;o<n;o++){ W[o]=U1[o]=Tot[o]=F[o]; }
    for(int j=1;j<=D;j++){
      #pragma omp parallel for schedule(static)
      for(u64 o=0;o<n;o++){
        u64 y=red(W[nb[3][o]]+W[nb[4][o]]+W[nb[5][o]]); Y[o]=y;
        u64 v=red(y+U1[nb[0][o]]+U1[nb[1][o]]+U1[nb[2][o]]+U1[nb[6][o]]+U1[nb[7][o]]+U1[nb[8][o]]);
        if(j>1){ u64 w=0; for(int g=11;g<20;g++) w+=U2[nb[g][o]]; v=red(v+red(w)); }
        V[o]=v; }
      U2.swap(U1);
      #pragma omp parallel for schedule(static)
      for(u64 o=0;o<n;o++){ u64 a=red(V[nb[9][o]]+V[nb[10][o]]); W[o]=a; U1[o]=red(a+Y[o]); Tot[o]=red(Tot[o]+V[o]+a); }
      if(j>=3&&j<=7&&j<D){ u64 q=0; for(u64 o=0;o<n;o++) if(S[o]) q=(u64)(((i128)Tot[o]*osz[o]+q)%P); printf("partial %d mod %llu %llu\n",j,(unsigned long long)P,(unsigned long long)q); }
    }
    u64 sum=0; for(u64 o=0;o<n;o++) if(S[o]) sum=(u64)(((i128)Tot[o]*osz[o]+sum)%P);
    printf("mod %llu %llu\n",(unsigned long long)P,(unsigned long long)sum);
    for(size_t q=0;q<qn.size();q++){ u64 s=0; for(u64 r:qv[q]) s=red(s+Tot[id[r]]); printf("query %s mod %llu %llu\n",qn[q].c_str(),(unsigned long long)P,(unsigned long long)s); }
    fflush(stdout);
  }
  printf("time %.1fs\n",omp_get_wtime()-t0);
}
