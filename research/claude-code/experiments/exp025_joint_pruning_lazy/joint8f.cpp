// CLAUDE_EXP_020 (derived from CLAUDE_EXP_011 fiberprune.cpp): joint relation pruning x quotient.
// Adds the quotient CEN1: the set of centre places holding the four labels of colour 0 (x- face),
// 10,626 classes of equal size, so the counting bound ratio is min_c P_c * NQ / N.
// Original header:
// CLAUDE_EXP_011: is relation pruning uniform across corner fibers?
// DP over (Aho-Corasick state of the R-free language, corner quotient state) for
// alternating syllable words, with and without the relation patterns of weight <= WP
// (the minred file of ball.cpp).  Corner quotients (both are G-sets of the corner
// group, i.e. the action of a syllable on the quotient state is well defined; this is
// checked on random full states):
//   PERM: permutation of the 7 non-anchor corner cubies          (5040 states)
//   ORI : for each non-anchor slot, the facelet axis that holds the
//         cubie's home-x sticker                                   (3^7 codes, 729 reachable)
// Output, for cumulative weight <= D: global pruned/unpruned ratio, and the same ratio
// in the quotient fibers with the fewest unpruned words.
// Usage: fiberprune METRIC PERM|ORI WP Dmax minred_file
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


static int lehmer7(const int* p){ int r=0; uint32_t used=0; for(int i=0;i<7;i++){ int d=p[i]-__builtin_popcount(used&((1u<<p[i])-1)); used|=1u<<p[i]; r=r*(7-i)+d; } return r; }
int main(int argc,char**argv){
  if(argc<6){ fprintf(stderr,"usage: jointprune OBTM|BTM PERM|ORI|CEN1 WP Dmax minred_file\n"); return 2; }
  string metric=argv[1], quot=argv[2]; int WP=atoi(argv[3]), Dmax=atoi(argv[4]); string fn=argv[5];
  bool ob=metric=="OBTM", perm=quot=="PERM", cen1=quot=="CEN1", cen2=quot=="CEN2", w8=quot=="WING8"; if(!ob && metric!="BTM") return 2; if(!perm && !cen1 && !cen2 && !w8 && quot!="ORI") return 2;
  buildStickers(); buildPieces();
  State Q[3][4]; for(int a=0;a<3;a++) for(int j=0;j<4;j++) Q[a][j]=layerTurn(a,j);
  State I=ident();
  vector<array<int,4>> gens;
  for(int l=0;l<4;l++) for(int h=l;h<4;h++){ if(l==0&&h==3) continue; if(ob&&!(l==0||h==3)) continue;
    for(int t=1;t<4;t++){ array<int,4> e{}; for(int j=l;j<=h;j++) e[j]=t; gens.push_back(e);} }
  int cost[64]; fill_n(cost,64,-1); cost[0]=0; vector<int> bq{0};
  for(size_t i=0;i<bq.size();i++){ int x=bq[i]; for(auto&e:gens){ int c=x&3,b=(x>>2)&3,a=(x>>4)&3;
      int y=((c+e[1]-e[0]+8)&3)+4*((b+e[2]-e[0]+8)&3)+16*((a+e[3]-e[0]+8)&3); if(cost[y]<0){cost[y]=cost[x]+1;bq.push_back(y);} } }
  State syl[189]; int sc[189], sa[189];
  for(int a=0;a<3;a++) for(int code=1;code<64;code++){ int i=63*a+code-1; int c=code&3,b=(code>>2)&3,a3=(code>>4)&3;
    State t=I; for(int k=0;k<c;k++) t=compose(t,Q[a][1]); for(int k=0;k<b;k++) t=compose(t,Q[a][2]); for(int k=0;k<a3;k++) t=compose(t,Q[a][3]);
    syl[i]=t; sc[i]=cost[code]; sa[i]=a; }
  // corner slots: local corner stickers grouped by cubie
  vector<int> slotF[8]; for(int t=0;t<24;t++) slotF[cornerPiece[t]].push_back(t);
  bool inset[24]={0}; for(auto&st:S) if(st.type==1 && (st.x[1]==1||st.x[1]==2)) inset[wingPiece[st.local]]=true; // EXP40: wings with |y|=1 (centred coordinates)
  auto qof=[&](const State& s)->int{
    if(cen1){ int m=0; for(int p=0;p<24;p++) if(centerColor[s.z[p]]==0) m|=1<<p; return m; }
    if(cen2){ int m=0; for(int p=0;p<24;p++) if(centerColor[s.z[p]]<2) m|=1<<p; return m; }
    if(w8){ int m=0; for(int p=0;p<24;p++) if(inset[wingPiece[s.w[wingSlotRef[p]]]]) m|=1<<p; return m; }
    if(perm){ int p[7]; for(int j=1;j<8;j++) p[j-1]=cornerPiece[s.c[slotF[j][0]]]-1; return lehmer7(p); }
    int r=0; for(int j=1;j<8;j++){ int ax=-1; for(int t: slotF[j]) if(cornerAx[s.c[t]]==0) ax=cornerAx[t]; if(ax<0) abort(); r=r*3+ax; } return r; };
  // quotient BFS with representatives
  struct Mp{ vector<int> v; Mp():v(1<<24,-1){} int& operator[](int k){return v[k];} int at(int k)const{return v[k];} struct It{int first,second;}; int find(int k){return k;} } qid; vector<State> rep; vector<int> qcode;
  qid[qof(I)]=0; rep.push_back(I); qcode.push_back(qof(I));
  vector<vector<int>> actS(189);
  for(int z=0;z<189;z++) actS[z].reserve(800000);
  for(size_t i=0;i<rep.size();i++){ array<int,189> row; for(int s=0;s<189;s++){ State t=compose(rep[i],syl[s]); int c=qof(t); int it=qid.v[c];
      if(it<0){ int n=rep.size(); qid[c]=n; rep.push_back(t); qcode.push_back(c); row[s]=n; } else row[s]=it; } for(int z=0;z<189;z++) actS[z].push_back(row[z]); }
  int NQ=rep.size(); fprintf(stderr,"quotient %s: %d states\n",quot.c_str(),NQ);
  { mt19937_64 rng(11); long checks=0; for(int r=0;r<20000;r++){ State st=I; int q=0; for(int k=0;k<40;k++){ int s=rng()%189; st=compose(st,syl[s]); q=actS[s][q]; if(qid.at(qof(st))!=q){ fprintf(stderr,"quotient action not well defined\n"); abort(); } checks++; } }
    fprintf(stderr,"well-definedness checks: %ld OK\n",checks); }
  // automata: WP=0 (alternation only) and WP
  struct Auto { int NS; vector<int> lastax; vector<vector<array<int,2>>> in; size_t ntr; };
  auto build=[&](int wp)->Auto{
    vector<array<int,189>> go; vector<int> fail, lastax; vector<char> bad;
    auto newnode=[&](int ax){ array<int,189> a; a.fill(-1); go.push_back(a); fail.push_back(0); lastax.push_back(ax); bad.push_back(0); return (int)go.size()-1; };
    newnode(-1); for(int s=0;s<189;s++){ int n=newnode(sa[s]); go[0][s]=n; }
    size_t npat=0;
    if(wp>0){ FILE* f=fopen(fn.c_str(),"r"); if(!f){ perror("open"); exit(1); } char line[1024];
      while(fgets(line,sizeof line,f)){ int w,L; if(sscanf(line,"%d %d",&w,&L)!=2||w>wp) continue; char* p=strchr(line,'|')+1; vector<int> y; for(int i=0;i<L;i++) y.push_back((int)strtol(p,&p,10));
        int cur=0; for(int s:y){ if(go[cur][s]<0){ int n=newnode(sa[s]); go[cur][s]=n; } cur=go[cur][s]; } bad[cur]=1; npat++; } fclose(f); }
    int NS=go.size(); deque<int> q; for(int s=0;s<189;s++){ q.push_back(go[0][s]); }
    while(!q.empty()){ int u=q.front(); q.pop_front(); if(bad[fail[u]]) bad[u]=1;
      for(int s=0;s<189;s++){ int v=go[u][s]; if(v>=0){ fail[v]=go[fail[u]][s]; q.push_back(v); } else go[u][s]=go[fail[u]][s]; } }
    vector<int> cls(NS); for(int u=0;u<NS;u++) cls[u]=bad[u]?-1:(u==0?0:1); int ncl=2;
    auto tr=[&](int u,int s){ if(u!=0&&sa[s]==lastax[u]) return -1; int v=go[u][s]; return bad[v]?-1:cls[v]; };
    while(true){ map<vector<int>,int> M; vector<int> nc(NS,-1); for(int u=0;u<NS;u++){ if(bad[u]) continue; vector<int> k(190); k[189]=cls[u]; for(int s=0;s<189;s++) k[s]=tr(u,s); auto it=M.find(k); if(it==M.end()) it=M.insert({k,(int)M.size()}).first; nc[u]=it->second; } int n=M.size(); cls=nc; if(n==ncl) break; ncl=n; }
    int root=cls[0]; if(root!=0) abort(); vector<int> repn(ncl,-1); for(int u=0;u<NS;u++) if(!bad[u]&&repn[cls[u]]<0) repn[cls[u]]=u;
    { Auto A; A.NS=ncl; A.in.assign(ncl,{}); A.ntr=0; for(int c=0;c<ncl;c++) for(int s=0;s<189;s++){ int v=tr(repn[c],s); if(v>=0){ A.in[v].push_back({c,s}); A.ntr++; } }
      fprintf(stderr,"automaton WP=%d: patterns %zu, states %d -> minimal %d, transitions %zu\n",wp,npat,NS,ncl,A.ntr); if(getenv("DRY")) return A; return A; }
    Auto A; A.NS=NS; A.lastax=lastax; A.in.assign(NS,{}); A.ntr=0;
    for(int u=0;u<NS;u++){ if(bad[u]) continue; for(int s=0;s<189;s++){ if(u!=0 && sa[s]==lastax[u]) continue; int v=go[u][s]; if(bad[v]) continue; A.in[v].push_back({u,s}); A.ntr++; } }
    fprintf(stderr,"automaton WP=%d: patterns %zu, states %d, transitions %zu\n",wp,npat,NS,A.ntr); return A; };
  int L=3;
  auto run=[&](const Auto& A, vector<vector<double>>& cum, vector<double>& tot)->void{ // cum[d][q] cumulative <= d, for d>=Dmax-3
    const double SC=1.0/20.5; vector<vector<float>> C(L+1, vector<float>((size_t)A.NS*NQ,0.f)); C[0][(size_t)0*NQ+0]=1.0;
    vector<double> acc(NQ,0.0); acc[0]=1.0; cum.assign(Dmax+1,{}); tot.assign(Dmax+1,0); tot[0]=1;
    for(int d=1;d<=Dmax;d++){ auto& cd=C[d%(L+1)]; fill(cd.begin(),cd.end(),0.f);
      #pragma omp parallel for schedule(dynamic,1)
      for(int v=0;v<A.NS;v++){ float* out=&cd[(size_t)v*NQ]; static thread_local vector<double> buf; buf.assign(NQ,0.0); double* dst=buf.data();
        for(auto& e: A.in[v]){ int u=e[0], s=e[1], k=sc[s]; if(k>d) continue; if(d-k>0 && u==0) continue; const float* src=&C[(d-k)%(L+1)][(size_t)u*NQ]; const double pk=pow(SC,k); const int* as=actS[s].data();
          for(int q=0;q<NQ;q++){ double x=src[q]; dst[as[q]]+=x*pk; } } for(int q=0;q<NQ;q++) out[q]=(float)dst[q]; }
      // root state only holds the empty word (d=0); fiber totals
      vector<double> fib(NQ,0.0);
      for(int v=0;v<A.NS;v++){ const float* r=&cd[(size_t)v*NQ]; for(int q=0;q<NQ;q++) fib[q]+=r[q]; }
      double t=0; const double un=pow(1/SC,d); for(int q=0;q<NQ;q++){ fib[q]*=un; acc[q]+=fib[q]; t+=fib[q]; } tot[d]=t;
      if(d>=Dmax-3) cum[d]=acc; }
  };
  Auto A0=build(0), A1=build(WP);
  if(getenv("DRY")) return 0;
  vector<vector<double>> U,P; vector<double> tu,tp; run(A0,U,tu); run(A1,P,tp);
  if(getenv("DUMP")){ FILE* f=fopen(getenv("DUMP"),"wb"); int n=NQ; fwrite(&n,4,1,f); fwrite(qcode.data(),4,NQ,f); fwrite(U[Dmax].data(),8,NQ,f); fwrite(P[Dmax].data(),8,NQ,f); fclose(f); }
  printf("metric %s, quotient %s (%d states), patterns weight <= %d, automaton states %d / %d\n",metric.c_str(),quot.c_str(),NQ,WP,A0.NS,A1.NS);
  for(int d=1;d<=Dmax;d++) printf("d=%d A_d=%.12e T_d=%.12e\n",d,tu[d],tp[d]);
  for(int D=Dmax-3; D<=Dmax; D++){ const auto& u=U[D]; const auto& p=P[D]; double su=0,sp=0; for(int q=0;q<NQ;q++){ su+=u[q]; sp+=p[q]; }
    double g=sp/su; vector<int> idx(NQ); iota(idx.begin(),idx.end(),0); sort(idx.begin(),idx.end(),[&](int a,int b){ return u[a]<u[b]; });
    printf("\nD=%d: cumulative words, unpruned %.6e, pruned %.6e, global pruned/unpruned %.6f\n",D,su,sp,g);
    printf("  fiber with fewest unpruned words: unpruned/mean %.6f, pruned/mean %.6f, pruned/unpruned %.6f (= %.4f x global)\n",u[idx[0]]*NQ/su,p[idx[0]]*NQ/su,p[idx[0]]/u[idx[0]],p[idx[0]]/u[idx[0]]/g);
    int k1=max(1,NQ/100); double a=0,b=0; for(int i=0;i<k1;i++){ a+=u[idx[i]]; b+=p[idx[i]]; } double c=0,e=0; for(int i=NQ-k1;i<NQ;i++){ c+=u[idx[i]]; e+=p[idx[i]]; }
    printf("  lowest 1%% of fibers (%d): pruned/unpruned %.6f (= %.4f x global); highest 1%%: %.6f (= %.4f x global)\n",k1,b/a,b/a/g,e/c,e/c/g);
    double mn=1e9,mx=0; for(int q=0;q<NQ;q++) if(u[q]>0){ mn=min(mn,p[q]/u[q]); mx=max(mx,p[q]/u[q]); } printf("  per-fiber pruned/unpruned range [%.6f, %.6f]\n",mn,mx);
    { const double N=7401196841564901869874093974498574336000000000.0; int qu=0,qp=0; for(int q=0;q<NQ;q++){ if(u[q]<u[qu]) qu=q; if(p[q]<p[qp]) qp=q; }
      printf("  counting-bound ratio min_c(count_c)*NQ/N (equal classes): unpruned %.6f (class %d), pruned %.6f (class %d); product of separate gains %.6f; joint/product %.6f\n",
        u[qu]*NQ/N,qu,p[qp]*NQ/N,qp,(u[qu]*NQ/N)*(sp/su),(p[qp]*NQ/N)/((u[qu]*NQ/N)*(sp/su))); } }
  return 0;
}
