// CLAUDE_EXP_009 / CLAUDE_EXP_010 (derived from CLAUDE_EXP_004 ball.cpp; the enumeration
// part is unchanged except that the visible table also stores the visibly least word).
//
// After building the exact labeled ball (weight <= W) and the visible ball (weight <= VW):
//  EXP_010  centre-colour relation potential.  Least words y, z (z before y) with the same
//           corner and wing state differ only by a centre permutation sigma.  For every such
//           pair we compute the exact probability P_mono(sigma) that a uniformly random centre
//           colouring (4 stickers of each of 6 colours) is constant on the cycles of sigma,
//           i.e. that y and z produce the same position from that colouring.  The solved
//           colouring is checked exactly against vis_w.
//  EXP_009  exact-test sampling of the shells of weight W+1 and W+2 (labeled least words,
//           minimal reducible words, visibly least words).  The tests peel one syllable from
//           either end, or one from each end, and look the rest up in the ball (see README for
//           the completeness argument).  Every table hit is verified by replaying the stored
//           word and comparing full sticker states.
//
// Usage: ballx METRIC W VW out_prefix NA NB NBV [seed]
#include <bits/stdc++.h>
#include <parallel/algorithm>
#include <omp.h>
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


static bool makeKeyRO(const State& s, Key& out, Key* vis){
  int perm[7], tw[7];
  for(int c=1;c<8;c++){ int src=s.c[cornerSlotX[c]]; perm[c-1]=cornerPiece[src]-1; tw[c-1]=cornerAx[src];
    int16_t e0=cornerSeen[c][src][0], e1=cornerSeen[c][src][1]; if(e0<0) return false;
    if(e0!=s.c[cornerOther[c][0]]||e1!=s.c[cornerOther[c][1]]){ fprintf(stderr,"corner consistency violated (RO)\n"); abort(); } }
  uint64_t cr=(uint64_t)lehmer(perm,7); for(int i=0;i<7;i++) cr=cr*3+tw[i];
  int wp[24];
  for(int sl=0;sl<24;sl++){ int src=s.w[wingSlotRef[sl]]; int pc=wingPiece[src]; wp[sl]=pc;
    int16_t e=wingSeen[sl][pc]; if(e<0) return false; if(e!=src){ fprintf(stderr,"wing consistency violated (RO)\n"); abort(); } }
  u128 wr=lehmer(wp,24); int zp[24]; for(int i=0;i<24;i++) zp[i]=s.z[i]; u128 zr=lehmer(zp,24);
  out.k[0]=(uint64_t)wr; out.k[1]=(uint64_t)zr; out.k[2]=(uint64_t)(wr>>64) | ((uint64_t)(zr>>64)<<16) | (cr<<32);
  if(vis){ u128 col=0; for(int i=23;i>=0;i--) col=col*8+centerColor[s.z[i]];
    vis->k[0]=(uint64_t)wr; vis->k[1]=(uint64_t)col; vis->k[2]=(uint64_t)(wr>>64) | ((uint64_t)(col>>64)<<16) | (cr<<24); }
  return true; }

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
struct VRec { Key key; uint64_t word; };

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
static inline uint64_t smix(uint64_t& x){ uint64_t z=(x+=0x9E3779B97F4A7C15ULL); z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL; z=(z^(z>>27))*0x94D049BB133111EBULL; return z^(z>>31); }
// number of colourings (6 colours x 4 stickers) constant on the cycles; total = 24!/(4!)^6
static const uint64_t NCOL=3246670537110000ULL;
struct H128 { size_t operator()(u128 k) const { uint64_t a=(uint64_t)k, b=(uint64_t)(k>>64); return a*0x9E3779B97F4A7C15ULL ^ (b+0x632BE59BD9B4E019ULL)*0xC2B2AE3D27D4EB4FULL; } };
static u128 ctKey(const int* sig){ bool seen[24]={0}; int cnt[25]={0}; for(int i=0;i<24;i++) if(!seen[i]){ int l=0,x=i; while(!seen[x]){ seen[x]=1; x=sig[x]; l++; } cnt[l]++; }
  u128 k=0; for(int L=24;L>=1;L--) k=(k<<5)|(u128)cnt[L]; return k; }
