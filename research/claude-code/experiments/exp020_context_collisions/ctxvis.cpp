// CLAUDE_EXP_020: visible collisions of the labeled ball in arbitrary contexts.
//
// Input: the least words of the labeled ball B(W) written by exp004/ball.cpp (*.least.bin, in
// the order of CLAUDE_PROOF_001). Two least words y_i, y_j give the same visible position after
// any prefix u iff their corner and wing parts agree and kappa(sigma_i(p)) = kappa(sigma_j(p))
// for every centre place p, where sigma = centre part of ev(y) (place -> label) and
// kappa = colour of the label at each place after u (the context).  Equivalently the pure-centre
// element tau = sigma_j o sigma_i^{-1} preserves kappa.
// Part 1: every pure-centre tau = g_j g_i^{-1} with g_i, g_j in B(W) and its least cost bound
//         wt_i + wt_j (exact for cost <= Cexact, see README), with the subset preserving the
//         solved colouring (Gemini's H_C).
// Part 2: for M uniformly random contexts kappa (and the solved one), the number of least words
//         of each weight that are visibly reducible in that context, and of those whose
//         first-syllable suffix and last-syllable prefix are not ("minimal").
// Usage: ctxvis OBTM|BTM W least.bin M seed   (M <= 0: part 1 only)
#include <bits/stdc++.h>
using namespace std;
typedef unsigned __int128 u128;
#include "model.inc"
static unordered_map<uint64_t,uint32_t>* WIDX=nullptr;
static int cost[64]; static State syl[189]; static int sylCost[189], sylAx[189];
static inline int wlen(uint64_t w){ int n=0; while(w){ n++; w>>=8; } return n; }
static inline int wsyl(uint64_t w,int i){ return (int)((w>>(8*i))&255)-1; }
static int wweight(uint64_t w){ int t=0; for(int i=0,n=wlen(w);i<n;i++) t+=sylCost[wsyl(w,i)]; return t; }
static State replay(uint64_t w){ State s=ident(); for(int i=0,n=wlen(w);i<n;i++) s=compose(s,syl[wsyl(w,i)]); return s; }
static uint64_t cwhash(const State& s){ uint64_t h=0x12345; for(int i=0;i<24;i++) h=(h^s.c[i])*0x100000001B3ULL; for(int i=0;i<48;i++) h=(h^s.w[i])*0x100000001B3ULL; h^=h>>31; h*=0x9E3779B97F4A7C15ULL; h^=h>>29; return h; }
static bool cweq(const State& a,const State& b){ return !memcmp(a.c,b.c,24)&&!memcmp(a.w,b.w,48); }
int main(int argc,char**argv){
  if(argc<6){ fprintf(stderr,"usage: ctxvis OBTM|BTM W least.bin M seed\n"); return 2; }
  string metric=argv[1]; int W=atoi(argv[2]); string fn=argv[3]; int M=atoi(argv[4]); uint64_t seed=strtoull(argv[5],0,10);
  bool ob=metric=="OBTM"; if(!ob && metric!="BTM") return 2;
  buildStickers(); buildPieces();
  State Q[3][4]; for(int a=0;a<3;a++) for(int j=0;j<4;j++) Q[a][j]=layerTurn(a,j);
  State I=ident();
  vector<array<int,4>> gens;
  for(int l=0;l<4;l++) for(int h=l;h<4;h++){ if(l==0&&h==3) continue; if(ob&&!(l==0||h==3)) continue;
    for(int t=1;t<4;t++){ array<int,4> e{}; for(int j=l;j<=h;j++) e[j]=t; gens.push_back(e);} }
  fill_n(cost,64,-1); cost[0]=0; vector<int> bq{0};
  for(size_t i=0;i<bq.size();i++){ int x=bq[i]; for(auto&e:gens){ int c=x&3,b=(x>>2)&3,a=(x>>4)&3;
      int y=((c+e[1]-e[0]+8)&3)+4*((b+e[2]-e[0]+8)&3)+16*((a+e[3]-e[0]+8)&3); if(cost[y]<0){cost[y]=cost[x]+1;bq.push_back(y);} } }
  int Lc=0; for(int x=1;x<64;x++) Lc=max(Lc,cost[x]);
  for(int a=0;a<3;a++) for(int code=1;code<64;code++){ int i=63*a+code-1; int c=code&3,b=(code>>2)&3,a3=(code>>4)&3;
    State t=I; for(int k=0;k<c;k++) t=compose(t,Q[a][1]); for(int k=0;k<b;k++) t=compose(t,Q[a][2]); for(int k=0;k<a3;k++) t=compose(t,Q[a][3]);
    syl[i]=t; sylCost[i]=cost[code]; sylAx[i]=a; }
  // least words
  FILE* f=fopen(fn.c_str(),"rb"); if(!f){ perror("open"); return 1; }
  fseek(f,0,SEEK_END); size_t n=ftell(f)/8; fseek(f,0,SEEK_SET); vector<uint64_t> word(n); if(fread(word.data(),8,n,f)!=n) return 1; fclose(f);
  vector<uint8_t> wt(n); vector<size_t> gk(W+1,0);
  #pragma omp parallel for
  for(size_t i=0;i<n;i++) wt[i]=wweight(word[i]);
  for(size_t i=0;i<n;i++){ if(wt[i]>W){ fprintf(stderr,"weight > W\n"); return 1; } gk[wt[i]]++; if(i && (wt[i]<wt[i-1])){ fprintf(stderr,"not in weight order\n"); return 1; } }
  fprintf(stderr,"least words %zu, max syllable cost %d\n",n,Lc);
  vector<pair<uint64_t,uint32_t>> hv(n);
  #pragma omp parallel for
  for(size_t i=0;i<n;i++){ State s=replay(word[i]); hv[i]={cwhash(s),(uint32_t)i}; }
  sort(hv.begin(),hv.end());
  // exact groups (size >= 2) of equal corner+wing part
  vector<vector<uint32_t>> grp; size_t falsehash=0;
  for(size_t a=0;a<n;){ size_t b=a; while(b<n && hv[b].first==hv[a].first) b++;
    if(b-a>=2){ vector<pair<State,vector<uint32_t>>> cls; for(size_t t=a;t<b;t++){ State s=replay(word[hv[t].second]); bool put=false;
        for(auto& c:cls) if(cweq(c.first,s)){ c.second.push_back(hv[t].second); put=true; break; } if(!put) cls.push_back({s,{hv[t].second}}); }
      if(cls.size()>1) falsehash++;
      for(auto& c:cls) if(c.second.size()>=2){ sort(c.second.begin(),c.second.end()); grp.push_back(c.second); } }
    a=b; }
  { vector<pair<uint64_t,uint32_t>>().swap(hv); }
  size_t members=0, pairs=0, maxg=0; for(auto& g:grp){ members+=g.size(); pairs+=g.size()*(g.size()-1)/2; maxg=max(maxg,g.size()); }
  printf("metric %s W=%d: least words %zu; corner+wing groups of size >= 2: %zu (members %zu, unordered pairs %zu, largest %zu; hash buckets with >1 group %zu)\n",metric.c_str(),W,n,grp.size(),members,pairs,maxg,falsehash);
  // member data
  unordered_map<uint32_t,pair<uint32_t,uint32_t>> where; // index -> (group, position)
  vector<vector<array<uint8_t,24>>> sig(grp.size());
  for(size_t g=0;g<grp.size();g++){ for(size_t t=0;t<grp[g].size();t++){ State s=replay(word[grp[g][t]]); array<uint8_t,24> z; memcpy(z.data(),s.z,24); sig[g].push_back(z); where[grp[g][t]]={(uint32_t)g,(uint32_t)t}; } }
  // ---- part 1: pure-centre elements tau = sigma_j o sigma_i^{-1}
  int Cexact=2*W-Lc+1; // every element of cost <= Cexact splits into two parts of weight <= W (README)
  map<array<uint8_t,24>,int> tauCost;
  for(size_t g=0;g<grp.size();g++){ auto& G=grp[g]; for(size_t i=0;i<G.size();i++){ array<uint8_t,24> inv; for(int p=0;p<24;p++) inv[sig[g][i][p]]=p;
      for(size_t j=0;j<G.size();j++){ if(i==j) continue; array<uint8_t,24> tau; for(int q=0;q<24;q++) tau[q]=sig[g][j][inv[q]];
        int c=wt[G[i]]+wt[G[j]]; if(c>Cexact) continue; auto it=tauCost.find(tau); if(it==tauCost.end()) tauCost[tau]=c; else it->second=min(it->second,c); } } }
  map<int,array<size_t,2>> byc; map<pair<int,string>,size_t> ctype;
  for(auto& [tau,c]:tauCost){ bool pres=true; for(int q=0;q<24;q++) if(centerColor[tau[q]]!=centerColor[q]) pres=false; byc[c][0]++; if(pres) byc[c][1]++;
    if(c<=Cexact){ vector<int> cyc; bool seen[24]={0}; for(int q=0;q<24;q++) if(!seen[q]){ int l=0,x=q; while(!seen[x]){seen[x]=1;x=tau[x];l++;} if(l>1) cyc.push_back(l);} sort(cyc.rbegin(),cyc.rend());
      string s; for(int l:cyc) s+=to_string(l)+"."; ctype[{c,s+(pres?" colour-preserving":"")}]++; } }
  printf("pure-centre elements tau != 1 of cost <= %d (exact: minimum of wt_i+wt_j over all pairs):\n",Cexact);
  for(auto& [c,v]:byc) printf("  cost %d: %zu elements, of which preserve the solved colouring (H_C): %zu\n",c,v[0],v[1]);
  for(auto& [k,v]:ctype) printf("    cost %d cycle type %s: %zu\n",k.first,k.second.c_str(),v);
  fflush(stdout); if(M<=0) return 0;
  // ---- part 2: contexts
  vector<int> base(24); for(int q=0;q<24;q++) base[q]=centerColor[q];
  auto evalCtx=[&](const array<uint8_t,24>& kap, vector<double>& red, vector<double>& mred){
    // visible reducibility inside each group under context kap
    red.assign(W+1,0); mred.assign(W+1,0);
    auto key=[&](size_t g,size_t t,const array<uint8_t,24>& k)->u128{ u128 v=0; for(int p=0;p<24;p++) v=v*8+k[sig[g][t][p]]; return v; };
    auto isRed=[&](uint32_t idx,const array<uint8_t,24>& k)->bool{ auto it=where.find(idx); if(it==where.end()) return false; auto [g,t]=it->second; u128 me=key(g,t,k);
      for(size_t u=0;u<t;u++) if(key(g,u,k)==me) return true; return false; };
    for(size_t g=0;g<grp.size();g++){ auto& G=grp[g]; vector<u128> ks(G.size()); for(size_t t=0;t<G.size();t++) ks[t]=key(g,t,kap);
      for(size_t t=1;t<G.size();t++){ bool r=false; for(size_t u=0;u<t&&!r;u++) if(ks[u]==ks[t]) r=true; if(!r) continue;
        int k=wt[G[t]]; red[k]++;
        // minimality: prefix (drop last syllable) in the same context, suffix (drop first) in the context after the first syllable
        uint64_t w=word[G[t]]; int L=wlen(w); if(L<2){ mred[k]++; continue; }
        uint64_t pre=w & ((L-1)>=8?~0ULL:((1ULL<<(8*(L-1)))-1)); uint64_t suf=w>>8;
        // locate prefix and suffix among the least words via the group index of their (corner,wing) part
        bool pr=false, sr=false;
        for(int side=0;side<2;side++){ uint64_t x= side? suf:pre;
          array<uint8_t,24> kk=kap; if(side){ int s1=wsyl(w,0); for(int q=0;q<24;q++) kk[q]=kap[syl[s1].z[q]]; }
          auto jt=WIDX->find(x); if(jt==WIDX->end()) continue;   // not in a group: never visibly reducible
          if(isRed(jt->second,kk)){ if(side) sr=true; else pr=true; } }
        if(!pr && !sr) mred[k]++; } } };
  // word -> index for group members only (prefixes/suffixes outside groups are never visibly reducible)
  static unordered_map<uint64_t,uint32_t> widx; for(size_t g=0;g<grp.size();g++) for(uint32_t i:grp[g]) widx[word[i]]=i;
  WIDX=&widx;
  vector<double> r0,m0; array<uint8_t,24> solved; for(int q=0;q<24;q++) solved[q]=base[q]; evalCtx(solved,r0,m0);
  printf("solved context: visibly reducible least words by weight (compare g_w - vis_w of EXP_004):"); for(int k=1;k<=W;k++) printf(" w%d:%.0f",k,r0[k]); printf("\n   minimal:"); for(int k=1;k<=W;k++) printf(" w%d:%.0f",k,m0[k]); printf("\n");
  vector<vector<double>> R(M),MR(M);
  #pragma omp parallel for schedule(dynamic,1)
  for(int m=0;m<M;m++){ mt19937_64 rng(seed*1000003ULL+m); array<uint8_t,24> kap; vector<int> b=base; shuffle(b.begin(),b.end(),rng); for(int q=0;q<24;q++) kap[q]=b[q]; evalCtx(kap,R[m],MR[m]); }
  printf("random contexts (M=%d, uniform colourings, seed %llu): mean per weight (fraction of g_w, standard error)\n",M,(unsigned long long)seed);
  for(int k=1;k<=W;k++){ double s=0,s2=0,ms=0,ms2=0; for(int m=0;m<M;m++){ s+=R[m][k]; s2+=R[m][k]*R[m][k]; ms+=MR[m][k]; ms2+=MR[m][k]*MR[m][k]; }
    double mu=s/M, se=sqrt(max(0.0,s2/M-mu*mu)/M), mmu=ms/M, mse=sqrt(max(0.0,ms2/M-mmu*mmu)/M);
    printf("  w%d: g_w %zu  visibly reducible %.2f +- %.2f (%.3e)  minimal %.2f +- %.2f (%.3e)\n",k,gk[k],mu,se,mu/gk[k],mmu,mse,mmu/gk[k]); }
  return 0;
}
