// Density of words and of path classes near the coldest wing endpoint w* (pair-level) at the coldest corner state.
// For exact samples of words at q*, h = number of wings standing at their w* slot.  Ratio of P(h=j) to the uniform value, for words and for path classes (weight 1/cap).
// usage: agree samples(millions) seed
#include "c31.h"
static const int MC=19; struct IS{int a,p,c;}; static vector<IS> is_; static vector<vector<D>> cnt[4];
static D w0[24][24],ww[24][24][24][24]; static D eW[24][24];
static D PW=1;
int main(int n,char**v){ if(n>3)PW=atof(v[3]); long N=(long)(atof(v[1])*1e6); int seed=atoi(v[2]); loadsyl();corners();dp(30,true); u32 e0=E0(); int q=min_element(TOT.begin(),TOT.end())-TOT.begin(); const D F=2014391545704297545527166474649600000000.0;
 { FILE*f=fopen("energyBTM_D30.bin","rb"); fseek(f,4*(24+7+48),SEEK_SET); if(fread(w0,1,sizeof w0,f)!=sizeof w0)return 1; fseek(f,(6*24+7*24)*8,SEEK_CUR); if(fread(ww,1,sizeof ww,f)!=sizeof ww)return 1; fclose(f); vector<int64_t> W1(576); int64_t hd[2]; f=fopen("ct_q0.bin","rb"); if(fread(hd,8,2,f)!=2||fread(W1.data(),8,576,f)!=576)return 1; fclose(f); if(hd[0]!=q){puts("state");return 1;} for(int i=0;i<24;i++)for(int s=0;s<24;s++)eW[i][s]=log(W1[i*24+s]*24.0/hd[1]); }
 // anneal the wing permutation
 RNG r0(12345); int best[24]; D eb=1e9,s1b=0; auto en=[&](int*x,D*sg){D e=0,s=0;for(int i=0;i<24;i++){s+=eW[i][x[i]];for(int j=0;j<i;j++)e+=ww[i][j][x[i]][x[j]];}if(sg)*sg=s;return PW*e+s;}; for(int rep=0;rep<40;rep++){int x[24];iota(x,x+24,0);for(int i=23;i>0;i--)swap(x[i],x[r0.n(i+1)]);D e=en(x,0);int IT=60000;for(int it=0;it<IT;it++){D t=0.05*pow(2e-3,(D)it/IT);int a=r0.n(24),b=r0.n(24);if(a==b)continue;swap(x[a],x[b]);D e2=en(x,0);if(e2<=e||r0.u()<exp(-(e2-e)/t))e=e2;else swap(x[a],x[b]);} if(e<eb){eb=e;memcpy(best,x,sizeof x);} } en(best,&s1b); printf("coldest wing endpoint of the pair model at state %d: log density %.4f (singles %.4f, pairs %.4f) -> %.3f words per colouring\n  slots:",q,eb,s1b,eb-s1b,TOT[q]/F*exp(eb)); for(int i=0;i<24;i++)printf(" %d",best[i]); puts(""); fflush(stdout);
 vector<array<int,3>> Tt; for(int a=0;a<4;a++)for(int b=0;b<4;b++)for(int c=0;c<4;c++)if(a||b||c)Tt.push_back({a,b,c}); for(size_t i=0;i<S.size();i++){auto&t=Tt[i%63]; if(S[i].r==0)is_.push_back({S[i].a,(t[0]*4+t[1])<<(4*S[i].a),S[i].c});}
 auto addp=[&](int x,int y){int r=0;for(int i=0;i<6;i++)r|=(((x>>(2*i))+(y>>(2*i)))&3)<<(2*i);return r;};
 for(int aL=0;aL<4;aL++){ cnt[aL].assign(MC+1,vector<D>(4096*3,0)); for(int c=1;c<=MC;c++)for(auto&s:is_)if(c>=s.c){ if(c==s.c){ if(s.a!=aL)cnt[aL][c][s.p*3+s.a]+=1; } else { auto&src=cnt[aL][c-s.c]; for(int k=0;k<4096;k++){ D x=0; for(int b=0;b<3;b++)if(b!=s.a)x+=src[k*3+b]; if(x)cnt[aL][c][addp(k,s.p)*3+s.a]+=x; } } } }
 static vector<array<D,MC+1>> GP[4][4]; for(int l=0;l<4;l++)for(int rr=0;rr<4;rr++){GP[l][rr].resize(4096);for(int k=0;k<4096;k++)for(int c=0;c<=MC;c++){ if(c==0){GP[l][rr][k][0]=(k==0&&(l!=rr||l==3))?1:0;continue;} D x=0;for(int b=0;b<3;b++)if(b!=rr)x+=cnt[l][c][k*3+b];GP[l][rr][k][c]=x;}}
 int T=omp_get_max_threads(); vector<array<D,25>> A(T),B(T),B2(T); for(int t=0;t<T;t++){A[t].fill(0);B[t].fill(0);B2[t].fill(0);} D t0=omp_get_wtime();
 #pragma omp parallel
 { int id=omp_get_thread_num(); RNG r(seed*55441ULL+id*7919ULL+1); vector<uint8_t> w; Pos p; long m=N/T; for(long i=0;i<m;i++){ w.clear(); sampw(r,q,30,3,w,e0); evalw(w.data(),w.size(),p); int h=0; for(int j=0;j<24;j++)h+=p.W[j]==best[j];
    D P[MC+1]={0};P[0]=1; int top=0; int aL=3,k=0,cc=0; auto flush=[&](int aR){ auto&gc=GP[aL][aR][k]; if(k==0&&aL!=aR){} D R[MC+1]={0}; for(int x=0;x<=MC;x++)if(P[x])for(int c=0;c+x<=MC;c++)R[x+c]+=P[x]*gc[c]; memcpy(P,R,sizeof P); }; (void)top;
    for(auto x:w){const Syl&s=S[x]; if(s.r==0){auto&t=Tt[x%63]; k=addp(k,(t[0]*4+t[1])<<(4*s.a));} else {flush(s.a);aL=s.a;k=0;cc+=s.c;}} flush(3); D cap=0; for(int c=0;c<=30-cc&&c<=MC;c++)cap+=P[c]; A[id][h]+=1;B[id][h]+=1/cap;B2[id][h]+=1/cap/cap; } }
 D a[25]={0},b[25]={0},b2[25]={0},ta=0,tb=0; for(int t=0;t<T;t++)for(int j=0;j<25;j++){a[j]+=A[t][j];b[j]+=B[t][j];b2[j]+=B2[t][j];} for(int j=0;j<25;j++){ta+=a[j];tb+=b[j];}
 // rencontres probabilities
 D der[25];der[0]=1;der[1]=0;for(int i=2;i<25;i++)der[i]=(i-1)*(der[i-1]+der[i-2]); D fac[25];fac[0]=1;for(int i=1;i<25;i++)fac[i]=fac[i-1]*i; printf("%g samples in %.0fs\n j   count   word density   class density   pair model prediction\n",ta,omp_get_wtime()-t0);
 for(int j=0;j<=11;j++){ D pu=der[24-j]/fac[24-j]/fac[j]; if(a[j]<5)continue; D x=j/24.0; printf("%2d %10.0f  %.4f +- %.4f  %.4f +- %.4f   %.4f\n",j,a[j],a[j]/ta/pu,a[j]/ta/pu/sqrt(a[j]),b[j]/tb/pu,sqrt(b2[j])/tb/pu,exp(s1b*x+(eb-s1b)*x*x)); } }
