// CLAUDE_EXP_014: exact eccentricities of quotients ("pattern databases") of the 4x4x4
// position graph under OBTM and BTM costs.  The value max_z d_Q(z) of a quotient Q is the largest
// lower bound that the pattern database of Q can give for any position (admissible heuristic).
// Modes:
//   CORNER          full state of the 7 non-anchor corner cubies (3674160 states)
//   CENTRE k        coloured centres of the first k colours (stickers of other colours blank)
//   WING k          labeled positions of the first k wing pieces
// Usage: quot OBTM|BTM MODE [k]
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


int main(int argc,char**argv){
  if(argc<3){ fprintf(stderr,"usage: quot OBTM|BTM CORNER|CENTRE k|WING k\n"); return 2; }
  string metric=argv[1], mode=argv[2]; int K=argc>3?atoi(argv[3]):0; bool ob=metric=="OBTM"; if(!ob && metric!="BTM") return 2;
  buildStickers(); buildPieces();
  State Q[3][4]; for(int a=0;a<3;a++) for(int j=0;j<4;j++) Q[a][j]=layerTurn(a,j);
  State I=ident();
  vector<array<int,4>> gens;
  for(int l=0;l<4;l++) for(int h=l;h<4;h++){ if(l==0&&h==3) continue; if(ob&&!(l==0||h==3)) continue;
    for(int t=1;t<4;t++){ array<int,4> e{}; for(int j=l;j<=h;j++) e[j]=t; gens.push_back(e);} }
  int cost[64]; fill_n(cost,64,-1); cost[0]=0; vector<int> bq{0};
  for(size_t i=0;i<bq.size();i++){ int x=bq[i]; for(auto&e:gens){ int c=x&3,b=(x>>2)&3,a=(x>>4)&3;
      int y=((c+e[1]-e[0]+8)&3)+4*((b+e[2]-e[0]+8)&3)+16*((a+e[3]-e[0]+8)&3); if(cost[y]<0){cost[y]=cost[x]+1;bq.push_back(y);} } }
  State syl[189]; int sc[189];
  for(int a=0;a<3;a++) for(int code=1;code<64;code++){ int i=63*a+code-1; int c=code&3,b=(code>>2)&3,a3=(code>>4)&3;
    State t=I; for(int k=0;k<c;k++) t=compose(t,Q[a][1]); for(int k=0;k<b;k++) t=compose(t,Q[a][2]); for(int k=0;k<a3;k++) t=compose(t,Q[a][3]);
    syl[i]=t; sc[i]=cost[code]; }
  // sticker slot actions: sticker in slot j moves to slot act[s][j]
  static int actC[189][24], actW[189][48], actZ[189][24];
  for(int s=0;s<189;s++){ for(int i=0;i<24;i++){ actC[s][syl[s].c[i]]=i; actZ[s][syl[s].z[i]]=i; } for(int i=0;i<48;i++) actW[s][syl[s].w[i]]=i; }
  // tracked stickers and encoders
  vector<int> trk; int type; vector<int> group; size_t NS;
  int posAx[8][3]; for(int j=0;j<24;j++) posAx[cornerPiece[j]][cornerAx[j]]=j;
  if(mode=="CORNER"){ type=0; for(int p=1;p<8;p++) trk.push_back(posAx[p][0]); NS=(size_t)5040*2187; }
  else if(mode=="CENTRE"){ type=2; for(int col=0;col<K;col++) for(int i=0;i<24;i++) if(centerColor[i]==col){ trk.push_back(i); group.push_back(col);} NS=1; for(int i=0;i<K;i++) NS*=10626; }
  else if(mode=="WING"){ type=1; for(int p=0;p<K;p++){ int r=-1; for(int l=0;l<48;l++) if(wingPiece[l]==p && wingRef[l]) r=l; trk.push_back(r);} NS=1; for(int i=0;i<K;i++) NS*=24; }
  else return 2;
  static int BIN[30][6]; for(int n=0;n<30;n++) for(int k=0;k<6;k++) BIN[n][k]= k==0?1: n==0?0: BIN[n-1][k-1]+BIN[n-1][k];
  const int T=trk.size(); if(NS>(size_t)4e9){ fprintf(stderr,"too large\n"); return 2; }
  // encode a vector of current slots
  auto encode=[&](int* sl)->size_t{
    if(type==0){ int perm[7], tw=0, pw=1; uint32_t used=0; size_t r=0;
      for(int i=0;i<7;i++){ perm[i]=cornerPiece[sl[i]]-1; int d=perm[i]-__builtin_popcount(used&((1u<<perm[i])-1)); used|=1u<<perm[i]; r=r*(7-i)+d; tw+=cornerAx[sl[i]]*pw; pw*=3; }
      return r*2187+tw; }
    if(type==2){ size_t r=0; for(int g=0;g<K;g++){ int t[4]={sl[4*g],sl[4*g+1],sl[4*g+2],sl[4*g+3]}; sort(t,t+4);
        r=r*10626 + BIN[t[0]][1]+BIN[t[1]][2]+BIN[t[2]][3]+BIN[t[3]][4]; } return r; }
    size_t r=0; for(int i=0;i<T;i++) r=r*24+wingPiece[sl[i]]; return r; };
  // decode: we store, for corner and wing modes, slots implied by the index
  auto decode=[&](size_t idx,int* sl){
    if(type==0){ int tw=idx%2187; size_t r=idx/2187; int dig[7]; for(int i=6;i>=0;i--){ dig[i]=r%(7-i); r/=(7-i);} uint32_t used=0;
      for(int i=0;i<7;i++){ int k=dig[i], p=0; for(;;p++){ if(used>>p&1) continue; if(k==0) break; k--; } used|=1u<<p; int ax=tw%3; tw/=3; sl[i]=posAx[p+1][ax]; } return; }
    if(type==2){ for(int g=K-1;g>=0;g--){ int r=idx%10626; idx/=10626; for(int k=4;k>=1;k--){ int x=k-1; while(BIN[x+1][k]<=r) x++; sl[4*g+k-1]=x; r-=BIN[x][k]; } } return; }
    for(int i=T-1;i>=0;i--){ int v=idx%24; idx/=24; sl[i]=v; }
    if(type==1) for(int i=0;i<T;i++){ int v=sl[i]; int r=-1; for(int l=0;l<48;l++) if(wingPiece[l]==v && wingRef[l]) r=l; sl[i]=r; } };
  // wings: only the POSITION of each tracked piece is recorded (encode uses wingPiece of the slot). A move maps
  // both stickers of a piece to the two facelets of one new position, so the position action does not depend on
  // which sticker slot decode() returns for a position.
  if(type==1){ for(int s=0;s<189;s++) for(int l=0;l<48;l++){ int m=-1; for(int l2=0;l2<48;l2++) if(l2!=l && wingPiece[l2]==wingPiece[l]) m=l2;
      if(wingPiece[actW[s][l]]!=wingPiece[actW[s][m]]){ fprintf(stderr,"wing position action ill-defined\n"); return 1; } }
    fprintf(stderr,"wing position action well defined for all 189 syllables\n"); }
  vector<uint8_t> dist(NS,255); int sl0[24]; for(int i=0;i<T;i++) sl0[i]=trk[i];
  dist[encode(sl0)]=0; vector<size_t> sph; int maxd=0;
  for(int d=0;;d++){ size_t cnt=0;
    #pragma omp parallel for schedule(dynamic,65536) reduction(+:cnt)
    for(size_t i=0;i<NS;i++){ if(dist[i]!=d) continue; cnt++; int sl[24], ns[24]; decode(i,sl);
      for(int s=0;s<189;s++){ for(int t=0;t<T;t++) ns[t]= type==0?actC[s][sl[t]]: type==1?actW[s][sl[t]]: actZ[s][sl[t]];
        size_t j=encode(ns); uint8_t nd=d+sc[s]; uint8_t cur=__atomic_load_n(&dist[j],__ATOMIC_RELAXED);
        while(cur>nd && !__atomic_compare_exchange_n(&dist[j],&cur,nd,false,__ATOMIC_RELAXED,__ATOMIC_RELAXED)){} } }
    if(cnt==0 && d>maxd+3) break; sph.push_back(cnt); if(cnt) maxd=d; }
  sph.resize(maxd+1); size_t tot=0; for(auto v:sph) tot+=v;
  printf("metric %s, quotient %s %d: %zu states, eccentricity of the solved image %d (= largest value of this pattern database)\n",metric.c_str(),mode.c_str(),K,tot,maxd);
  printf("distance distribution:"); for(int d=0;d<=maxd;d++) printf(" %d:%zu",d,sph[d]); printf("\n");
  printf("log_lambda(states) = %.3f (lambda = %s)\n",log((double)tot)/log(ob?20.730510:38.251039),ob?"20.730510":"38.251039");
  return 0;
}
