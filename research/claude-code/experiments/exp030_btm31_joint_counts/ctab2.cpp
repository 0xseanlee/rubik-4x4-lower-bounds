// histogram of the slot sets of the 4 centres of each colour, for words of cost 30 with corner state q*.  usage: ctab2 samples(millions) seed out
#include "c31.h"
int main(int n,char**v){ D MM=atof(v[1]); int seed=atoi(v[2]); loadsyl();corners();dp(30,true); int st=min_element(TOT.begin(),TOT.end())-TOT.begin(); u32 e=E0(); long N=(long)(MM*1e6); int T=omp_get_max_threads(); int face[24]; {FILE*f=fopen("energyBTM_D30.bin","rb");if(fread(face,4,24,f)!=24)return 1;fclose(f);}
 static int C4[25][5]; for(int a=0;a<25;a++){C4[a][0]=1;for(int b=1;b<5;b++)C4[a][b]=a?C4[a-1][b-1]+C4[a-1][b]:0;}
 vector<int64_t> H(6*10626,0); D t0=omp_get_wtime();
 #pragma omp parallel
 { RNG r(seed*7919ULL+omp_get_thread_num()*104729ULL+5); vector<int> h(6*10626,0); vector<uint8_t> w; Pos p; long m=N/T; for(long i=0;i<m;i++){ w.clear(); sampw(r,st,30,3,w,e); evalw(w.data(),w.size(),p); int occ[6]={0,0,0,0,0,0}; // bitmask per colour
     uint32_t mk[6]={0,0,0,0,0,0}; for(int j=0;j<24;j++)mk[face[j]]|=1u<<p.C[j]; for(int c=0;c<6;c++){int idx=0,k=0; for(int s=0;s<24;s++)if(mk[c]>>s&1){k++;idx+=C4[s][k];} h[c*10626+idx]++;} (void)occ; }
   #pragma omp critical
   for(size_t i=0;i<H.size();i++)H[i]+=h[i]; }
 N=N/T*T; FILE*f=fopen(v[3],"wb"); fwrite(&N,8,1,f); fwrite(H.data(),8,H.size(),f); fclose(f); printf("%ld samples %.1fs\n",N,omp_get_wtime()-t0); }
