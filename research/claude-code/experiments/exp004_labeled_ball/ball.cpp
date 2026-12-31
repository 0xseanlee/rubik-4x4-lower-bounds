// CLAUDE_EXP_004: exact ball of the anchored LABELED 4x4x4 group under
// alternating syllable words (OBTM or BTM weights), in the order
//   y' < y  iff  (wt, length, lexicographic syllable sequence) is smaller,
// as in CLAUDE_PROOF_001.  For every weight w <= W it reports
//   A_w     canonical (alternating) words of weight w (exact recurrence),
//   cand_w  words of weight w whose longest proper prefix is a least word,
//   g_w     least words of weight w = distinct labeled-group elements at distance w,
//   red_w   cand_w - g_w (reducible words with least prefix),
//   mr_w    minimal reducible words (every proper factor least),
//   vis_w   new visible positions (centers by color) at distance w (if w <= VW).
// Equality is decided on exact 3x64-bit keys (corner rank, wing piece rank,
// center label rank); a runtime table asserts that each piece's full sticker
// assignment is a function of the key data (so key equality == sticker equality
// on every visited state).  A 32-bit fingerprint only speeds up probing.
//
// Usage: ball METRIC W VW out_prefix
//   writes out_prefix.minred.txt (one line per minimal reducible word: y | y')
//   and prints statistics to stdout.
// Optional 5th argument M > 0: afterwards draw M uniform random words of weight
// W+1 whose longest proper prefix is least (fixed seed) and test each exactly
// for reducibility against the stored ball (statistical estimate of the next
// shell; see README).
#include <bits/stdc++.h>
using namespace std;
typedef unsigned __int128 u128;

// ---------------- sticker model ----------------
struct Stk { int x[3]; int ax; int side; int type; int local; };
static vector<Stk> S;               // all 96 stickers
static int nC=0,nW=0,nZ=0;          // per-type counts (24,48,24)
static int idxOf[4][4][4][6];       // (cubie, face) -> global sticker index
struct State { uint8_t c[24]; uint8_t w[48]; uint8_t z[24]; };   // pullback within type
static bool operator==(const State&a,const State&b){ return !memcmp(&a,&b,sizeof(State)); }
static State ident(){ State s; for(int i=0;i<24;i++) s.c[i]=i; for(int i=0;i<48;i++) s.w[i]=i; for(int i=0;i<24;i++) s.z[i]=i; return s; }
static inline State compose(const State& st, const State& m){ // apply m after st
  State r; for(int i=0;i<24;i++) r.c[i]=st.c[m.c[i]]; for(int i=0;i<48;i++) r.w[i]=st.w[m.w[i]]; for(int i=0;i<24;i++) r.z[i]=st.z[m.z[i]]; return r; }
static void buildStickers(){
  memset(idxOf,-1,sizeof idxOf);
  for(int x=0;x<4;x++)for(int y=0;y<4;y++)for(int z=0;z<4;z++){ int p[3]={x,y,z}; int ext=0; for(int k=0;k<3;k++) ext+=(p[k]==0||p[k]==3);
    if(!ext) continue;
    for(int f=0;f<6;f++){ int k=f/2, side=f%2; if(p[k]!=(side?3:0)) continue;
      Stk s; s.x[0]=x;s.x[1]=y;s.x[2]=z; s.ax=k; s.side=side; s.type=(ext==3?0:ext==2?1:2);
      s.local = s.type==0? nC++ : s.type==1? nW++ : nZ++;
      idxOf[x][y][z][f]=S.size(); S.push_back(s); } }
  if(S.size()!=96||nC!=24||nW!=48||nZ!=24) abort(); }
// positive quarter turn (right-hand rule) of layer j on axis a
static State layerTurn(int a,int j){
  State m=ident(); int u=(a+1)%3, v=(a+2)%3;
  for(size_t i=0;i<S.size();i++){ const Stk& s=S[i]; if(s.x[a]!=j) continue;
    int y[3]={s.x[0],s.x[1],s.x[2]}; y[u]=3-s.x[v]; y[v]=s.x[u];
    int k=s.ax, side=s.side, f;
    if(k==u) f=2*v+side; else if(k==v) f=2*u+1-side; else f=2*k+side;
    int d=idxOf[y[0]][y[1]][y[2]][f]; if(d<0) abort(); const Stk& t=S[d]; if(t.type!=s.type) abort();
    if(s.type==0) m.c[t.local]=s.local; else if(s.type==1) m.w[t.local]=s.local; else m.z[t.local]=s.local; }
  return m; }

