// CLAUDE_EXP_012: exact coset-collision testbed ("toy" Schreier graphs of the 4x4x4).
//
// Labeled level X: (permutation of the 7 non-anchor corner cubies) x (ordered slots of the 4
// centre stickers of one colour, labeled 0..3).  Coloured level Y: the same with the 4 slots
// unordered.  X -> Y is 24-to-1 (relabeling), exactly as G -> positions is |H|-to-1 in the real
// problem.  Both are Schreier graphs of the anchored 4x4x4 group with OBTM or BTM costs.
// Everything is computed exactly up to saturation:
//   * sphere sizes of X and Y (Y-distance = min over the 24 lifts);
//   * for every radius D the multiplicity m_y(D) = #{lifts x of y with d_X(x) <= D},
//     its histogram, the binomial moments S_k(D) = sum_y C(m_y(D),k), Bonferroni bounds
//     of every order, and the random-projection prediction (independent lifts per corner fiber);
//   * the alternating-word counting bound for the eccentricity of Y.
// Usage: toy OBTM|BTM COLOUR(0..5)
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
static double lgamma_c(int n,int k){ if(k<0||k>n) return -INFINITY; return lgamma(n+1.0)-lgamma(k+1.0)-lgamma(n-k+1.0); }
int main(int argc,char**argv){
  if(argc<3){ fprintf(stderr,"usage: toy OBTM|BTM COLOUR\n"); return 2; }
  string metric=argv[1]; int COL=atoi(argv[2]); bool ob=metric=="OBTM"; if(!ob && metric!="BTM") return 2;
  buildStickers(); buildPieces();
  State Q[3][4]; for(int a=0;a<3;a++) for(int j=0;j<4;j++) Q[a][j]=layerTurn(a,j);
  State I=ident();
  vector<array<int,4>> gens;
  for(int l=0;l<4;l++) for(int h=l;h<4;h++){ if(l==0&&h==3) continue; if(ob&&!(l==0||h==3)) continue;
    for(int t=1;t<4;t++){ array<int,4> e{}; for(int j=l;j<=h;j++) e[j]=t; gens.push_back(e);} }
  int cost[64]; fill_n(cost,64,-1); cost[0]=0; vector<int> bq{0};
  for(size_t i=0;i<bq.size();i++){ int x=bq[i]; for(auto&e:gens){ int c=x&3,b=(x>>2)&3,a=(x>>4)&3;
      int y=((c+e[1]-e[0]+8)&3)+4*((b+e[2]-e[0]+8)&3)+16*((a+e[3]-e[0]+8)&3); if(cost[y]<0){cost[y]=cost[x]+1;bq.push_back(y);} } }
  State syl[189]; int sc[189], sa[189]; int srow[4]={0};
  for(int a=0;a<3;a++) for(int code=1;code<64;code++){ int i=63*a+code-1; int c=code&3,b=(code>>2)&3,a3=(code>>4)&3;
    State t=I; for(int k=0;k<c;k++) t=compose(t,Q[a][1]); for(int k=0;k<b;k++) t=compose(t,Q[a][2]); for(int k=0;k<a3;k++) t=compose(t,Q[a][3]);
    syl[i]=t; sc[i]=cost[code]; sa[i]=a; if(a==0) srow[cost[code]]++; }
  // corner permutation quotient (as in EXP_011)
  vector<int> slotF[8]; for(int t=0;t<24;t++) slotF[cornerPiece[t]].push_back(t);
  auto qof=[&](const State& s)->int{ int p[7]; for(int j=1;j<8;j++) p[j-1]=cornerPiece[s.c[slotF[j][0]]]-1; return lehmer7(p); };
  unordered_map<int,int> qid; vector<State> rep; qid[qof(I)]=0; rep.push_back(I);
  vector<array<int,189>> act;
  for(size_t i=0;i<rep.size();i++){ array<int,189> row; for(int s=0;s<189;s++){ State t=compose(rep[i],syl[s]); int c=qof(t); auto it=qid.find(c);
      if(it==qid.end()){ int n=rep.size(); qid[c]=n; rep.push_back(t); row[s]=n; } else row[s]=it->second; } act.push_back(row); }
  const int NP=rep.size(); if(NP!=5040){ fprintf(stderr,"corner permutation quotient has %d states\n",NP); return 1; }
  // centre stickers of colour COL; slot action: sticker in slot j moves to slot slotAct[s][j]
  vector<int> trk; for(int i=0;i<24;i++) if(centerColor[i]==COL) trk.push_back(i); if(trk.size()!=4) abort();
  int slotAct[189][24]; for(int s=0;s<189;s++) for(int i=0;i<24;i++) slotAct[s][syl[s].z[i]]=i;
  // well-definedness check on random full states
  { mt19937_64 rng(5); long ch=0; for(int r=0;r<20000;r++){ State st=I; int q=0; int sl[4]; for(int j=0;j<4;j++) sl[j]=trk[j];
      for(int k=0;k<30;k++){ int s=rng()%189; st=compose(st,syl[s]); q=act[q][s]; for(int j=0;j<4;j++) sl[j]=slotAct[s][sl[j]];
        if(qid.at(qof(st))!=q) abort(); for(int j=0;j<4;j++) if(st.z[sl[j]]!=trk[j]){ fprintf(stderr,"slot tracking wrong\n"); abort(); } ch++; } }
    fprintf(stderr,"action checks: %ld OK\n",ch); }
  // labeled index: p*24^4 + s0*13824 + s1*576 + s2*24 + s3
  const size_t B4=331776, NX=(size_t)NP*B4;
  vector<uint8_t> dist(NX,255);
  auto xidx=[&](int p,const int* sl)->size_t{ return (size_t)p*B4 + sl[0]*13824 + sl[1]*576 + sl[2]*24 + sl[3]; };
  { int sl[4]; for(int j=0;j<4;j++) sl[j]=trk[j]; dist[xidx(0,sl)]=0; }
  vector<size_t> sphX; int maxd=0;
  for(int d=0; ; d++){
    size_t cnt=0;
    #pragma omp parallel for schedule(dynamic,1) reduction(+:cnt)
    for(int p=0;p<NP;p++){ const size_t base=(size_t)p*B4;
      for(size_t o=0;o<B4;o++){ if(dist[base+o]!=d) continue; cnt++;
        int sl[4]={(int)(o/13824),(int)(o/576%24),(int)(o/24%24),(int)(o%24)};
        for(int s=0;s<189;s++){ int nd=d+sc[s]; int np=act[p][s]; int ns[4]; for(int j=0;j<4;j++) ns[j]=slotAct[s][sl[j]];
          uint8_t* t=&dist[xidx(np,ns)]; uint8_t cur=__atomic_load_n(t,__ATOMIC_RELAXED);
          while(cur>nd && !__atomic_compare_exchange_n(t,&cur,(uint8_t)nd,false,__ATOMIC_RELAXED,__ATOMIC_RELAXED)){} } } }
    if(cnt==0 && d>maxd+3) break;
    sphX.push_back(cnt); if(cnt) maxd=d;
  }
  sphX.resize(maxd+1);
  size_t reachX=0; for(auto v: sphX) reachX+=v;
  // coloured states: p * 10626 + rank of the 4-set (colex)
  auto C=[&](int n,int k)->long{ if(k<0||k>n) return 0; long r=1; for(int i=0;i<k;i++) r=r*(n-i)/(i+1); return r; };
  const long NY4=C(24,4); const size_t NY=(size_t)NP*NY4;
  printf("metric %s, tracked colour %d, corner-permutation quotient %d states\n",metric.c_str(),COL,NP);
  printf("labeled states reached %zu of %zu (5040*24*23*22*21 = %zu), labeled eccentricity %d\n",reachX,(size_t)NP*255024,(size_t)NP*255024,maxd);
  // per coloured state: the sorted distances of its 24 lifts; accumulate histograms m_y(D)
  int Dmax=maxd; vector<vector<unsigned long long>> hist(Dmax+1, vector<unsigned long long>(25,0));
  vector<unsigned long long> sphY(Dmax+1,0);
  // per corner fiber and radius: number of labeled states within D (for the random-projection model)
  vector<vector<unsigned long long>> fibX(NP, vector<unsigned long long>(Dmax+1,0));
  // lift-distance structure: joint counts of (d_Y, number of lifts at exactly d_Y, number within d_Y+1)
  vector<vector<unsigned long long>> atMin(Dmax+1, vector<unsigned long long>(25,0));
  #pragma omp parallel
  { vector<vector<unsigned long long>> h(Dmax+1, vector<unsigned long long>(25,0)), am(Dmax+1, vector<unsigned long long>(25,0)); vector<unsigned long long> sy(Dmax+1,0);
    #pragma omp for schedule(dynamic,8)
    for(int p=0;p<NP;p++){
      vector<unsigned long long> fx(Dmax+1,0);
      for(int a=0;a<24;a++) for(int b=a+1;b<24;b++) for(int c=b+1;c<24;c++) for(int e=c+1;e<24;e++){
        int set4[4]={a,b,c,e}; int dl[24]; int n=0; int perm[4]={0,1,2,3};
        do { int sl[4]; for(int j=0;j<4;j++) sl[j]=set4[perm[j]]; dl[n++]=dist[xidx(p,sl)]; } while(next_permutation(perm,perm+4));
        sort(dl,dl+24); if(dl[0]==255) continue; int dy=dl[0]; sy[dy]++;
        int k0=0; while(k0<24 && dl[k0]==dy) k0++; am[dy][k0]++;
        int idx=0; for(int D=0;D<=Dmax;D++){ while(idx<24 && dl[idx]<=D) idx++; h[D][idx]++; }
        for(int j=0;j<24;j++) if(dl[j]!=255) for(int D=dl[j];D<=Dmax;D++) fx[D]++; }
      fibX[p]=fx; }
    #pragma omp critical
    { for(int D=0;D<=Dmax;D++){ sphY[D]+=sy[D]; for(int m=0;m<=24;m++){ hist[D][m]+=h[D][m]; atMin[D][m]+=am[D][m]; } } } }
  // alternating word counts A_d (exact) for the counting bound
  vector<long double> Aw(Dmax+4,0); Aw[0]=1; int Lc=3;
  for(int d=1;d<(int)Aw.size();d++){ long double t=0; for(int k=1;k<=min(d,Lc);k++) t+=(long double)(2+(k==d))*srow[k]*Aw[d-k]; Aw[d]=t; }
  printf("coloured states: %zu (5040*C(24,4)); reached %llu\n",NY,(unsigned long long)accumulate(sphY.begin(),sphY.end(),0ULL));
  printf("\nD | sphere X | ball X | sphere Y | ball Y | ball X/|Y| | words<=D/|Y| | ball Y/|Y|  random-projection prediction (per corner fiber) | ratio\n");
  unsigned long long bX=0,bY=0; long double wc=0;
  for(int D=0;D<=Dmax;D++){ bX+=sphX[D]; bY+=sphY[D]; wc+=Aw[D];
    long double pred=0; for(int p=0;p<NP;p++){ long double q=(long double)fibX[p][D]/255024.0L; pred+=(long double)NY4*(1-powl(1-q,24)); }
    printf("%d | %zu | %llu | %llu | %llu | %.6f | %.4Le | %.6f | %.1Lf | %.6Lf\n",D,sphX[D],bX,sphY[D],bY,(double)bX/NY,wc/(long double)NY,(double)bY/NY,pred,(long double)bY/pred); }
  // Bonferroni bounds from the exact binomial moments
  printf("\nBonferroni: S_k(D) = sum_y C(m_y(D),k); U_r = sum_{k<=r} (-1)^{k+1} S_k (upper bound on |ball Y| for odd r, lower for even r)\n");
  for(int D=0;D<=Dmax;D++){ unsigned long long truth=0; for(int m=1;m<=24;m++) truth+=hist[D][m]; if(truth<1000) continue;
    printf("D=%d ball Y %llu | mean multiplicity over Y %.4f |",D,truth,(double)[&]{ unsigned long long s=0; for(int m=0;m<=24;m++) s+=hist[D][m]*m; return s; }()/NY);
    long double U=0; for(int r=1;r<=11;r++){ long double Sk=0; for(int m=r;m<=24;m++) Sk+=(long double)hist[D][m]*expl(lgamma_c(m,r)); U+= (r%2?1:-1)*Sk; printf(" U%d/truth=%.4Lf",r,U/truth); } printf("\n"); }
  printf("\nmultiplicity histograms m_y(D) over all coloured states (m = 0..24):\n");
  for(int D=0;D<=Dmax;D++){ printf("D=%d:",D); for(int m=0;m<=24;m++) printf(" %llu",hist[D][m]); printf("\n"); }
  printf("\nnumber of lifts attaining d_Y(y), by d_Y (k = 1..24):\n");
  for(int D=0;D<=Dmax;D++){ unsigned long long t=0; for(int k=1;k<=24;k++) t+=atMin[D][k]; if(!t) continue; printf("d_Y=%d (%llu states):",D,t); for(int k=1;k<=24;k++) if(atMin[D][k]) printf(" %d:%llu",k,atMin[D][k]); printf("\n"); }
  return 0;
}
