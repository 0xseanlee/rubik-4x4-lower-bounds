// Unbiased two-sided sampling estimate of r(o->q) for a class of up to 12 labelled wings/corners, OBTM words of cost <= 35.
// A uniform word is cut at the first syllable boundary with cost >= 17 (stratum = cost there, last axis). First halves act on o, inverse second halves on q; all pairs of one stratum are used, weight 1/P(stratum).
// usage: mitms n(millions) batches seed  w12>3 ... k3>3 ...
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef double D; typedef uint64_t u64; int pm[3][3][3][24]; int face[24],K7[7]; static uint8_t TB[2][189][32],TI[2][189][32]; static int cs[189];
int main(int c,char**v){ FILE*f=fopen("perms.bin","rb"); if(!fread(pm,sizeof pm,1,f))return 1; fclose(f); f=fopen("energy_D35.bin","rb"); if(!fread(face,sizeof face,1,f)||!fread(K7,sizeof K7,1,f))return 1; fclose(f);
 long n=atof(v[1])*1e6; int NB=atoi(v[2]),seed=atoi(v[3]); vector<int> ty,o,q; for(int i=4;i<c;i++){char t;int a,b;sscanf(v[i],"%c%d>%d",&t,&a,&b);ty.push_back(t=='k');o.push_back(t=='k'?K7[a]:a);q.push_back(b);} int m=ty.size(); D Q=1;{int a=0,b=0;for(int t:ty)if(t)Q*=21-3*b++;else Q*=24-a++;}
 for(int s=0;s<189;s++){int ax=s/63,r=s%63+1,L[3]={r&3,(r>>2)&3,r>>4};cs[s]=(L[0]!=0)+(L[1]!=L[0])+(L[2]!=L[1]);for(int t=0;t<2;t++)for(int x=0;x<24;x++){int y=x;for(int l=0;l<3;l++)for(int k=0;k<L[l];k++)y=pm[t?2:0][ax][l][y];TB[t][s][x]=y;TI[t][s][y]=x;}}
 vector<int> by[3][4];for(int s=0;s<189;s++)by[s/63][cs[s]].push_back(s); const int DD=35; vector<D> G(DD+1);const int nc[4]={0,9,27,27};for(int r=0;r<=DD;r++){G[r]=1;for(int k=1;k<=3&&k<=r;k++)G[r]+=2*nc[k]*G[r-k];}
 vector<u64> A(n),B(n); vector<vector<D>> strat(omp_get_max_threads(),vector<D>(64,0));
 auto gen=[&](int sd){
  #pragma omp parallel
  { int th=omp_get_thread_num(); mt19937_64 g(sd*1000003ULL+th*7919); auto U=[&]{return (g()>>11)*0x1.0p-53;};
  #pragma omp for schedule(static)
  for(long i=0;i<n;i++){ int w[40],nn=0,r=DD,la=-1; while(1){int na=la<0?3:2;D tot=1;for(int k=1;k<=3&&k<=r;k++)tot+=na*nc[k]*G[r-k];D x=U()*tot-1;if(x<0)break;int k=1;while(k<3&&k<r&&x>=na*nc[k]*G[r-k]){x-=na*nc[k]*G[r-k];k++;} int ax=la<0?g()%3:(la+1+(g()&1))%3;la=ax;auto&V=by[ax][k];w[nn++]=V[g()%V.size()];r-=k;}
    int el=0,z=0;while(z<nn&&el<17){el+=cs[w[z]];z++;} int stm=(el<17?0:el-16)*3+(z?w[z-1]/63:0); strat[th][stm]++; uint8_t a[12],b[12];for(int j=0;j<m;j++){a[j]=o[j];b[j]=q[j];} for(int y=0;y<z;y++)for(int j=0;j<m;j++)a[j]=TB[ty[j]][w[y]][a[j]]; for(int y=nn-1;y>=z;y--)for(int j=0;j<m;j++)b[j]=TI[ty[j]][w[y]][b[j]];
    u64 ka=stm,kb=stm;for(int j=0;j<m;j++){ka=ka<<5|a[j];kb=kb<<5|b[j];} A[i]=ka*0x9E3779B97F4A7C15ULL;B[i]=kb*0x9E3779B97F4A7C15ULL; } } }; // multiplication by an odd constant is a bijection of 64-bit keys
 auto srt=[&](vector<u64>&X){ const int BK=4096; vector<size_t> h(BK+1,0); int T=omp_get_max_threads(); vector<vector<size_t>> hh(T,vector<size_t>(BK,0));
  // American flag style: count, then in-place permutation by std::sort on 4 big parts
  size_t part=X.size()/T;
  #pragma omp parallel for
  for(int t=0;t<T;t++){auto b=X.begin()+t*part,e=t==T-1?X.end():b+part;sort(b,e);}
  #pragma omp parallel for
  for(int t=0;t<T/2;t++){auto b=X.begin()+2*t*part,mid=b+part,e=(2*t+2==T)?X.end():mid+part;inplace_merge(b,mid,e);} if(T>=4)inplace_merge(X.begin(),X.begin()+2*part,X.end()); };
 // use hash partition join instead of a full sort to save time: open addressing table on A per partition
 D t0=omp_get_wtime(); D sum=0,sum2=0,pairs=0; const u64 inv=0xF1DE83E19937733DULL; if((u64)(inv*0x9E3779B97F4A7C15ULL)!=1){puts("inv");return 1;}
 auto partit=[&](vector<u64>&X,vector<size_t>&st){ const int BK=1024; int T=omp_get_max_threads(); vector<vector<size_t>> h(T,vector<size_t>(BK,0)); vector<u64> Y(X.size());
  #pragma omp parallel
  {int t=omp_get_thread_num();
   #pragma omp for schedule(static)
   for(size_t i=0;i<X.size();i++)h[t][X[i]>>54]++;} st.assign(BK+1,0); size_t s=0;vector<vector<size_t>> p(T,vector<size_t>(BK));for(int b=0;b<BK;b++){st[b]=s;for(int t=0;t<T;t++){p[t][b]=s;s+=h[t][b];}}st[BK]=s;
  #pragma omp parallel
  {int t=omp_get_thread_num();
   #pragma omp for schedule(static)
   for(size_t i=0;i<X.size();i++)Y[p[t][X[i]>>54]++]=X[i];} X.swap(Y); };
 vector<u64> A0; vector<size_t> sa,sb; D totst=0; vector<D> ps(64,0);
 for(int ba=0;ba<NB;ba++){ gen(seed*100+ba); fill(ps.begin(),ps.end(),0);totst=0;for(auto&x:strat)for(int i=0;i<64;i++){ps[i]+=x[i];totst+=x[i];} partit(A,sa);partit(B,sb); vector<D> cnt(64,0);
  #pragma omp parallel
  { vector<u64> tk;vector<uint32_t> tc; vector<D> c1(64,0);
   #pragma omp for schedule(dynamic,4)
   for(int b=0;b<1024;b++){ size_t na=sa[b+1]-sa[b]; size_t cap=1;while(cap<2*na+2)cap<<=1; tk.assign(cap,0);tc.assign(cap,0); for(size_t i=sa[b];i<sa[b+1];i++){size_t h=(A[i]>>8)&(cap-1);while(tc[h]&&tk[h]!=A[i])h=(h+1)&(cap-1);tk[h]=A[i];tc[h]++;} for(size_t i=sb[b];i<sb[b+1];i++){size_t h=(B[i]>>8)&(cap-1);while(tc[h]){if(tk[h]==B[i]){u64 k=B[i]*inv;c1[k>>(5*m)]+=tc[h];break;}h=(h+1)&(cap-1);}} }
   #pragma omp critical
   for(int i=0;i<64;i++)cnt[i]+=c1[i]; }
  D s=0,s2=0,pc=0;for(int i=0;i<64;i++)if(cnt[i]>0){D wt=totst/ps[i];s+=wt*cnt[i];s2+=wt*wt*cnt[i];pc+=cnt[i];} sum+=s;sum2+=s2;pairs+=pc; D nn2=(D)n*n; printf("batch %d: matches %.0f, r = %.4f ; pooled r = %.4f +- %.4f (Poisson)  %.0fs\n",ba+1,pc,s/nn2*Q,sum/nn2/(ba+1)*Q,sqrt(sum2)/nn2/(ba+1)*Q,omp_get_wtime()-t0); fflush(stdout); }
 printf("|Q| = %.4e\n",Q); }
