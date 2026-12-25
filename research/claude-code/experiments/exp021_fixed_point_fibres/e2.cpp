// E2: census of sigma-fixed 4x4x4 positions of OBTM distance <= 12 (anchored DBL frame),
// by meet in the middle on the Lang map.
//
// States are pullbacks within piece type (as in EXP_004 ball.cpp): s[p] = sticker now at position p.
// A word w = u v (u first) has s_w = s_u o s_v.  sigma(s) = P o s o P^{-1}, P the C3 rotation
// (x,y,z) -> (z,x,y) about the DBL-URF diagonal.  The corner+wing part of the position is
// sigma-fixed iff  s_u^{-1} sigma(s_u) = s_v sigma(s_v)^{-1}  on corner and wing stickers.
// U side: all canonical words u of cost <= 6, key KU(u) = s_u^{-1} sigma(s_u) (cw part).
// V side: all canonical words v of cost <= 6, key KV(v) = s_v sigma(s_v)^{-1} (cw part).
// Both sides store (64-bit hash of the exact key, word); a hash match is confirmed on the exact
// key before use.  For each confirmed match the position s_u o s_v is tested for full
// sigma-invariance (centres by colour) and recorded with cost(u)+cost(v).
// The distance of a recorded position is the minimum over matches; this equals the OBTM distance
// whenever that is <= 12, because a geodesic can be split after any of its moves.
#include <bits/stdc++.h>
#include <parallel/algorithm>
using namespace std;
struct Stk { int x[3]; int ax, side, type, local; };
static vector<Stk> S; static int nC=0,nW=0,nZ=0; static int idxOf[4][4][4][6];
struct State { uint8_t c[24]; uint8_t w[48]; uint8_t z[24]; };
static State ident(){ State s; for(int i=0;i<24;i++) s.c[i]=i; for(int i=0;i<48;i++) s.w[i]=i; for(int i=0;i<24;i++) s.z[i]=i; return s; }
static inline State compose(const State& st, const State& m){ State r; for(int i=0;i<24;i++) r.c[i]=st.c[m.c[i]]; for(int i=0;i<48;i++) r.w[i]=st.w[m.w[i]]; for(int i=0;i<24;i++) r.z[i]=st.z[m.z[i]]; return r; }
static inline State inverse(const State& s){ State r; for(int i=0;i<24;i++) r.c[s.c[i]]=i; for(int i=0;i<48;i++) r.w[s.w[i]]=i; for(int i=0;i<24;i++) r.z[s.z[i]]=i; return r; }
static void buildStickers(){ memset(idxOf,-1,sizeof idxOf);
  for(int x=0;x<4;x++)for(int y=0;y<4;y++)for(int z=0;z<4;z++){ int p[3]={x,y,z}; int ext=0; for(int k=0;k<3;k++) ext+=(p[k]==0||p[k]==3); if(!ext) continue;
    for(int f=0;f<6;f++){ int k=f/2, side=f%2; if(p[k]!=(side?3:0)) continue; Stk s; s.x[0]=x;s.x[1]=y;s.x[2]=z; s.ax=k; s.side=side; s.type=(ext==3?0:ext==2?1:2);
      s.local = s.type==0? nC++ : s.type==1? nW++ : nZ++; idxOf[x][y][z][f]=S.size(); S.push_back(s);} }
  if(S.size()!=96||nC!=24||nW!=48||nZ!=24) abort(); }
static State layerTurn(int a,int j){ State m=ident(); int u=(a+1)%3, v=(a+2)%3;
  for(size_t i=0;i<S.size();i++){ const Stk& s=S[i]; if(s.x[a]!=j) continue; int y[3]={s.x[0],s.x[1],s.x[2]}; y[u]=3-s.x[v]; y[v]=s.x[u];
    int k=s.ax, side=s.side, f; if(k==u) f=2*v+side; else if(k==v) f=2*u+1-side; else f=2*k+side;
    int d=idxOf[y[0]][y[1]][y[2]][f]; if(d<0) abort(); const Stk& t=S[d]; if(t.type!=s.type) abort();
    if(s.type==0) m.c[t.local]=s.local; else if(s.type==1) m.w[t.local]=s.local; else m.z[t.local]=s.local; }
  return m; }