static vector<int> ctDecode(u128 k){ vector<int> c; for(int L=1;L<=24;L++){ int m=(int)(k&31); k>>=5; for(int i=0;i<m;i++) c.push_back(L); } sort(c.rbegin(),c.rend()); return c; }
static uint64_t monoCount(const vector<int>& cyc){
  vector<uint64_t> f(15625,0), g; f[0]=0; int pw[6]={1,5,25,125,625,3125}; f[15624]=1; // state: remaining capacity per colour, base 5, start (4,...,4)
  for(int L: cyc){ g.assign(15625,0); for(int s=0;s<15625;s++) if(f[s]) for(int k=0;k<6;k++){ int cap=(s/pw[k])%5; if(cap>=L) g[s-L*pw[k]]+=f[s]; } f.swap(g); }
  return f[0]; }


int main(int argc,char**argv){
  if(argc<8){ fprintf(stderr,"usage: %s OBTM|BTM W VW out_prefix NA NB NBV [seed]\n",argv[0]); return 2; }
  string metric=argv[1]; int W=atoi(argv[2]), VW=atoi(argv[3]); string out=argv[4]; long NA=atol(argv[5]), NB=atol(argv[6]), NBV=atol(argv[7]); uint64_t SEED=argc>8?strtoull(argv[8],0,10):20261224ULL; if(VW!=W){ fprintf(stderr,"this program needs VW==W\n"); return 2; }
  // AUDIT mode (session 4): the tests run with radius Wt = W, but the tables are built exactly to
  // W+2, so that every verdict can be compared with the ground truth.  Lookups used by the tests
  // ignore table entries of weight > Wt.  NA/NB = 0 means "all candidates", otherwise a uniform sample.
  bool AUDIT = argc>9 && string(argv[9])=="AUDIT"; const int Wt=W; if(AUDIT){ W=Wt+2; VW=W; }
  // words are packed 8 syllables per uint64_t: phase B builds words of length <= Wt+2
  if(Wt>6 || W>7){ fprintf(stderr,"Wt<=6 and build radius <=7 (word code limit)\n"); return 2; }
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
  { Key vk; Key k=makeKey(I,&vk); G.findOrInsert(k,[&]{ return GRec{k,0}; }); V.findOrInsert(vk,[&]{ return VRec{vk,0}; }); blk[0][0]={0,1}; }
  FILE* fr=fopen((out+".minred.txt").c_str(),"w");
  printf("w A_w cand_w g_w red_w minred_w vis_w | g_w/g_{w-1} A_w/A_{w-1} g_w/A_w\n");
  vector<size_t> gw(W+1,0), vw(W+1,0); gw[0]=1; vw[0]=1;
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
          if(r<0){ newg++; if(w<=VW){ if(V.findOrInsert(vk,[&]{ return VRec{vk,y}; })<0) newv++; } }
          else { red++;
            // minimal iff suffix y[1:] is least
            uint64_t suf=wdrop1(y); State ss2=replay(suf); Key ks=makeKey(ss2,nullptr); long rs=G.find(ks); if(rs<0) abort();
            if(G.rec[rs].word==suf){ mred++; mredLen[L]++; uint64_t yp=G.rec[r].word;
              fprintf(fr,"%d %d | %s | %d %d | %s\n",w,L,wstr(y).c_str(),wweight(yp),wlen(yp),wstr(yp).c_str()); } }
        }
      }
      blk[w][L]={b0,G.rec.size()};
    }
    gw[w]=newg; vw[w]=newv;
    printf("%d %llu %zu %zu %zu %zu %zu | %.6f %.6f %.6f   minred by length:",w,(unsigned long long)A[w],cand,newg,red,mred,w<=VW?newv:0,
      (double)newg/gw[w-1],(double)A[w]/(double)A[w-1],(double)newg/(double)A[w]);
    for(int L=1;L<=w;L++) if(mredLen[L]) printf(" L%d:%zu",L,mredLen[L]); printf("\n"); fflush(stdout); fflush(fr);
  }
  fclose(fr);
  auto T0=chrono::steady_clock::now(); auto secs=[&]{ return chrono::duration<double>(chrono::steady_clock::now()-T0).count(); };
  double lam; { double lo=1, hi=200; for(int it=0;it<300;it++){ double mid=(lo+hi)/2, f=0; for(int k=1;k<=Lc;k++) f+=2.0*srow[k]*pow(mid,-k); if(f>1) lo=mid; else hi=mid; } lam=(lo+hi)/2; }
  printf("alternating growth lambda = %.6f\n",lam);
  const size_t n=G.rec.size();
  int inv[189]; for(int s=0;s<189;s++){ int code=sylCode[s]; int c=code&3,b=(code>>2)&3,a=(code>>4)&3; int ic=((4-c)&3)+4*((4-b)&3)+16*((4-a)&3); inv[s]=63*sylAx[s]+ic-1; if(sylCost[inv[s]]!=sylCost[s]) abort(); }
  vector<int> cost1; for(int s=0;s<189;s++) if(sylCost[s]==1) cost1.push_back(s);
  auto range=[&](int w){ return make_pair(blk[w][w>0?1:0].first, blk[w][w].second); };

  // ================= EXP_010: centre-colour relation potential =================
  if(!AUDIT){
    if(n>=(1ull<<27)) abort();
    vector<uint64_t> hv(n);
    #pragma omp parallel for schedule(static)
    for(size_t i=0;i<n;i++){ const Key& k=G.rec[i].key; uint64_t a=k.k[0], b=(k.k[2]&0xFFFF)|((k.k[2]>>32)<<16);
      uint64_t h=a*0x9E3779B97F4A7C15ULL ^ (b+0x632BE59BD9B4E019ULL)*0xC2B2AE3D27D4EB4FULL; h^=h>>29; h*=0xBF58476D1CE4E5B9ULL; h^=h>>32;
      hv[i]=((h>>27)<<27)|i; }
    __gnu_parallel::sort(hv.begin(),hv.end());
    auto cwEq=[&](const Key& x,const Key& y){ return x.k[0]==y.k[0] && (x.k[2]&0xFFFF)==(y.k[2]&0xFFFF) && (x.k[2]>>32)==(y.k[2]>>32); };
    // runs of equal 37-bit hash with >= 2 entries
    vector<pair<size_t,size_t>> runs; for(size_t i=0;i<n;){ size_t j=i+1; while(j<n && (hv[j]>>27)==(hv[i]>>27)) j++; if(j-i>=2) runs.push_back({i,j}); i=j; }
    vector<size_t> nyP(W+1,0), nyS(W+1,0), npair(W+1,0), npairM(W+1,0), ncls(W+1,0); vector<long double> Sall(W+1,0), SminY(W+1,0), SallY(W+1,0);
    map<u128,array<size_t,2>> ctype; size_t maxcls=0;
    #pragma omp parallel
    { vector<size_t> lP(W+1,0), lS(W+1,0), lpair(W+1,0), lpairM(W+1,0), lcls(W+1,0); vector<long double> lSall(W+1,0), lSminY(W+1,0), lSallY(W+1,0);
      unordered_map<u128,array<size_t,2>,H128> lct; unordered_map<u128,long double,H128> memo; size_t lmax=0;
      #pragma omp for schedule(dynamic,256)
      for(size_t ri=0;ri<runs.size();ri++){ size_t i=runs[ri].first, j=runs[ri].second;
        vector<size_t> idx; for(size_t t=i;t<j;t++) idx.push_back(hv[t]&((1ull<<27)-1)); sort(idx.begin(),idx.end());
        vector<char> used(idx.size(),0);
        for(size_t u=0;u<idx.size();u++){ if(used[u]) continue; vector<size_t> cls{idx[u]}; used[u]=1;
          for(size_t v=u+1;v<idx.size();v++) if(!used[v] && cwEq(G.rec[idx[u]].key,G.rec[idx[v]].key)){ cls.push_back(idx[v]); used[v]=1; }
          if(cls.size()<2) continue; lmax=max(lmax,cls.size());
          vector<State> st; for(auto r: cls) st.push_back(replay(G.rec[r].word));
          for(auto& s2: st) if(memcmp(s2.c,st[0].c,24)||memcmp(s2.w,st[0].w,48)){ fprintf(stderr,"class check failed\n"); abort(); }
          lcls[wweight(G.rec[cls[0]].word)]++;
          for(size_t b=1;b<cls.size();b++){ uint64_t y=G.rec[cls[b]].word; int wy=wweight(y), ly=wlen(y); long double pm=0, pa=0; bool solved=false;
            for(size_t a=0;a<b;a++){ uint64_t z=G.rec[cls[a]].word; int lz=wlen(z);
              int sig[24]; for(int q=0;q<24;q++) sig[st[b].z[q]]=st[a].z[q];
              bool sp=true; for(int q=0;q<24;q++) if(centerColor[st[b].z[q]]!=centerColor[st[a].z[q]]){ sp=false; break; }
              u128 key=ctKey(sig); auto it=memo.find(key); long double P;
              if(it==memo.end()){ P=(long double)monoCount(ctDecode(key))/NCOL; memo[key]=P; } else P=it->second;
              lpair[wy]++; lSall[wy]+=P; pa+=P; if(sp) solved=true;
              bool fd=wsyl(y,0)!=wsyl(z,0), ld=wsyl(y,ly-1)!=wsyl(z,lz-1);
              if(fd&&ld){ lpairM[wy]++; pm+=P; auto& e=lct[key]; e[0]++; if(sp) e[1]++; } }
            lP[wy]++; if(solved) lS[wy]++; lSminY[wy]+=min((long double)1,pm); lSallY[wy]+=min((long double)1,pa); } } }
      #pragma omp critical
      { for(int w=0;w<=W;w++){ nyP[w]+=lP[w]; nyS[w]+=lS[w]; npair[w]+=lpair[w]; npairM[w]+=lpairM[w]; ncls[w]+=lcls[w]; Sall[w]+=lSall[w]; SminY[w]+=lSminY[w]; SallY[w]+=lSallY[w]; }
        for(auto& e: lct){ auto& t=ctype[e.first]; t[0]+=e.second[0]; t[1]+=e.second[1]; } maxcls=max(maxcls,lmax); } }
    printf("\n== EXP_010 centre-colour pairs (least words with equal corners and wings), max class size %zu, %.0f s\n",maxcls,secs());
    printf("w g_w classes y_with_partner pairs pairs_fl | solved: y_vis_redundant (g_w-vis_w) check | random colouring: sum_y min(1,sum_z P)/lam^w (all z) (z differing in first and last syllable)\n");
    for(int w=1;w<=W;w++){ size_t chk=gw[w]-vw[w];
      printf("%d %zu %zu %zu %zu %zu | %zu %zu %s | %.4Le %.4Le\n",w,gw[w],ncls[w],nyP[w],npair[w],npairM[w],nyS[w],chk,nyS[w]==chk?"OK":"MISMATCH",
        SallY[w]/powl(lam,w), SminY[w]/powl(lam,w));
      if(nyS[w]!=chk){ fprintf(stderr,"solved-colouring check failed at w=%d\n",w); abort(); } }
    vector<pair<size_t,vector<int>>> top; for(auto& e: ctype) top.push_back({e.second[0],ctDecode(e.first)}); sort(top.rbegin(),top.rend());
    map<vector<int>,size_t> solvedOf; for(auto& e: ctype) solvedOf[ctDecode(e.first)]=e.second[1];
    printf("cycle types of sigma over pairs differing in first and last syllable (count, solved-preserving count, P_mono exact = num/%llu):\n",(unsigned long long)NCOL);
    for(size_t t=0;t<min<size_t>(12,top.size());t++){ string s; map<int,int> m; for(int L: top[t].second) m[L]++; for(auto it=m.rbegin();it!=m.rend();++it){ if(it->first==1) continue; s+=to_string(it->first)+(it->second>1?"^"+to_string(it->second):"")+" "; }
      printf("  %-14s count %zu solved %zu P_mono %llu/%llu = %.4e\n",s.c_str(),top[t].first,solvedOf[top[t].second],(unsigned long long)monoCount(top[t].second),(unsigned long long)NCOL,(double)monoCount(top[t].second)/NCOL); }
    fflush(stdout);
  }

  // ================= EXP_009: exact tests =================
  auto lookupG=[&](const State& s)->long{ Key k; if(!makeKeyRO(s,k,nullptr)) return -1; long r=G.find(k); if(r<0) return -1;
    if(!(replay(G.rec[r].word)==s)){ fprintf(stderr,"G verify failed\n"); abort(); } if(wweight(G.rec[r].word)>Wt) return -1; return r; };
  auto visEq=[&](const State& a,const State& b){ if(memcmp(a.c,b.c,24)||memcmp(a.w,b.w,48)) return false; for(int q=0;q<24;q++) if(centerColor[a.z[q]]!=centerColor[b.z[q]]) return false; return true; };
  auto lookupV=[&](const State& s)->long{ Key k, vk; if(!makeKeyRO(s,k,&vk)) return -1; long r=V.find(vk); if(r<0) return -1;
    if(!visEq(replay(V.rec[r].word),s)){ fprintf(stderr,"V verify failed\n"); abort(); } if(wweight(V.rec[r].word)>Wt) return -1; return r; };
  auto lessW=[&](uint64_t z,uint64_t y){ int wz=wweight(z), wy=wweight(y); if(wz!=wy) return wz<wy; int lz=wlen(z), ly=wlen(y); if(lz!=ly) return lz<ly; return lexcmp(z,y)<0; };
  // y least?  valid for wt(y) <= W+2 (see README for the completeness argument)
  // returns 0 if y is least, otherwise the path that found a lesser witness:
  // 1 direct lookup, 2 left peel, 3 right peel, 4 peel on both ends
  auto leastCode=[&](uint64_t y,const State& g)->int{
    int wy=wweight(y); if(wy>Wt+2) abort();
    long r=lookupG(g); if(r>=0) return G.rec[r].word==y ? 0 : 1; if(wy<=Wt){ fprintf(stderr,"element of weight <= W missing\n"); abort(); }
    auto witness=[&](uint64_t z){ if(!lessW(z,y)) return false; if(!(replay(z)==g)){ fprintf(stderr,"witness verify failed\n"); abort(); } return true; };
    for(int a=0;a<189;a++){ long rr=lookupG(compose(syl[inv[a]],g)); if(rr<0) continue; uint64_t m=G.rec[rr].word; int lm=wlen(m);
      if(!lm || sylAx[wsyl(m,0)]==sylAx[a]) continue; if(witness((m<<8)|(uint64_t)(a+1))) return 2; }
    for(int c=0;c<189;c++){ long rr=lookupG(compose(g,syl[inv[c]])); if(rr<0) continue; uint64_t m=G.rec[rr].word; int lm=wlen(m);
      if(!lm || sylAx[wsyl(m,lm-1)]==sylAx[c]) continue; if(witness(wpush(m,lm,c))) return 3; }
    if(wy==Wt+2) for(int c: cost1){ State gc=compose(g,syl[inv[c]]); for(int a: cost1){ long rr=lookupG(compose(syl[inv[a]],gc)); if(rr<0) continue;
        uint64_t m=G.rec[rr].word; int lm=wlen(m); if(!lm || sylAx[wsyl(m,0)]==sylAx[a] || sylAx[wsyl(m,lm-1)]==sylAx[c]) continue;
        if(witness((wpush(m,lm,c)<<8)|(uint64_t)(a+1))) return 4; } }
    return 0; };
  auto isLeast=[&](uint64_t y,const State& g)->bool{ return leastCode(y,g)==0; };
  // y (labeled least) visibly least?  valid for wt(y) <= VW+2
  // 0 if y (labeled least) is visibly least; otherwise 1 direct, 2 one right peel, 3 two right peels
  auto visCode=[&](uint64_t y,const State& g)->int{
    int wy=wweight(y); if(wy>Wt+2) abort();
    long r=lookupV(g); if(r>=0) return V.rec[r].word==y ? 0 : 1; if(wy<=Wt){ fprintf(stderr,"position of weight <= VW missing\n"); abort(); }
    auto witness=[&](uint64_t z){ if(!lessW(z,y)) return false; if(!visEq(replay(z),g)){ fprintf(stderr,"visible witness verify failed\n"); abort(); } return true; };
    for(int c=0;c<189;c++){ State gc=compose(g,syl[inv[c]]); long rr=lookupV(gc);
      if(rr>=0){ uint64_t m=V.rec[rr].word; int lm=wlen(m); if(lm && sylAx[wsyl(m,lm-1)]!=sylAx[c] && witness(wpush(m,lm,c))) return 2; }
      if(wy==Wt+2 && sylCost[c]==1) for(int b=0;b<189;b++){ if(sylAx[b]==sylAx[c]) continue; long r2=lookupV(compose(gc,syl[inv[b]])); if(r2<0) continue;
        uint64_t m=V.rec[r2].word; int lm=wlen(m); if(!lm || sylAx[wsyl(m,lm-1)]==sylAx[b]) continue; if(witness(wpush(wpush(m,lm,b),lm+1,c))) return 3; } }
    return 0; };
  auto isVisLeast=[&](uint64_t y,const State& g)->bool{ return visCode(y,g)==0; };
  vector<int> byCost[4][4]; for(int k=1;k<=Lc;k++) for(int e=0;e<4;e++) for(int s=0;s<189;s++) if(sylCost[s]==k && sylAx[s]!=e) byCost[k][e].push_back(s);
  auto unif=[&](uint64_t& x){ return (double)(smix(x)>>11)*(1.0/9007199254740992.0); };

  if(AUDIT) goto audit;
  // ---- phase A: weight W+1, y = p.s, p least ----
  { int W1=W+1; vector<double> wk(Lc+1,0); double tot=0;
    for(int k=1;k<=Lc;k++){ auto r=range(W1-k); wk[k]=(double)(r.second-r.first)*(W1-k==0?3.0:2.0)*srow[k]; tot+=wk[k]; }
    long nl=0,nm=0,nv=0;
    #pragma omp parallel for schedule(dynamic,64) reduction(+:nl,nm,nv)
    for(long it=0;it<NA;it++){ uint64_t x=SEED*0x100000001B3ULL ^ ((uint64_t)it*0xD1B54A32D192ED03ULL) ^ 0xA5A5ULL;
      double u=unif(x)*tot; int k=1; while(k<Lc && u>=wk[k]){ u-=wk[k]; k++; }
      auto r=range(W1-k); size_t idx=r.first+smix(x)%(r.second-r.first); uint64_t p=G.rec[idx].word; int L=wlen(p);
      const vector<int>& opt=byCost[k][L?sylAx[wsyl(p,L-1)]:3]; int s=opt[smix(x)%opt.size()];
      uint64_t y=wpush(p,L,s); State g=compose(replay(p),syl[s]);
      if(isLeast(y,g)){ nl++; if(isVisLeast(y,g)) nv++; }
      else { uint64_t suf=wdrop1(y); if(isLeast(suf,replay(suf))) nm++; } }
    auto est=[&](long c,long N){ double p=(double)c/N; return make_pair(tot*p, tot*sqrt(p*(1-p)/N)); };
    auto L_=est(nl,NA), M_=est(nm,NA), V_=est(nv,NA);
    printf("\n== EXP_009 phase A: weight %d, %ld samples, candidate space %.0f, seed %llu, %.0f s\n",W1,NA,tot,(unsigned long long)SEED,secs());
    printf("g_%d = %.6e +- %.2e  (g_%d/g_%d = %.5f +- %.5f)\n",W1,L_.first,L_.second,W1,W,L_.first/gw[W],L_.second/gw[W]);
    printf("minred_%d = %.4e +- %.2e  (density minred/lam^w = %.4e)\n",W1,M_.first,M_.second,M_.first/pow(lam,W1));
    printf("vis_%d = %.6e +- %.2e ; least but visibly redundant: %ld of %ld samples -> (g-vis)_%d = %.4e +- %.2e, (g-vis)/lam^w = %.4e\n",W1,V_.first,V_.second,nl-nv,NA,W1,
      est(nl-nv,NA).first,est(nl-nv,NA).second,est(nl-nv,NA).first/pow(lam,W1)); fflush(stdout); }

  // ---- phase B: weight W+2, y = a.m.c, m least ----
  { int W2=W+2; vector<array<int,2>> kl; vector<double> wkl; double tot=0;
    for(int k=1;k<=Lc;k++) for(int l=1;l<=Lc;l++){ int wm=W2-k-l; if(wm<1||wm>W) continue; auto r=range(wm); double t=(double)(r.second-r.first)*(2.0*srow[k])*(2.0*srow[l]); kl.push_back({k,l}); wkl.push_back(t); tot+=t; }
    long nl=0,nm=0,nlv=0,nv=0;
    #pragma omp parallel for schedule(dynamic,16) reduction(+:nl,nm,nlv,nv)
    for(long it=0;it<NB;it++){ uint64_t x=SEED*0x100000001B3ULL ^ ((uint64_t)it*0xD1B54A32D192ED03ULL) ^ 0x5A5A0000ULL;
      double u=unif(x)*tot; size_t q=0; while(q+1<kl.size() && u>=wkl[q]){ u-=wkl[q]; q++; } int k=kl[q][0], l=kl[q][1];
      auto r=range(W2-k-l); uint64_t m=G.rec[r.first+smix(x)%(r.second-r.first)].word; int lm=wlen(m);
      const vector<int>& oa=byCost[k][sylAx[wsyl(m,0)]]; const vector<int>& oc=byCost[l][sylAx[wsyl(m,lm-1)]];
      int a=oa[smix(x)%oa.size()], c=oc[smix(x)%oc.size()];
      uint64_t y=(wpush(m,lm,c)<<8)|(uint64_t)(a+1); State sm=replay(m); State g=compose(syl[a],compose(sm,syl[c]));
      if(isLeast(y,g)){ nl++; if(it<NBV){ nlv++; if(isVisLeast(y,g)) nv++; } }
      else { uint64_t y1=wpush(m,lm,c), y0=(m<<8)|(uint64_t)(a+1);
        if(isLeast(y1,compose(sm,syl[c])) && isLeast(y0,compose(syl[a],sm))) nm++; } }
    auto est=[&](long c,long N){ double p=(double)c/N; return make_pair(tot*p, tot*sqrt(p*(1-p)/N)); };
    auto L_=est(nl,NB), M_=est(nm,NB); long NV=min(NB,NBV); auto R_=est(nlv-nv,NV);
    printf("\n== EXP_009 phase B: weight %d, %ld samples (visible test on the first %ld), candidate space %.0f, %.0f s\n",W2,NB,NV,tot,secs());
    printf("g_%d = %.6e +- %.2e  (g_%d/g_%d estimate from phase A is printed above)\n",W2,L_.first,L_.second,W2,W2-1);
    printf("minred_%d = %.4e +- %.2e  (density minred/lam^w = %.4e +- %.2e); hits %ld\n",W2,M_.first,M_.second,M_.first/pow(lam,W2),M_.second/pow(lam,W2),nm);
    printf("least but visibly redundant: %ld of %ld samples -> (g-vis)_%d = %.4e +- %.2e, (g-vis)/lam^w = %.4e\n",nlv-nv,NV,W2,R_.first,R_.second,R_.first/pow(lam,W2)); fflush(stdout); }
  if(false){ audit:
    // ground truth from the exact tables of radius Wt+2 (no weight filter)
    auto truthLeast=[&](uint64_t y)->bool{ State g=replay(y); Key k; if(!makeKeyRO(g,k,nullptr)) abort(); long r=G.find(k); if(r<0) abort(); return G.rec[r].word==y; };
    auto truthVis=[&](uint64_t y)->bool{ State g=replay(y); Key k,vk; if(!makeKeyRO(g,k,&vk)) abort(); long r=V.find(vk); if(r<0) abort(); return V.rec[r].word==y; };
    printf("\n== AUDIT of the exact tests: test radius Wt=%d, truth tables to weight %d (seed %llu)\n",Wt,W,(unsigned long long)SEED);
    for(int phase=1;phase<=2;phase++){
      int wt=Wt+phase;
      // candidate list: phase 1 (p,s) with p least of weight wt-k; phase 2 (a,m,c) with m least of weight wt-k-l >= 1
      struct Cand { size_t idx; int a, c; };   // phase 1: idx=p, c=s, a=-1
      vector<Cand> cand;
      if(phase==1){ for(int k=1;k<=Lc;k++){ if(wt-k<0) continue; auto r=range(wt-k); for(size_t i=r.first;i<r.second;i++){ uint64_t p=G.rec[i].word; int L=wlen(p);
            for(int s: byCost[k][L?sylAx[wsyl(p,L-1)]:3]) cand.push_back({i,-1,s}); } } }
      else { for(int k=1;k<=Lc;k++) for(int l=1;l<=Lc;l++){ int wm=wt-k-l; if(wm<1||wm>Wt) continue; auto r=range(wm); for(size_t i=r.first;i<r.second;i++){ uint64_t m=G.rec[i].word; int lm=wlen(m);
            for(int a: byCost[k][sylAx[wsyl(m,0)]]) for(int c: byCost[l][sylAx[wsyl(m,lm-1)]]) cand.push_back({i,a,c}); } } }
      size_t total=cand.size(); long NS = phase==1? NA : NB; vector<size_t> pick;
      if(NS<=0 || (size_t)NS>=total){ pick.resize(total); iota(pick.begin(),pick.end(),0); }
      else { pick.resize(NS); uint64_t x=SEED^(0x77ull*phase); for(long i=0;i<NS;i++) pick[i]=smix(x)%total; }
      long nT=0, mis=0, misV=0, misM=0, tl=0, tv=0, tm=0, pathL[5]={0}, pathV[4]={0};
      #pragma omp parallel for schedule(dynamic,256) reduction(+:nT,mis,misV,misM,tl,tv,tm)
      for(size_t q=0;q<pick.size();q++){ const Cand& cd=cand[pick[q]]; uint64_t y, y0=0, y1=0;
        if(phase==1){ uint64_t p=G.rec[cd.idx].word; y=wpush(p,wlen(p),cd.c); }
        else { uint64_t m=G.rec[cd.idx].word; int lm=wlen(m); y=(wpush(m,lm,cd.c)<<8)|(uint64_t)(cd.a+1); y1=wpush(m,lm,cd.c); y0=(m<<8)|(uint64_t)(cd.a+1); }
        State g=replay(y); int code=leastCode(y,g); bool tL=truthLeast(y); nT++; if(tL) tl++;
        #pragma omp atomic
        pathL[code]++;
        if((code==0)!=tL){ mis++;
          #pragma omp critical
          fprintf(stderr,"MISMATCH least: %s test=%d truth=%d\n",wstr(y).c_str(),code,(int)tL); }
        if(tL){ int vc=visCode(y,g); bool tV=truthVis(y); if(tV) tv++;
          #pragma omp atomic
          pathV[vc]++;
          if((vc==0)!=tV){ misV++;
            #pragma omp critical
            fprintf(stderr,"MISMATCH vis: %s test=%d truth=%d\n",wstr(y).c_str(),vc,(int)tV); } }
        else { bool vM, tM;
          if(phase==1){ uint64_t suf=wdrop1(y); vM=isLeast(suf,replay(suf)); tM=truthLeast(suf); }
          else { vM=isLeast(y1,replay(y1)) && isLeast(y0,replay(y0)); tM=truthLeast(y1)&&truthLeast(y0); }
          if(tM) tm++; if(vM!=tM){ misM++;
            #pragma omp critical
            fprintf(stderr,"MISMATCH minred: %s test=%d truth=%d\n",wstr(y).c_str(),(int)vM,(int)tM); } } }
      printf("weight %d (%s): %zu candidates, tested %ld (%s); truth: least %ld, visibly least %ld, minimal reducible %ld\n",wt,phase==1?"y = p.s":"y = a.m.c",total,nT,
        pick.size()==total?"all":"uniform sample",tl,tv,tm);
      printf("  mismatches: least %ld, visibly least %ld, minimal reducible %ld\n",mis,misV,misM);
      printf("  least-test paths: least %ld | direct %ld | left peel %ld | right peel %ld | both ends %ld\n",pathL[0],pathL[1],pathL[2],pathL[3],pathL[4]);
      printf("  visible-test paths (on truly least y): visibly least %ld | direct %ld | one right peel %ld | two right peels %ld\n",pathV[0],pathV[1],pathV[2],pathV[3]);
      if(pick.size()==total) printf("  exhaustive count check: least candidates %ld vs g_%d = %zu (difference = least words of length <= 2, not candidates)\n",tl,wt,gw[wt]);
      fflush(stdout); }
  }
  printf("consistency checks performed: %llu (corner and wing sticker assignments are functions of the key)\n",(unsigned long long)assertChecks);
  return 0;
}
