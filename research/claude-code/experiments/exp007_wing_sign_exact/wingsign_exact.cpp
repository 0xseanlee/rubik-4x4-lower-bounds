// CLAUDE_EXP_007: exact corner x wing-sign census for alternating syllable words.
//
// State: (anchored corner configuration u, wing-permutation sign s).
// For every state and budget d, computes the exact number B_d(u,s) of
// alternating-axis syllable words of weight <= d that end at (u,s), and
// B_d(u) = B_d(u,0) + B_d(u,1).  Unsigned 192-bit integers, no floating point.
//
// Written independently of experiments/census.cpp and of exp001 margins.cpp:
//  * corners are 24 stickers (corner xyz bits, normal axis) moved by an explicit
//    coordinate rotation; configurations are numbered in BFS discovery order
//    through a hash map (no permutation-rank formula);
//  * the per-axis residue table is recomputed from layer exponent vectors and is
//    split by corner power a and wing sign (b+c) mod 2;
//  * arithmetic is full-width base 2^64 with unsigned __int128 accumulation.
//
// Usage: wingsign_exact METRIC DMIN DMAX [dumpdir]
//   METRIC in {OBTM, BTM}.  Prints statistics for DMIN <= d <= DMAX.
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;
typedef unsigned __int128 u128;

struct U192 { uint64_t w[3]; };
static inline bool lt(const U192& a, const U192& b){
  for(int i=2;i>=0;i--) if(a.w[i]!=b.w[i]) return a.w[i]<b.w[i];
  return false; }
static inline U192 add(const U192& a, const U192& b){
  U192 r; u128 c=0;
  for(int i=0;i<3;i++){ c+= (u128)a.w[i]+b.w[i]; r.w[i]=(uint64_t)c; c>>=64; }
  if(c) { fprintf(stderr,"overflow add\n"); abort(); }
  return r; }
static inline U192 sub(const U192& a, const U192& b){ // requires a>=b
  U192 r; uint64_t br=0;
  for(int i=0;i<3;i++){ u128 t=(u128)a.w[i]-b.w[i]-br; r.w[i]=(uint64_t)t; br=(a.w[i]<(u128)b.w[i]+br); }
  if(br){ fprintf(stderr,"underflow sub\n"); abort(); }
  return r; }
static string dec(U192 v){
  // repeated division by 10^19
  const uint64_t P=10000000000000000000ULL; vector<uint64_t> parts;
  while(v.w[0]||v.w[1]||v.w[2]){ u128 rem=0;
    for(int i=2;i>=0;i--){ u128 cur=(rem<<64)|v.w[i]; v.w[i]=(uint64_t)(cur/P); rem=cur%P; }
    parts.push_back((uint64_t)rem); }
  if(parts.empty()) return "0";
  string s=to_string(parts.back()); char buf[32];
  for(int i=(int)parts.size()-2;i>=0;i--){ snprintf(buf,32,"%019llu",(unsigned long long)parts[i]); s+=buf; }
  return s; }
static U192 mulsmall(U192 a, uint64_t m){ U192 r; u128 c=0;
  for(int i=0;i<3;i++){ c+=(u128)a.w[i]*m; r.w[i]=(uint64_t)c; c>>=64; }
  if(c){ fprintf(stderr,"overflow mul\n"); abort(); } return r; }
static U192 divsmall(U192 a, uint64_t m, uint64_t* remout){ u128 rem=0; U192 r;
  for(int i=2;i>=0;i--){ u128 cur=(rem<<64)|a.w[i]; r.w[i]=(uint64_t)(cur/m); rem=cur%m; }
  if(remout)*remout=(uint64_t)rem; return r; }

