// Is the wing endpoint distribution at a fixed corner state near uniform at every order?  Collision rate of k tracked wings among exact samples at q.
// usage: coll samples(millions) seed
#include "c31.h"
int main(int n,char**v){ long N=(long)(atof(v[1])*1e6); int seed=atoi(v[2]); loadsyl();corners();dp(30,true); int q=min_element(TOT.begin(),TOT.end())-TOT.begin(); u32 e0=E0(); int T=omp_get_max_threads(); N=N/T*T; vector<array<uint8_t,24>> W(N); D t0=omp_get_wtime();
 #pragma omp parallel
 { int id=omp_get_thread_num(); RNG r(seed*77773ULL+id*104729ULL+9); vector<uint8_t> w; Pos p; long m=N/T; for(long i=0;i<m;i++){w.clear();sampw(r,q,30,3,w,e0);evalw(w.data(),w.size(),p);memcpy(W[id*m+i].data(),p.W,24);} }
 printf("%ld samples at state %d in %.0fs\n",N,q,omp_get_wtime()-t0); RNG R(seed+5);
 for(int k:{2,3,4,5,6,7,8}){ for(int rep=0;rep<3;rep++){ int o[24];iota(o,o+24,0);for(int i=23;i>0;i--)swap(o[i],o[R.n(i+1)]); vector<uint64_t> key(N);
   #pragma omp parallel for
   for(long i=0;i<N;i++){uint64_t x=0;for(int j=0;j<k;j++)x=x*24+W[i][o[j]];key[i]=x;}
   // parallel bucket sort by top bits
   vector<vector<uint64_t>> B(256); { uint64_t mx=1;for(int j=0;j<k;j++)mx*=24; vector<vector<vector<uint64_t>>> loc(T,vector<vector<uint64_t>>(256));
    #pragma omp parallel
    {auto&l=loc[omp_get_thread_num()]; 
     #pragma omp for
     for(long i=0;i<N;i++)l[(unsigned __int128)key[i]*256/mx].push_back(key[i]);}
    #pragma omp parallel for schedule(dynamic,1)
    for(int b=0;b<256;b++){for(auto&l:loc){B[b].insert(B[b].end(),l[b].begin(),l[b].end());vector<uint64_t>().swap(l[b]);}sort(B[b].begin(),B[b].end());} }
   D c=0; 
   #pragma omp parallel for reduction(+:c)
   for(int b=0;b<256;b++){auto&x=B[b];for(size_t i=0;i<x.size();){size_t j=i;while(j<x.size()&&x[j]==x[i])j++;D m=j-i;c+=m*(m-1)/2;i=j;}}
   D cells=1;for(int j=0;j<k;j++)cells*=24-j; D ex=(D)N*(N-1)/2/cells; printf("k=%d cells %.3g expected %.4g ratio-1 = %+.5f +- %.5f\n",k,cells,ex,c/ex-1,1/sqrt(ex));} fflush(stdout);} }
