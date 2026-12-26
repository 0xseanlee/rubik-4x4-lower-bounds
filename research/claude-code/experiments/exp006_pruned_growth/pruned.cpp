// CLAUDE_EXP_006: growth of the alternating syllable language avoiding a set R
// of minimal reducible words (CLAUDE_PROOF_001), by an Aho-Corasick automaton.
//
// Input: the *.minred.txt file of ball.cpp (lines "w L | y | w' L' | y'").
// Counts T_d = #{alternating words of weight exactly d with no factor in R}.
// For d <= W (the weight bound of R) T_d must equal the number g_d of
// distinct labeled-group elements at distance d (checked exactly with
// unsigned 128-bit integers against the values given on the command line).
// All d are counted exactly (two base-2^100 limbs); long double is printed alongside.
//
// Usage: pruned METRIC Wmax_pattern Dmax file [g_1 g_2 ... g_W]
//   Wmax_pattern: use only patterns of weight <= this value.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned __int128 u128;
// exact counts: value = hi*2^100 + lo, lo < 2^100 after normalisation.
// Between normalisations at most 189*states < 2^27 addends < 2^100 are summed, so lo < 2^127.
struct Big { u128 lo, hi; };
static const u128 B100=(u128)1<<100;
static inline void norm(Big& b){ b.hi+=b.lo>>100; b.lo&=B100-1; if(b.hi>>100){ fprintf(stderr,"overflow\n"); abort(); } }
static string bigs(Big b){ // decimal via repeated division by 10^9 on 50-bit limbs
  uint64_t l[4]={(uint64_t)(b.lo&(((u128)1<<50)-1)),(uint64_t)(b.lo>>50),(uint64_t)(b.hi&(((u128)1<<50)-1)),(uint64_t)(b.hi>>50)}; string s;
  while(l[0]|l[1]|l[2]|l[3]){ u128 r=0; for(int i=3;i>=0;i--){ u128 c=(r<<50)|l[i]; l[i]=(uint64_t)(c/1000000000u); r=c%1000000000u; } char t[16]; snprintf(t,16,"%09u",(unsigned)r); s=string(t)+s; }
  size_t p=s.find_first_not_of('0'); return p==string::npos? "0" : s.substr(p); }