// ---------- corner model ----------
// sticker id = 3*corner + normal axis, corner = 4x+2y+z with x,y,z in {0,1}.
typedef array<uint8_t,24> CS; // pullback: CS[dest sticker] = source sticker
static CS quarter(int ax){ // positive quarter turn of the layer at coordinate 1 on axis ax
  CS p{}; int u=(ax+1)%3, v=(ax+2)%3;
  for(int s=0;s<24;s++){ int c=s/3,n=s%3; int x[3]={(c>>2)&1,(c>>1)&1,c&1};
    int y[3]={x[0],x[1],x[2]}; int m=n;
    if(x[ax]==1){ // rotate +90 deg about ax: (x_u,x_v) -> (1-x_v, x_u); normals u<->v
      y[u]=1-x[v]; y[v]=x[u]; if(n==u) m=v; else if(n==v) m=u; }
    int d=3*(4*y[0]+2*y[1]+y[2])+m; p[d]=s; }
  return p; }
static CS compose(const CS& state, const CS& mv){ CS r; for(int i=0;i<24;i++) r[i]=state[mv[i]]; return r; }

struct H { size_t operator()(const CS& a) const { uint64_t h=1469598103934665603ULL; for(auto b:a){h^=b; h*=1099511628211ULL;} return h; } };