static State Pst, Pinv;   // as "state" arrays: Pst[i] = local index of P(sticker i)
static inline State sigmaOf(const State& s){ // P o s o P^{-1} as maps position -> sticker
  State r; for(int p=0;p<24;p++) r.c[p]=Pst.c[s.c[Pinv.c[p]]]; for(int p=0;p<48;p++) r.w[p]=Pst.w[s.w[Pinv.w[p]]]; for(int p=0;p<24;p++) r.z[p]=Pst.z[s.z[Pinv.z[p]]]; return r; }
static int cornerRef[8], wingRef[24], centreCol[24];
struct K3 { uint64_t k[3]; bool operator==(const K3&o)const{return k[0]==o.k[0]&&k[1]==o.k[1]&&k[2]==o.k[2];} };
static inline K3 cwKey(const State& s){ // exact: corner and wing pieces move rigidly, so one sticker per piece determines the cw part
  K3 r={{0,0,0}}; for(int c=1;c<8;c++) r.k[0]=(r.k[0]<<5)|s.c[cornerRef[c]];
  for(int i=0;i<12;i++) r.k[1]=(r.k[1]<<6)|s.w[wingRef[i]]; for(int i=12;i<24;i++) r.k[2]=(r.k[2]<<6)|s.w[wingRef[i]]; return r; }
static inline uint64_t mix(uint64_t h){ h^=h>>31; h*=0x9E3779B97F4A7C15ULL; h^=h>>29; h*=0xBF58476D1CE4E5B9ULL; h^=h>>32; return h; }
static inline uint64_t khash(const K3& k){ return mix(k.k[0]*0x632BE59BD9B4E019ULL ^ mix(k.k[1]) ^ mix(k.k[2]+0x165667B19E3779F9ULL)); }
// syllables: axis a, layer turns (t1,t2,t3) of layers 1..3 (layer 0 is the anchor), not all zero
static State syl[189]; static int sylCost[189], sylAx[189];
struct Rec { uint64_t h; uint64_t w; bool operator<(const Rec&o)const{return h<o.h;} };
static vector<Rec> U, V; static int MAXC=6;
static State wordState(uint64_t w){ State s=ident(); for(int i=0;i<8;i++){ int x=(int)((w>>(8*i))&255); if(!x) break; s=compose(s,syl[x-1]); } return s; }
static int wordCost(uint64_t w){ int c=0; for(int i=0;i<8;i++){ int x=(int)((w>>(8*i))&255); if(!x) break; c+=sylCost[x-1]; } return c; }
template<class F> static void enumerate(const State& s, uint64_t w, int L, int cost, int lastAx, F& f){
  f(s,w,cost); for(int i=0;i<189;i++){ if(sylAx[i]==lastAx) continue; int c=cost+sylCost[i]; if(c>MAXC) continue;
    enumerate(compose(s,syl[i]), w|((uint64_t)(i+1)<<(8*L)), L+1, c, sylAx[i], f); } }