// pieces: corner piece = cubie; wing piece = cubie; center piece = sticker itself
static int cornerPiece[24], cornerAx[24], wingPiece[48], wingRef[48];
static int cornerSlotX[8];          // local corner sticker on the x-normal facelet of each corner cubie
static int wingSlotRef[24];         // local wing sticker on the reference facelet (smaller axis)
static int centerColor[24];
static void buildPieces(){
  map<array<int,3>,int> cid, wid;
  for(auto&s:S){ array<int,3> p={s.x[0],s.x[1],s.x[2]};
    if(s.type==0){ int id= (p[0]?4:0)+(p[1]?2:0)+(p[2]?1:0); cornerPiece[s.local]=id; cornerAx[s.local]=s.ax; if(s.ax==0) cornerSlotX[id]=s.local; }
    else if(s.type==1){ if(!wid.count(p)){int n=wid.size(); wid[p]=n;} wingPiece[s.local]=wid[p]; }
    else centerColor[s.local]=2*s.ax+s.side; }
  // reference facelet of a wing = the one with smaller normal axis
  for(int i=0;i<24;i++) wingSlotRef[i]=-1;
  int wax[48]; for(auto&s:S) if(s.type==1) wax[s.local]=s.ax;
  for(int l=0;l<48;l++){ int pc=wingPiece[l]; int cur=wingSlotRef[pc]; if(cur<0 || wax[l]<wax[cur]) wingSlotRef[pc]=l; }
  for(int l=0;l<48;l++) wingRef[l]=(l==wingSlotRef[wingPiece[l]]);
  if(cornerSlotX[0]<0) abort(); }

// ---------------- keys ----------------
struct Key { uint64_t k[3]; };
static inline bool keq(const Key&a,const Key&b){ return a.k[0]==b.k[0]&&a.k[1]==b.k[1]&&a.k[2]==b.k[2]; }
static int16_t wingSeen[24][24];    // [slot][source piece] -> source sticker seen at reference facelet (-1 unseen)
static int16_t cornerSeen[8][24][2];// [slot][source sticker at x facelet] -> other two stickers' sources
static uint64_t assertChecks=0;
static inline u128 lehmer(const int* p,int n){ uint32_t used=0; u128 r=0;
  for(int i=0;i<n;i++){ int d=p[i]-__builtin_popcount(used&((1u<<p[i])-1)); used|=1u<<p[i]; r=r*(u128)(n-i)+d; } return r; }
static int cornerOther[8][2];
static Key makeKey(const State& s, Key* vis){
  // corners
  int perm[7], tw[7];
  for(int c=1;c<8;c++){ int src=s.c[cornerSlotX[c]]; perm[c-1]=cornerPiece[src]-1; tw[c-1]=cornerAx[src];
    int o0=s.c[cornerOther[c][0]], o1=s.c[cornerOther[c][1]];
    int16_t& e0=cornerSeen[c][src][0]; int16_t& e1=cornerSeen[c][src][1];
    if(e0<0){ e0=o0; e1=o1; } else if(e0!=o0||e1!=o1){ fprintf(stderr,"corner consistency violated\n"); abort(); } }
  uint64_t cr=(uint64_t)lehmer(perm,7); for(int i=0;i<7;i++) cr=cr*3+tw[i];
  // wings
  int wp[24];
  for(int sl=0;sl<24;sl++){ int src=s.w[wingSlotRef[sl]]; int pc=wingPiece[src]; wp[sl]=pc;
    int16_t& e=wingSeen[sl][pc]; if(e<0) e=src; else if(e!=src){ fprintf(stderr,"wing consistency violated\n"); abort(); } }
  assertChecks++;
  u128 wr=lehmer(wp,24);
  int zp[24]; for(int i=0;i<24;i++) zp[i]=s.z[i];
  u128 zr=lehmer(zp,24);
  Key k; k.k[0]=(uint64_t)wr; k.k[1]=(uint64_t)zr; k.k[2]=(uint64_t)(wr>>64) | ((uint64_t)(zr>>64)<<16) | (cr<<32);
  if(vis){ u128 col=0; for(int i=23;i>=0;i--) col=col*8+centerColor[s.z[i]];
    vis->k[0]=(uint64_t)wr; vis->k[1]=(uint64_t)col; vis->k[2]=(uint64_t)(wr>>64) | ((uint64_t)(col>>64)<<16) | (cr<<24); }
  return k; }