int main(int argc,char**argv){
  if(argc<4){ fprintf(stderr,"usage: %s OBTM|BTM dmin dmax [dumpdir]\n",argv[0]); return 2; }
  string metric=argv[1]; int dmin=atoi(argv[2]), dmax=atoi(argv[3]); string dumpdir=argc>4?argv[4]:"";
  bool obtm = metric=="OBTM"; if(!obtm && metric!="BTM"){ fprintf(stderr,"metric\n"); return 2; }
  // ---- corner BFS ----
  CS id; for(int i=0;i<24;i++) id[i]=i;
  CS q[3]={quarter(0),quarter(1),quarter(2)};
  for(int a=0;a<3;a++){ CS t=id; for(int k=0;k<4;k++) t=compose(t,q[a]); if(t!=id) abort(); }
  vector<CS> st; st.reserve(3674160); unordered_map<CS,int,H> idx; idx.reserve(8000000);
  st.push_back(id); idx[id]=0;
  vector<array<int,3>> nxv;
  for(size_t i=0;i<st.size();i++){ array<int,3> nn; for(int a=0;a<3;a++){ CS t=compose(st[i],q[a]);
      auto it=idx.find(t); int j; if(it==idx.end()){ j=st.size(); idx.emplace(t,j); st.push_back(t);} else j=it->second; nn[a]=j; }
    nxv.push_back(nn); }
  const int N=st.size();
  printf("corner configurations reached: %d (expect 3674160)\n",N); if(N!=3674160) abort();
  // anchored corner (corner 0) never moves:
  for(int i=0;i<N;i++) for(int k=0;k<3;k++) if(st[i][k]!=k) abort();
  // repository target (PROOFS.md section 4): destination d=1..7 receives source corner src[d]
  // and the source sticker on the destination's x-normal facelet has normal axis ax[d].
  int src[8]={0,1,3,5,2,4,6,7}, sax[8]={0,2,1,1,1,1,2,0};
  int target=-1;
  for(int i=0;i<N;i++){ bool ok=true; for(int d=1;d<8&&ok;d++){ int s=st[i][3*d+0]; ok = (s/3==src[d] && s%3==sax[d]); }
    if(ok){ if(target>=0) abort(); target=i; } }
  printf("repository target fiber found at BFS index %d\n",target); if(target<0) abort();
  // ---- residue table ----
  int dist[64]; fill_n(dist,64,-1); dist[0]=0; vector<int> bq{0};
  vector<array<int,4>> gens;
  for(int l=0;l<4;l++) for(int h=l;h<4;h++){ if(l==0&&h==3) continue; if(obtm && !(l==0||h==3)) continue;
    for(int t=1;t<4;t++){ array<int,4> e{}; for(int j=l;j<=h;j++) e[j]=t; gens.push_back(e);} }
  // residue code: c (layer1) + 4 b (layer2) + 16 a (layer3), each = e_j - e_0 mod 4
  for(size_t i=0;i<bq.size();i++){ int x=bq[i]; for(auto&e:gens){ int c=(x&3), b=(x>>2)&3, a=(x>>4)&3;
      c=(c+e[1]-e[0]+8)&3; b=(b+e[2]-e[0]+8)&3; a=(a+e[3]-e[0]+8)&3; int y=c+4*b+16*a;
      if(dist[y]<0){ dist[y]=dist[x]+1; bq.push_back(y);} } }
  int L=0; for(int x=0;x<64;x++){ if(dist[x]<0) abort(); L=max(L,dist[x]); }
  // K[k][r][sigma]
  vector<array<array<int,2>,4>> K(L+1); for(auto&a:K) for(auto&b:a) b={0,0};
  for(int x=1;x<64;x++){ int c=x&3,b=(x>>2)&3,a=(x>>4)&3; K[dist[x]][a][(b+c)&1]++; }
  printf("metric %s, %zu raw generators/axis, max syllable cost %d\n",metric.c_str(),gens.size(),L);
  for(int k=1;k<=L;k++){ printf("  cost %d:",k); for(int r=0;r<4;r++) printf("  r%d:(s0 %d, s1 %d)",r,K[k][r][0],K[k][r][1]); printf("\n"); }
  // ---- fiber size ----
  // F = 24! * (24!/(4!)^6)
  U192 G{{1,0,0}}; for(int i=2;i<=24;i++) G=mulsmall(G,i);
  U192 f2=G; { uint64_t rem; for(int i=0;i<6;i++){ f2=divsmall(f2,24,&rem); if(rem) abort(); } }
  U192 F=f2; for(int i=2;i<=24;i++) F=mulsmall(F,i);
  uint64_t rr; U192 Fh=divsmall(F,2,&rr); if(rr) abort();
  printf("F = %s\nF/2 = %s\n",dec(F).c_str(),dec(Fh).c_str());
  // ---- DP ----
  const size_t M=2*(size_t)N; // index 2u+s
  int D=L; // keep P for d-1..d-L
  vector<vector<U192>> P((D+1)*3, vector<U192>()); // P[(d%(D+1))*3+a]
  for(auto&v:P) v.assign(M,U192{{0,0,0}});
  vector<vector<U192>> X(3, vector<U192>(M));
  vector<U192> cum(M,U192{{0,0,0}});
  for(int a=0;a<3;a++) P[a][0]=U192{{1,0,0}}; cum[0]=U192{{1,0,0}};
  vector<int> nx[3]; for(int a=0;a<3;a++){ nx[a].resize(N); for(int i=0;i<N;i++) nx[a][i]=nxv[i][a]; }
  // exact global check: A_d by recurrence over row sums s_k
  vector<uint64_t> srow(L+1,0); for(int k=1;k<=L;k++) for(int r=0;r<4;r++) srow[k]+=K[k][r][0]+K[k][r][1];
  vector<U192> A(dmax+1); A[0]=U192{{1,0,0}};
  for(int d=1;d<=dmax;d++){ U192 t{{0,0,0}}; for(int k=1;k<=min(d,L);k++) t=add(t,mulsmall(A[d-k],(2+(k==d))*srow[k])); A[d]=t; }
  U192 cumA=A[0];
  for(int d=1;d<=dmax;d++){
    cumA=add(cumA,A[d]);
    for(int a=0;a<3;a++){
      #pragma omp parallel for schedule(static)
      for(int u=0;u<N;u++){
        int c1=nx[a][u], c2=nx[a][c1], c3=nx[a][c2];
        int pre[4]={u,c3,c2,c1}; // pre[r] = T_a^{-r}(u)
        for(int s=0;s<2;s++){
          u128 acc0=0,acc1=0,acc2=0;
          for(int k=1;k<=min(d,L);k++){ const vector<U192>& p=P[((d-k)%(D+1))*3+a];
            for(int r=0;r<4;r++) for(int sg=0;sg<2;sg++){ int m=K[k][r][sg]; if(!m) continue;
              const U192& v=p[2*(size_t)pre[r]+(s^sg)];
              acc0+=(u128)m*v.w[0]; acc1+=(u128)m*v.w[1]; acc2+=(u128)m*v.w[2]; } }
          U192 o; o.w[0]=(uint64_t)acc0; acc1+=acc0>>64; o.w[1]=(uint64_t)acc1; acc2+=acc1>>64; o.w[2]=(uint64_t)acc2;
          if(acc2>>64){ fprintf(stderr,"overflow\n"); abort(); }
          X[a][2*(size_t)u+s]=o; } }
    }
    // combine
    int slot=d%(D+1);
    U192 tot_exact{{0,0,0}};
    int nth=omp_get_max_threads(); vector<U192> part(nth,U192{{0,0,0}});
    #pragma omp parallel
    { int t=omp_get_thread_num(); U192 loc{{0,0,0}};
      #pragma omp for schedule(static)
      for(size_t i=0;i<M;i++){ U192 e=add(add(X[0][i],X[1][i]),X[2][i]);
        for(int a=0;a<3;a++) P[slot*3+a][i]=sub(e,X[a][i]);
        cum[i]=add(cum[i],e); loc=add(loc,e); }
      part[t]=loc; }
    for(auto&p:part) tot_exact=add(tot_exact,p);
    if(lt(tot_exact,A[d])||lt(A[d],tot_exact)){ fprintf(stderr,"global check failed at d=%d\n",d); abort(); }
    if(d<dmin) continue;
    // statistics
    U192 total{{0,0,0}}; U192 minF; int argF=-1; U192 minH; size_t argH=0; long defF=0, defH=0;
    double minshare=1.0; int argshare=-1; double maxshare_dev=0;
    for(int u=0;u<N;u++){ U192 b0=cum[2*(size_t)u], b1=cum[2*(size_t)u+1], b=add(b0,b1); total=add(total,b);
      if(argF<0||lt(b,minF)){ minF=b; argF=u; }
      for(int s=0;s<2;s++){ const U192& h=cum[2*(size_t)u+s]; if((u==0&&s==0)||lt(h,minH)){minH=h;argH=2*(size_t)u+s;} if(lt(h,Fh)) defH++; }
      if(lt(b,F)) defF++;
      long double x0=(long double)b0.w[2]*18446744073709551616.0L*18446744073709551616.0L+(long double)b0.w[1]*18446744073709551616.0L+b0.w[0];
      long double x1=(long double)b1.w[2]*18446744073709551616.0L*18446744073709551616.0L+(long double)b1.w[1]*18446744073709551616.0L+b1.w[0];
      double sh=(double)(min(x0,x1)/(x0+x1)); if(sh<minshare){minshare=sh;argshare=u;} }
    if(lt(total,cumA)||lt(cumA,total)){ fprintf(stderr,"cumulative global check failed\n"); abort(); }
    U192 tg=add(cum[2*(size_t)target],cum[2*(size_t)target+1]);
    printf("d=%d\n  global words<=d %s\n  min fiber B(u) %s at bfs %d ; deficient fibers %ld\n  min half-fiber B(u,s) %s at bfs %zu s=%zu ; deficient half-fibers %ld\n  min minority share %.9f at bfs %d\n  target fiber B %s  (s0 %s, s1 %s)\n",
      d,dec(total).c_str(),dec(minF).c_str(),argF,defF,dec(minH).c_str(),argH/2,argH%2,defH,minshare,argshare,
      dec(tg).c_str(),dec(cum[2*(size_t)target]).c_str(),dec(cum[2*(size_t)target+1]).c_str());
    fflush(stdout);
    if(!dumpdir.empty()){ string fn=dumpdir+"/"+metric+"_cum_d"+to_string(d)+".bin"; FILE*f=fopen(fn.c_str(),"wb"); fwrite(cum.data(),sizeof(U192),M,f); fclose(f);
      string fs=dumpdir+"/"+metric+"_states.bin"; if(d==dmin){ FILE*g=fopen(fs.c_str(),"wb"); for(int i=0;i<N;i++) fwrite(st[i].data(),1,24,g); fclose(g);} }
  }
  return 0;
}