int main(int argc,char**argv){
  if(argc>1) MAXC=atoi(argv[1]);
  buildStickers();
  // pieces and reference stickers
  for(int c=0;c<8;c++) cornerRef[c]=-1;
  { map<array<int,3>,int> wid; int wref[24]; for(int i=0;i<24;i++) wref[i]=-1;
    for(auto&s:S){ array<int,3> p={s.x[0],s.x[1],s.x[2]};
      if(s.type==0 && s.ax==0){ int id=(p[0]?4:0)+(p[1]?2:0)+(p[2]?1:0); cornerRef[id]=s.local; }
      if(s.type==1){ if(!wid.count(p)){int n=wid.size(); wid[p]=n;} int pc=wid[p]; if(wref[pc]<0) wref[pc]=s.local; }
      if(s.type==2) centreCol[s.local]=2*s.ax+s.side; }
    for(int i=0;i<24;i++) wingRef[i]=wref[i]; }
  // P: (x,y,z) -> (z,x,y), normal axis k -> k+1
  for(auto&s:S){ int y[3]={s.x[2],s.x[0],s.x[1]}; int f=2*((s.ax+1)%3)+s.side; int d=idxOf[y[0]][y[1]][y[2]][f]; if(d<0) abort(); const Stk&t=S[d]; if(t.type!=s.type) abort();
    if(s.type==0) Pst.c[s.local]=t.local; else if(s.type==1) Pst.w[s.local]=t.local; else Pst.z[s.local]=t.local; }
  Pinv=inverse(Pst);
  State Q[3][4]; for(int a=0;a<3;a++) for(int j=0;j<4;j++) Q[a][j]=layerTurn(a,j);
  // sanity: sigma maps the quarter turn of layer j on axis a to that of layer j on axis a+1
  for(int a=0;a<3;a++) for(int j=0;j<4;j++){ State t=sigmaOf(Q[a][j]); if(memcmp(&t,&Q[(a+1)%3][j],sizeof(State))){ fprintf(stderr,"sigma/move mismatch a=%d j=%d\n",a,j); abort(); } }
  int n=0;
  for(int a=0;a<3;a++) for(int t1=0;t1<4;t1++) for(int t2=0;t2<4;t2++) for(int t3=0;t3<4;t3++){ if(!t1&&!t2&&!t3) continue;
    State s=ident(); int tt[4]={0,t1,t2,t3}; for(int j=1;j<4;j++) for(int r=0;r<tt[j];r++) s=compose(s,Q[a][j]);
    syl[n]=s; sylAx[n]=a; sylCost[n]=(t1!=0)+(t2!=t1)+(t3!=t2); n++; }
  if(n!=189) abort();
  int perC[4]={0}; for(int i=0;i<63;i++) perC[sylCost[i]]++; fprintf(stderr,"syllables per axis by cost: %d %d %d\n",perC[1],perC[2],perC[3]);
  // ---- enumerate both sides
  vector<long> Acount(MAXC+1,0);
  auto fu=[&](const State& s,uint64_t w,int c){ Acount[c]++; State k=compose(inverse(s),sigmaOf(s)); U.push_back({khash(cwKey(k)),w}); };
  U.reserve(115000000); enumerate(ident(),0,0,0,-1,fu);
  fprintf(stderr,"U words %zu; A_m:",U.size()); for(int c=0;c<=MAXC;c++) fprintf(stderr," %ld",Acount[c]); fprintf(stderr,"\n");
  auto fv=[&](const State& s,uint64_t w,int c){ State k=compose(s,inverse(sigmaOf(s))); V.push_back({khash(cwKey(k)),w}); };
  V.reserve(115000000); enumerate(ident(),0,0,0,-1,fv);
  __gnu_parallel::sort(U.begin(),U.end()); __gnu_parallel::sort(V.begin(),V.end());
  fprintf(stderr,"sorted\n");
  // ---- merge
  struct Pos { uint64_t k[4]; int d; };
  struct PH { size_t operator()(const array<uint64_t,4>&a)const{ return mix(a[0]^mix(a[1]^mix(a[2]^mix(a[3])))); } };
  unordered_map<array<uint64_t,4>,int,PH> best; long pairs=0, hashOnly=0, cwFixed=0, fixedHits=0;
  size_t i=0,j=0;
  while(i<U.size() && j<V.size()){
    if(U[i].h<V[j].h){i++;continue;} if(V[j].h<U[i].h){j++;continue;}
    size_t i2=i, j2=j; while(i2<U.size()&&U[i2].h==U[i].h) i2++; while(j2<V.size()&&V[j2].h==V[j].h) j2++;
    for(size_t a=i;a<i2;a++){ State su=wordState(U[a].w); K3 ku=cwKey(compose(inverse(su),sigmaOf(su))); int cu=wordCost(U[a].w);
      for(size_t b=j;b<j2;b++){ pairs++; State sv=wordState(V[b].w); K3 kv=cwKey(compose(sv,inverse(sigmaOf(sv))));
        if(!(ku==kv)){ hashOnly++; continue; }
        State g=compose(su,sv); State sg=sigmaOf(g);
        if(memcmp(g.c,sg.c,24)||memcmp(g.w,sg.w,48)){ fprintf(stderr,"cw not fixed despite key match\n"); abort(); }
        cwFixed++;
        bool ok=true; for(int p=0;p<24;p++) if(centreCol[g.z[p]]!=centreCol[sg.z[p]]){ok=false;break;}
        if(!ok) continue;
        K3 kk=cwKey(g); uint64_t col=0; for(int p=0;p<24;p++) col=col*6+centreCol[g.z[p]];
        fixedHits++; array<uint64_t,4> pk={kk.k[0],kk.k[1],kk.k[2],col}; int dd=cu+wordCost(V[b].w);
        auto it=best.find(pk); if(it==best.end()) best.emplace(pk,dd); else if(dd<it->second) it->second=dd; } }
    i=i2; j=j2; }
  fprintf(stderr,"hash-equal pairs %ld, hash-only %ld, cw-fixed %ld, fixed-position hits %ld, distinct %zu\n",pairs,hashOnly,cwFixed,fixedHits,best.size());
  vector<Rec>().swap(U); vector<Rec>().swap(V);
  vector<Pos> uniq; for(auto&kv:best){ Pos p; for(int t=0;t<4;t++) p.k[t]=kv.first[t]; p.d=kv.second; uniq.push_back(p); }
  sort(uniq.begin(),uniq.end(),[](const Pos&a,const Pos&b){ for(int t=0;t<4;t++) if(a.k[t]!=b.k[t]) return a.k[t]<b.k[t]; return false; });
  // ---- corner states: distance in the corner quotient (= 2x2x2 HTM) by BFS
  unordered_map<uint64_t,int> cd; { State e=ident(); vector<State> fr={e}; auto ck=[&](const State&s){ return cwKey(s).k[0]; };
    cd[ck(e)]=0; for(int d=1;!fr.empty();d++){ vector<State> nx; for(auto&s:fr) for(int i=0;i<189;i++){ if(sylCost[i]!=1) continue; State t=compose(s,syl[i]); uint64_t k=ck(t); if(!cd.count(k)){cd[k]=d; nx.push_back(t);} } fr.swap(nx);} }
  fprintf(stderr,"corner states %zu\n",cd.size());
  // corner parity from the corner key (permutation of the 7 movable corners)
  auto parity=[&](uint64_t ck){ int img[7]; for(int c=6;c>=0;c--){ img[c]=(int)(ck&31); ck>>=5; }
    // piece of sticker img: corner id of the sticker; compute permutation parity on 7 corners
    static int pieceOf[24]; static bool init=false; if(!init){ for(auto&s:S) if(s.type==0) pieceOf[s.local]=(s.x[0]?4:0)+(s.x[1]?2:0)+(s.x[2]?1:0); init=true; }
    int p[7]; for(int c=0;c<7;c++) p[c]=pieceOf[img[c]]-1; int par=0; for(int a=0;a<7;a++) for(int b=a+1;b<7;b++) if(p[a]>p[b]) par^=1; return par; };
  printf("# sigma-fixed positions, OBTM distance <= %d\n", 2*MAXC);
  map<int,long> byD; map<uint64_t, map<int,long>> byFibre;
  for(auto&p:uniq){ byD[p.d]++; byFibre[p.k[0]][p.d]++; }
  printf("by distance:"); for(auto&kv:byD) printf(" d%d:%ld",kv.first,kv.second); printf("\n");
  printf("fibres: corner_key dcor parity | counts by distance\n");
  for(auto&f:byFibre){ printf("%015llx %2d %d |",(unsigned long long)f.first,cd.at(f.first),parity(f.first)); for(auto&kv:f.second) printf(" d%d:%ld",kv.first,kv.second); printf("\n"); }
  // all positions
  FILE* fo=fopen("e2_positions.txt","w"); for(auto&p:uniq) fprintf(fo,"%015llx %016llx %016llx %016llx %d\n",(unsigned long long)p.k[0],(unsigned long long)p.k[1],(unsigned long long)p.k[2],(unsigned long long)p.k[3],p.d); fclose(fo);
  return 0; }