int main(int argc,char**argv){
  if(argc<5){ fprintf(stderr,"usage\n"); return 2; }
  string metric=argv[1]; int WP=atoi(argv[2]), Dmax=atoi(argv[3]); string fn=argv[4];
  vector<u128> gref; for(int i=5;i<argc;i++) gref.push_back((u128)strtoull(argv[i],0,10));
  bool ob=metric=="OBTM";
  // residue costs (same construction as ball.cpp; codes c+4b+16a)
  vector<array<int,4>> gens;
  for(int l=0;l<4;l++) for(int h=l;h<4;h++){ if(l==0&&h==3) continue; if(ob&&!(l==0||h==3)) continue;
    for(int t=1;t<4;t++){ array<int,4> e{}; for(int j=l;j<=h;j++) e[j]=t; gens.push_back(e);} }
  int cost[64]; fill_n(cost,64,-1); cost[0]=0; vector<int> bq{0};
  for(size_t i=0;i<bq.size();i++){ int x=bq[i]; for(auto&e:gens){ int c=x&3,b=(x>>2)&3,a=(x>>4)&3;
      int y=((c+e[1]-e[0]+8)&3)+4*((b+e[2]-e[0]+8)&3)+16*((a+e[3]-e[0]+8)&3); if(cost[y]<0){cost[y]=cost[x]+1;bq.push_back(y);} } }
  int sc[189], sa[189]; for(int s=0;s<189;s++){ sa[s]=s/63; sc[s]=cost[s%63+1]; }
  // trie
  vector<array<int,189>> go; vector<int> fail, lastax; vector<char> bad;
  auto newnode=[&](int ax){ array<int,189> a; a.fill(-1); go.push_back(a); fail.push_back(0); lastax.push_back(ax); bad.push_back(0); return (int)go.size()-1; };
  newnode(-1);
  for(int s=0;s<189;s++){ int n=newnode(sa[s]); go[0][s]=n; }
  FILE* f=fopen(fn.c_str(),"r"); if(!f){ perror("open"); return 1; }
  char line[1024]; size_t npat=0; vector<size_t> byw(16,0);
  while(fgets(line,sizeof line,f)){
    int w,L; if(sscanf(line,"%d %d",&w,&L)!=2) continue; if(w>WP) continue;
    char* p=strchr(line,'|')+1; vector<int> y; for(int i=0;i<L;i++){ y.push_back((int)strtol(p,&p,10)); }
    int cur=0; for(int s:y){ if(go[cur][s]<0){ int n=newnode(sa[s]); go[cur][s]=n; } cur=go[cur][s]; }
    bad[cur]=1; npat++; byw[w]++; }
  fclose(f);
  int NS=go.size();
  fprintf(stderr,"patterns %zu, trie nodes %d\n",npat,NS);
  // BFS for failure links and full goto; propagate bad along failure links
  vector<int> order; order.reserve(NS); deque<int> q;
  for(int s=0;s<189;s++){ int n=go[0][s]; fail[n]=0; q.push_back(n); }
  while(!q.empty()){ int u=q.front(); q.pop_front(); order.push_back(u); if(bad[fail[u]]) bad[u]=1;
    for(int s=0;s<189;s++){ int v=go[u][s]; if(v>=0 && v!=0 && lastax[v]==sa[s] && fail[v]==0 && v>189){ }
      if(v>=0){ int fu=fail[u]; fail[v]=go[fu][s]; q.push_back(v); } else go[u][s]=go[fail[u]][s]; } }
  // note: depth-1 nodes keep fail=0; go[0][s] defined for all s.
  long nbad=0; for(int i=0;i<NS;i++) nbad+=bad[i];
  fprintf(stderr,"bad states %ld\n",nbad);
  // DP: exact (u128) for d <= dex, long double for all d
  int L=0; for(int s=0;s<189;s++) L=max(L,sc[s]);
  const int dex=Dmax; // exact for every d
  vector<vector<long double>> C(L+1, vector<long double>(NS,0)); vector<vector<Big>> E(L+1, vector<Big>(NS,Big{0,0}));
  C[0][0]=1; E[0][0]=Big{1,0};
  vector<long double> T(Dmax+1,0); vector<Big> TE(Dmax+1,Big{0,0}); T[0]=1; TE[0]=Big{1,0};
  // build compact transition lists (allowed, non-bad) per state
  // transitions grouped by syllable cost: ofs[(u*(L+1))+k] .. ofs[(u*(L+1))+k+1]
  vector<size_t> ofs((size_t)NS*(L+1)+1,0); vector<int> to; to.reserve((size_t)NS*130);
  for(int u=0;u<NS;u++){ for(int k=0;k<=L;k++){ ofs[(size_t)u*(L+1)+k]=to.size(); if(bad[u]||k==0) continue;
      for(int s=0;s<189;s++){ if(sc[s]!=k) continue; if(u!=0 && sa[s]==lastax[u]) continue; int v=go[u][s]; if(bad[v]) continue; to.push_back(v); } } }
  ofs[(size_t)NS*(L+1)]=to.size();
  { vector<array<int,189>>().swap(go); }
  fprintf(stderr,"transitions %zu\n",to.size());
  for(int d=1; d<=Dmax; d++){
    auto& cd=C[d%(L+1)]; fill(cd.begin(),cd.end(),0.0L); auto& ed=E[d%(L+1)]; if(d<=dex) fill(ed.begin(),ed.end(),Big{0,0});
    for(int k=1;k<=L && k<=d;k++){ auto& cp=C[(d-k)%(L+1)]; auto& ep=E[(d-k)%(L+1)];
      for(int u=0;u<NS;u++){ long double x=cp[u]; if(x==0) continue; size_t b=ofs[(size_t)u*(L+1)+k], e=ofs[(size_t)u*(L+1)+k+1];
        if(d<=dex){ const Big xe=ep[u]; for(size_t t=b;t<e;t++){ cd[to[t]]+=x; ed[to[t]].lo+=xe.lo; ed[to[t]].hi+=xe.hi; } }
        else for(size_t t=b;t<e;t++) cd[to[t]]+=x; } }
    long double s=0; Big se{0,0}; for(int u=0;u<NS;u++){ s+=cd[u]; norm(ed[u]); se.lo+=ed[u].lo; se.hi+=ed[u].hi; } norm(se);
    T[d]=s; TE[d]=se;
  }
  // canonical counts for comparison
  int srow[4]={0}; for(int s=0;s<63;s++) srow[sc[s]]++;
  vector<long double> A(Dmax+1); A[0]=1; for(int d=1;d<=Dmax;d++){ long double t=0; for(int k=1;k<=min(d,L);k++) t+=(2+(k==d))*srow[k]*A[d-k]; A[d]=t; }
  printf("metric %s, patterns of weight <= %d: %zu (", metric.c_str(), WP, npat); for(int w=1;w<=WP;w++) printf("%s%zu", w>1?", ":"", byw[w]); printf("), automaton states %d, transitions %zu\n", NS, to.size());
  long double cumT=0, cumA=0;
  for(int d=0; d<=Dmax; d++){ cumT+=T[d]; cumA+=A[d];
    printf("d=%d T_d=%.12Le A_d=%.12Le T/A=%.9Lf  ratio T_d/T_{d-1}=%.7Lf  cum T/cum A=%.9Lf", d, T[d], A[d], T[d]/A[d], d? T[d]/T[d-1]:0.0L, cumT/cumA);
    if(d<=dex) printf("  exact T_d=%s", bigs(TE[d]).c_str());
    if(d>=1 && d<=(int)gref.size()){ bool ok = TE[d].hi==0 && TE[d].lo==gref[d-1]; printf("  [g_d check %s]", ok?"OK":"MISMATCH"); if(!ok){ printf("\n"); return 3; } }
    printf("\n"); }
  Big ce{0,0}; for(int d=0;d<=Dmax;d++){ ce.lo+=TE[d].lo; ce.hi+=TE[d].hi; norm(ce); if(d>=28) printf("exact cum T_{<=%d}=%s\n",d,bigs(ce).c_str()); }
  return 0;
}