// ---------------- hash set ----------------
template<class Rec> struct Table {
  vector<uint64_t> slot; uint64_t mask; vector<Rec> rec;
  void init(int logcap,size_t reserve){ slot.assign((size_t)1<<logcap,0); mask=((uint64_t)1<<logcap)-1; rec.reserve(reserve); }
  static inline uint64_t hsh(const Key&k){ uint64_t h=k.k[0]*0x9E3779B97F4A7C15ULL ^ (k.k[1]+0x632BE59BD9B4E019ULL)*0xC2B2AE3D27D4EB4FULL ^ k.k[2]*0x165667B19E3779F9ULL; h^=h>>29; h*=0xBF58476D1CE4E5B9ULL; h^=h>>32; return h; }
  // returns index of existing record or -1 (and inserts via make)
  template<class F> long findOrInsert(const Key& k, F make){
    uint64_t h=hsh(k); uint32_t fp=(uint32_t)(h>>32)|1u; uint64_t i=h&mask;
    while(true){ uint64_t e=slot[i]; if(!e){ if(rec.size()>=0xFFFFFFFFull) abort(); slot[i]=((uint64_t)fp<<32)|(uint32_t)(rec.size()+0); rec.push_back(make()); slot[i]=((uint64_t)fp<<32)|((uint32_t)rec.size()); return -1; }
      if((uint32_t)(e>>32)==fp){ uint32_t r=(uint32_t)e-1; if(keq(rec[r].key,k)) return r; }
      i=(i+1)&mask; } }
  long find(const Key& k) const { uint64_t h=hsh(k); uint32_t fp=(uint32_t)(h>>32)|1u; uint64_t i=h&mask;
    while(true){ uint64_t e=slot[i]; if(!e) return -1; if((uint32_t)(e>>32)==fp){ uint32_t r=(uint32_t)e-1; if(keq(rec[r].key,k)) return r; } i=(i+1)&mask; } }
};
struct GRec { Key key; uint64_t word; };
struct VRec { Key key; };

// ---------------- syllables and words ----------------
static int cost[64]; static State syl[189]; static int sylCost[189], sylAx[189], sylCode[189];
static inline int wlen(uint64_t w){ int n=0; while(w){ n++; w>>=8; } return n; }
static inline int wsyl(uint64_t w,int i){ return (int)((w>>(8*i))&255)-1; }
static inline uint64_t wpush(uint64_t w,int L,int s){ return w | ((uint64_t)(s+1)<<(8*L)); }
static int wweight(uint64_t w){ int t=0; for(int i=0,n=wlen(w);i<n;i++) t+=sylCost[wsyl(w,i)]; return t; }
static State replay(uint64_t w){ State s=ident(); for(int i=0,n=wlen(w);i<n;i++) s=compose(s,syl[wsyl(w,i)]); return s; }
static int lexcmp(uint64_t a,uint64_t b){ int n=wlen(a), m=wlen(b); for(int i=0;i<min(n,m);i++){ int x=wsyl(a,i), y=wsyl(b,i); if(x!=y) return x<y?-1:1; } return n<m?-1:n>m?1:0; }
static string wstr(uint64_t w){ string s; for(int i=0,n=wlen(w);i<n;i++){ if(i) s+=' '; s+=to_string(wsyl(w,i)); } return s; }
static uint64_t wdrop1(uint64_t w){ return w>>8; }

