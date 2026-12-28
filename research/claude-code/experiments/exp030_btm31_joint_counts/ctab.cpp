// pair tables of wings and centre colours for words of cost exactly 30 with corner state q*.  usage: ctab state samples(millions) seed out.bin
#include "c31.h"
int main(int n,char**v){ int st=atoi(v[1]); D MM=atof(v[2]); int seed=atoi(v[3]); loadsyl();corners();dp(30,true); if(st<0){st=min_element(TOT.begin(),TOT.end())-TOT.begin();} u32 e=E0(); long N=(long)(MM*1e6); int T=omp_get_max_threads(); int face[24]; {FILE*f=fopen("energyBTM_D30.bin","rb");if(fread(face,4,24,f)!=24)return 1;fclose(f);} 
 vector<int64_t> W1(24*24,0),C1(6*24,0),WW(24*24*24*24,0),WC(24*24*6*24,0),CC(6*24*6*24,0); D t0=omp_get_wtime();
 #pragma omp parallel
 { int id=omp_get_thread_num(); RNG r(seed*7919ULL+id*104729ULL+3); vector<int> w1(24*24,0),c1(6*24,0),ww(24*24*24*24,0),wc(24*24*6*24,0),cc(6*24*6*24,0); vector<uint8_t> w; Pos p; long m=N/T; for(long i=0;i<m;i++){w.clear(); if(!sampw(r,st,30,3,w,e)){puts("fail");exit(1);} evalw(w.data(),w.size(),p); int cs[24]; for(int j=0;j<24;j++)cs[j]=face[j]*24+p.C[j]; for(int a=0;a<24;a++){int A=a*24+p.W[a]; w1[A]++; for(int b=a+1;b<24;b++)ww[A*576+b*24+p.W[b]]++; for(int b=0;b<24;b++)wc[A*144+cs[b]]++; c1[cs[a]]++; for(int b=0;b<24;b++)if(b!=a)cc[cs[a]*144+cs[b]]++; } }
   #pragma omp critical
   { for(size_t i=0;i<W1.size();i++)W1[i]+=w1[i]; for(size_t i=0;i<C1.size();i++)C1[i]+=c1[i]; for(size_t i=0;i<WW.size();i++)WW[i]+=ww[i]; for(size_t i=0;i<WC.size();i++)WC[i]+=wc[i]; for(size_t i=0;i<CC.size();i++)CC[i]+=cc[i]; } }
 N=N/T*T; printf("state %d words/pos %.5f; %ld samples in %.1fs\n",st,TOT[st]/2014391545704297545527166474649600000000.0,N,omp_get_wtime()-t0); FILE*f=fopen(v[4],"wb"); int64_t h[2]={st,N}; fwrite(h,8,2,f); for(auto*x:{&W1,&C1,&WW,&WC,&CC})fwrite(x->data(),8,x->size(),f); fclose(f); }
