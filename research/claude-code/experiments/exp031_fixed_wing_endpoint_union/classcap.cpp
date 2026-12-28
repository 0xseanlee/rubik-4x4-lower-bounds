// Fixed wing endpoint, union over path classes.  Class = (all complete C syllables incl. lifts, six wing-ring phases of every I gap).
// capacity cap(c) = number of canonical words of cost <= 30 in the class (an upper bound for its number of centre outputs).
// For a corner state q: lambda = words/(24! Z).  From exact samples of words at q:
//   classes per position = lambda E[1/cap];  best truncated union bound = lambda E[min(1, Z/cap)];  heavy classes per wing endpoint = lambda Z E[1(cap>=kappa)/cap].
#include "c31.h"
static const D ZC=3246670537110000.0; // 24!/4!^6
typedef vector<D> Poly;
// inner syllables: axis a, phases (t1,t2) != 0 of the two rings of axis a, cost
struct IS{int a,p,c;}; static vector<IS> is_;
static vector<vector<D>> cnt[4]; // cnt[aL][c][k*3+last] number of I-words of cost c, phase k (12 bits), first axis != aL, last axis
static const int MC=19;
int main(int n,char**v){ long N=atol(v[1]); int seed=atoi(v[2]); loadsyl();corners();dp(30,true); u32 e0=E0(); const D F=2014391545704297545527166474649600000000.0;
 // inner part of a syllable: order of Ts in dump.py: t=(t1,t2,t3) lexicographic without 0 -> index within axis
 vector<array<int,3>> Tt; for(int a=0;a<4;a++)for(int b=0;b<4;b++)for(int c=0;c<4;c++)if(a||b||c)Tt.push_back({a,b,c}); for(size_t i=0;i<S.size();i++){auto&t=Tt[i%63]; if(t[2]!=S[i].r){puts("order");return 1;} if(S[i].r==0)is_.push_back({S[i].a,(int)((t[0]*4+t[1])<<(4*S[i].a)),S[i].c});}
 auto addp=[&](int x,int y){int r=0;for(int i=0;i<6;i++)r|=(((x>>(2*i))+(y>>(2*i)))&3)<<(2*i);return r;};
 for(int aL=0;aL<4;aL++){ cnt[aL].assign(MC+1,vector<D>(4096*3,0)); for(int c=1;c<=MC;c++)for(auto&s:is_)if(c>=s.c){ if(c==s.c){ if(s.a!=aL)cnt[aL][c][s.p*3+s.a]+=1; } else { auto&src=cnt[aL][c-s.c]; for(int k=0;k<4096;k++){ D x=0; for(int b=0;b<3;b++)if(b!=s.a)x+=src[k*3+b]; if(x)cnt[aL][c][addp(k,s.p)*3+s.a]+=x; } } } }
 auto gap=[&](int aL,int aR,int k,int c)->D{ if(c==0)return (k==0&&(aL!=aR||aL==3))?1:0; D x=0; for(int b=0;b<3;b++)if(b!=aR)x+=cnt[aL][c][k*3+b]; return x; };
 // corner states: 48 coldest representative, and the antipodes with 16 shortest corner words
 vector<int> d(NQ,-1); vector<D> g(NQ,0); vector<u32> Q{e0}; d[e0]=0;g[e0]=1; for(size_t i=0;i<Q.size();i++)for(int a=0;a<3;a++)for(int r=1;r<4;r++){u32 w=RT[a][r][Q[i]]; if(d[w]<0){d[w]=d[Q[i]]+1;Q.push_back(w);} if(d[w]==d[Q[i]]+1)g[w]+=g[Q[i]];}
 vector<int> sp; for(int h=0;h<NQ;h++)if(d[h]==11&&g[h]==16)sp.push_back(h); printf("antipodes with 16 shortest corner words: %zu; words per position at 30:",sp.size()); for(int h:sp)printf(" %.5f",TOT[h]/F); puts("");
 int qs=min_element(TOT.begin(),TOT.end())-TOT.begin(); printf("coldest state %d: %.6f words per position, %g shortest corner words\n",qs,TOT[qs]/F,g[qs]);
 vector<int> tg{qs,sp[0]}; { // distinct lambda among special
   for(int h:sp)if(fabs(TOT[h]/TOT[sp[0]]-1)>1e-9){tg.push_back(h);break;} }
 for(int q:tg){ D lam=TOT[q]/F; int T=omp_get_max_threads(); vector<D> s1(T,0),sm(T,0),s2(T,0); static const int NB=17; vector<array<D,NB>> wh(T),nh(T); for(auto&x:wh)x.fill(0); for(auto&x:nh)x.fill(0); vector<vector<D>> hm(T,vector<D>(31,0)),hn(T,vector<D>(31,0)); vector<D> lg(T,0);
  #pragma omp parallel
  { int id=omp_get_thread_num(); RNG r(seed*99991ULL+id*7919ULL+q); vector<uint8_t> w; long m=N/T; for(long i=0;i<m;i++){ w.clear(); sampw(r,q,30,3,w,e0); // split
      Poly P(MC+1,0);P[0]=1; int aL=3,k=0,nc=0,cc=0,ni=0; auto flush=[&](int aR){ Poly R(MC+1,0); D gc[MC+1]; for(int c=0;c<=MC;c++)gc[c]=gap(aL,aR,k,c); for(int x=0;x<=MC;x++)if(P[x])for(int c=0;c+x<=MC;c++)if(gc[c])R[x+c]+=P[x]*gc[c]; P.swap(R); };
      for(auto x:w){const Syl&s=S[x]; if(s.r==0){auto&t=Tt[x%63]; k=addp(k,(t[0]*4+t[1])<<(4*s.a)); ni+=s.c;} else {flush(s.a);aL=s.a;k=0;nc++;cc+=s.c;}} flush(3);
      D cap=0; for(int c=0;c<=30-cc&&c<=MC;c++)cap+=P[c]; if(!(cap>=1)){puts("cap error");exit(1);} s1[id]+=1/cap; sm[id]+=min(1.0,ZC/cap); s2[id]+=1; lg[id]+=log10(cap); int b=min(NB-1,(int)floor(log10(cap))); wh[id][b]+=1; nh[id][b]+=1/cap; hm[id][nc]++; hn[id][ni]++; } }
  D a=0,b=0,c=0,l=0; array<D,NB> W{},H{}; vector<D> M(31,0),NI(31,0); for(int t=0;t<T;t++){a+=s1[t];b+=sm[t];c+=s2[t];l+=lg[t];for(int i=0;i<NB;i++){W[i]+=wh[t][i];H[i]+=nh[t][i];}for(int i=0;i<31;i++){M[i]+=hm[t][i];NI[i]+=hn[t][i];}}
  printf("\nstate %d (lambda %.5f, %g geodesics), %g samples of cost 30\n  classes per position lambda*E[1/cap] = %.4f ; mean log10 cap %.3f ; best truncated union bound lambda*E[min(1,Z/cap)] = %.5f\n",q,lam,g[q],c,lam*a/c,l/c,lam*b/c);
  printf("  capacity decade: share of words | classes per wing endpoint\n"); for(int i=0;i<NB;i++)if(W[i])printf("   1e%-2d  %.6f | %.4g\n",i,W[i]/c,lam*ZC*H[i]/c);
  printf("  C syllables m: "); for(int i=0;i<31;i++)if(M[i]/c>5e-4)printf("%d:%.3f ",i,M[i]/c*lam); printf(" (words per position)\n  inner cost n: "); for(int i=0;i<31;i++)if(NI[i]/c>5e-4)printf("%d:%.3f ",i,NI[i]/c*lam); puts(""); fflush(stdout); } }