int main(int argc,char**argv){
  if(argc<5){ fprintf(stderr,"usage: %s OBTM|BTM|SSTM W VW out_prefix\n",argv[0]); return 2; }
  string metric=argv[1]; int W=atoi(argv[2]), VW=atoi(argv[3]); string out=argv[4]; long SAMPLES=argc>5?atol(argv[5]):0;
  if(W>7){ fprintf(stderr,"W<=7 (word code limit)\n"); return 2; }
  buildStickers(); buildPieces();
  for(int c=1;c<8;c++){ int n=0; for(auto&s:S) if(s.type==0 && cornerPiece[s.local]==c && s.ax!=0) cornerOther[c][n++]=s.local; if(n!=2) abort(); }
  memset(wingSeen,-1,sizeof wingSeen); memset(cornerSeen,-1,sizeof cornerSeen);
  State Q[3][4]; for(int a=0;a<3;a++) for(int j=0;j<4;j++) Q[a][j]=layerTurn(a,j);
  // sanity: order 4, layer turns on one axis commute, anchor corner fixed by layers 1..3
  State I=ident();
  for(int a=0;a<3;a++) for(int j=0;j<4;j++){ State t=I; for(int k=0;k<4;k++) t=compose(t,Q[a][j]); if(!(t==I)) abort();
    for(int j2=0;j2<4;j2++) if(!(compose(Q[a][j],Q[a][j2])==compose(Q[a][j2],Q[a][j]))) abort(); }
  // residue costs
  vector<array<int,4>> gens; bool ob=metric=="OBTM", bt=metric=="BTM", ss=metric=="SSTM"; if(!ob&&!bt&&!ss) return 2;
  for(int l=0;l<4;l++) for(int h=l;h<4;h++){ if(l==0&&h==3) continue; if(ob&&!(l==0||h==3)) continue; if(ss&&l!=h) continue;
    for(int t=1;t<4;t++){ array<int,4> e{}; for(int j=l;j<=h;j++) e[j]=t; gens.push_back(e);} }
  fill_n(cost,64,-1); cost[0]=0; vector<int> bq{0};
  for(size_t i=0;i<bq.size();i++){ int x=bq[i]; for(auto&e:gens){ int c=x&3,b=(x>>2)&3,a=(x>>4)&3;
      int y=((c+e[1]-e[0]+8)&3) + 4*((b+e[2]-e[0]+8)&3) + 16*((a+e[3]-e[0]+8)&3); if(cost[y]<0){cost[y]=cost[x]+1;bq.push_back(y);} } }
  int Lc=0; for(int x=0;x<64;x++){ if(cost[x]<0) abort(); Lc=max(Lc,cost[x]); }
  int srow[8]={0};
  for(int a=0;a<3;a++) for(int code=1;code<64;code++){ int i=63*a+code-1; int c=code&3,b=(code>>2)&3,a3=(code>>4)&3;
    State t=I; for(int k=0;k<c;k++) t=compose(t,Q[a][1]); for(int k=0;k<b;k++) t=compose(t,Q[a][2]); for(int k=0;k<a3;k++) t=compose(t,Q[a][3]);
    syl[i]=t; sylCost[i]=cost[code]; sylAx[i]=a; sylCode[i]=code; if(a==0) srow[cost[code]]++;
    // wing sign check: parity of wing piece permutation equals (b+c) mod 2
    int perm[24]; for(int sl=0;sl<24;sl++) perm[sl]=wingPiece[t.w[wingSlotRef[sl]]];
    int par=0; bool vis[24]={0}; for(int s0=0;s0<24;s0++) if(!vis[s0]){ int len=0,x=s0; while(!vis[x]){vis[x]=1;x=perm[x];len++;} par^=(len+1)&1; }
    if(par!=((b+c)&1)){ fprintf(stderr,"wing sign law violated\n"); abort(); }
    // anchor corner fixed
    for(int k=0;k<3;k++){ int st=-1; for(auto&s:S) if(s.type==0&&cornerPiece[s.local]==0) { (void)st; if(t.c[s.local]!=s.local) abort(); } } }
  printf("metric %s  per-axis cost rows:",metric.c_str()); for(int k=1;k<=Lc;k++) printf(" s%d=%d",k,srow[k]); printf("\n");
  // canonical counts A_w
  vector<u128> A(W+1); A[0]=1; for(int d=1;d<=W;d++){ u128 t=0; for(int k=1;k<=min(d,Lc);k++) t+=(u128)(2+(k==d))*srow[k]*A[d-k]; A[d]=t; }
  // tables
  size_t est=0; for(int d=0;d<=W;d++) est+=(size_t)A[d];
  int logcap=1; while(((size_t)1<<logcap) < est*2) logcap++; if(logcap>29) logcap=29;
  Table<GRec> G; G.init(logcap, est+16);
  size_t vest=0; for(int d=0;d<=min(W,VW);d++) vest+=(size_t)A[d]; int vlog=1; while(((size_t)1<<vlog) < vest*2) vlog++; if(vlog>29) vlog=29;
  Table<VRec> V; V.init(vlog, vest+16);
  fprintf(stderr,"tables: group 2^%d slots (est %zu), visible 2^%d slots\n",logcap,est,vlog);
  // block index: (w,L) -> [b,e)
  vector<vector<pair<size_t,size_t>>> blk(W+1, vector<pair<size_t,size_t>>(W+2,{0,0}));
  { Key vk; Key k=makeKey(I,&vk); G.findOrInsert(k,[&]{ return GRec{k,0}; }); V.findOrInsert(vk,[&]{ return VRec{vk}; }); blk[0][0]={0,1}; }
  FILE* fr=fopen((out+".minred.txt").c_str(),"w");
  printf("w A_w cand_w g_w red_w minred_w vis_w | g_w/g_{w-1} A_w/A_{w-1} g_w/A_w\n");
  vector<size_t> gw(W+1,0); gw[0]=1;
  for(int w=1;w<=W;w++){
    size_t cand=0,newg=0,red=0,mred=0,newv=0; vector<size_t> mredLen(W+1,0);
    for(int L=1;L<=w;L++){
      size_t b0=G.rec.size();
      // gather prefix ranges (length L-1, weight w-k)
      vector<pair<size_t,size_t>> R; for(int k=1;k<=Lc;k++) if(w-k>=0 && L-1<=w-k) { auto r=blk[w-k][L-1]; if(r.second>r.first) R.push_back(r); }
      vector<size_t> pos(R.size()); for(size_t i=0;i<R.size();i++) pos[i]=R[i].first;
      while(true){
        int best=-1; for(size_t i=0;i<R.size();i++) if(pos[i]<R[i].second){ if(best<0 || lexcmp(G.rec[pos[i]].word,G.rec[pos[best]].word)<0) best=i; }
        if(best<0) break;
        uint64_t p=G.rec[pos[best]].word; pos[best]++;
        int k=w-wweight(p); int last= L>1 ? sylAx[wsyl(p,L-2)] : -1;
        State sp=replay(p);
        for(int s=0;s<189;s++){ if(sylCost[s]!=k || sylAx[s]==last) continue;
          cand++; uint64_t y=wpush(p,L-1,s); State st=compose(sp,syl[s]); Key vk; Key key=makeKey(st,&vk);
          long r=G.findOrInsert(key,[&]{ return GRec{key,y}; });
          if(r<0){ newg++; if(w<=VW){ if(V.findOrInsert(vk,[&]{ return VRec{vk}; })<0) newv++; } }
          else { red++;
            // minimal iff suffix y[1:] is least
            uint64_t suf=wdrop1(y); State ss2=replay(suf); Key ks=makeKey(ss2,nullptr); long rs=G.find(ks); if(rs<0) abort();
            if(G.rec[rs].word==suf){ mred++; mredLen[L]++; uint64_t yp=G.rec[r].word;
              fprintf(fr,"%d %d | %s | %d %d | %s\n",w,L,wstr(y).c_str(),wweight(yp),wlen(yp),wstr(yp).c_str()); } }
        }
      }
      blk[w][L]={b0,G.rec.size()};
    }
    gw[w]=newg;
    printf("%d %llu %zu %zu %zu %zu %zu | %.6f %.6f %.6f   minred by length:",w,(unsigned long long)A[w],cand,newg,red,mred,w<=VW?newv:0,
      (double)newg/gw[w-1],(double)A[w]/(double)A[w-1],(double)newg/(double)A[w]);
    for(int L=1;L<=w;L++) if(mredLen[L]) printf(" L%d:%zu",L,mredLen[L]); printf("\n"); fflush(stdout); fflush(fr);
  }
  fclose(fr);
  if(SAMPLES>0){
    // ---- sampling of weight W1 = W+1 ----
    int W1=W+1; mt19937_64 rng(20261224ULL);
    auto range=[&](int w){ return make_pair(blk[w][w>0?1:0].first, blk[w][w].second); };
    int inv[189]; for(int s=0;s<189;s++){ int code=sylCode[s]; int c=code&3,b=(code>>2)&3,a=(code>>4)&3; int ic=((4-c)&3)+4*((4-b)&3)+16*((4-a)&3); inv[s]=63*sylAx[s]+ic-1; if(sylCost[inv[s]]!=sylCost[s]) abort(); }
    // weights of the three strata k (syllable cost)
    vector<double> wk(Lc+1,0); double tot=0;
    for(int k=1;k<=Lc;k++){ if(W1-k<0) continue; auto r=range(W1-k); size_t n=r.second-r.first; double ext = (W1-k==0)? 3.0*srow[k] : 2.0*srow[k]; wk[k]=n*ext; tot+=wk[k]; }
    printf("sampling weight %d: exact candidate count %.0f (strata:", W1, tot); for(int k=1;k<=Lc;k++) printf(" k%d=%.0f",k,wk[k]); printf(")\n");
    long nred=0, nsmall=0, nsame=0, nmin=0; discrete_distribution<int> pick(wk.begin(), wk.end());
    for(long it=0; it<SAMPLES; it++){
      int k=pick(rng); auto r=range(W1-k); size_t idx=r.first + rng()%(r.second-r.first); uint64_t p=G.rec[idx].word; int L=wlen(p);
      int last= L? sylAx[wsyl(p,L-1)] : -1;
      vector<int> opts; for(int s=0;s<189;s++) if(sylCost[s]==k && sylAx[s]!=last) opts.push_back(s);
      int s=opts[rng()%opts.size()]; uint64_t y=wpush(p,L,s); State st=compose(replay(p),syl[s]);
      Key key=makeKey(st,nullptr); bool red=false;
      if(G.find(key)>=0){ red=true; nsmall++; }
      else { for(int s2=0;s2<189 && !red;s2++){ State e=compose(st,syl[inv[s2]]); long rr=G.find(makeKey(e,nullptr)); if(rr<0) continue;
          uint64_t p2=G.rec[rr].word; int L2=wlen(p2); if(wweight(p2)!=W1-sylCost[s2]) continue; if(L2 && sylAx[wsyl(p2,L2-1)]==sylAx[s2]) continue;
          uint64_t y2=wpush(p2,L2,s2); int len1=L+1, len2=L2+1; bool smaller = len2<len1 || (len2==len1 && lexcmp(y2,y)<0);
          if(smaller){ red=true; nsame++; } } }
      if(red){ nred++; uint64_t suf=wdrop1(y); long rs=G.find(makeKey(replay(suf),nullptr)); if(rs<0) abort(); if(G.rec[rs].word==suf) nmin++; }
    }
    double pr=(double)nred/SAMPLES, pm=(double)nmin/SAMPLES;
    printf("samples %ld: reducible %ld (element at weight <= %d: %ld; same-weight smaller word: %ld), minimal reducible %ld\n",SAMPLES,nred,W,nsmall,nsame,nmin);
    printf("estimate g_%d = %.6e +- %.2e ; g_%d/g_%d = %.5f +- %.5f ; minred_%d = %.4e +- %.2e\n", W1, tot*(1-pr), tot*sqrt(pr*(1-pr)/SAMPLES), W1, W,
      tot*(1-pr)/gw[W], tot*sqrt(pr*(1-pr)/SAMPLES)/gw[W], W1, tot*pm, tot*sqrt(pm*(1-pm)/SAMPLES));
  }
  printf("consistency checks performed: %llu (corner and wing sticker assignments are functions of the key)\n",(unsigned long long)assertChecks);
  // dump least words (binary: uint64 word codes in enumeration order)
  FILE* fl=fopen((out+".least.bin").c_str(),"wb"); for(auto&r:G.rec) fwrite(&r.word,8,1,fl); fclose(fl);
  return 0;
}
