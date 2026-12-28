// Exact-structure DP (float, scaled) for BTM words of cost <= DD over (corner state, slot of one tracked wing).
// usage: cw wing DD out.bin   -> writes TOT(h,s) as double [NQ][24]
#include "c31.h"
int main(int n,char**v){ int wi=atoi(v[1]); int DD=atoi(v[2]); D t0=omp_get_wtime(); loadsyl();corners(); size_t NX=(size_t)NQ*32;
 // inverse wing permutations as 2 index vectors for permutex2var
 vector<array<int,32>> inv(S.size()); for(size_t i=0;i<S.size();i++){for(int j=0;j<32;j++)inv[i][j]=0; for(int j=0;j<24;j++)inv[i][S[i].w[j]]=j;}
 vector<float*> G(4*3); for(auto&p:G){p=(float*)aligned_alloc(64,NX*4);} float*Fc[3]; for(int a=0;a<3;a++)Fc[a]=(float*)aligned_alloc(64,NX*4); double*TOT=(double*)aligned_alloc(64,NQ*24*8);
 #pragma omp parallel for
 for(int h=0;h<NQ;h++){for(int l=0;l<4;l++)for(int a=0;a<3;a++)memset(G[l*3+a]+(size_t)h*32,0,128); for(int s=0;s<24;s++)TOT[h*24+s]=0;}
 u32 e=E0(); for(int a=0;a<3;a++)G[0*3+a][(size_t)e*32+wi]=1; TOT[e*24+wi]=1; D sc=1; D lam[4]={1,1/LAM,1/(LAM*LAM),1/(LAM*LAM*LAM)};
 vector<int> sylof[3][4][4]; for(size_t i=0;i<S.size();i++)sylof[S[i].a][S[i].r][S[i].c].push_back(i);
 vector<__m512i> I1(S.size()),I2(S.size()); for(size_t i=0;i<S.size();i++){I1[i]=_mm512_loadu_si512(inv[i].data());I2[i]=_mm512_loadu_si512(inv[i].data()+16);}
 for(int c=1;c<=DD;c++){ sc*=LAM;
  #pragma omp parallel for schedule(dynamic,4096)
  for(int h=0;h<NQ;h++){ __m512 acc1[3],acc2[3]; for(int a=0;a<3;a++){acc1[a]=_mm512_setzero_ps();acc2[a]=_mm512_setzero_ps();}
    for(int a=0;a<3;a++)for(int r=0;r<4;r++){ u32 hp=RT[a][(4-r)&3][h]; for(int k=1;k<=min(3,c);k++){ auto&L=sylof[a][r][k]; if(L.empty())continue; const float*src=G[((c-k)&3)*3+a]+(size_t)hp*32; __m512 x1=_mm512_load_ps(src),x2=_mm512_load_ps(src+16); __m512 s1=_mm512_setzero_ps(),s2=_mm512_setzero_ps();
        for(int q:L){ s1=_mm512_add_ps(s1,_mm512_permutex2var_ps(x1,I1[q],x2)); s2=_mm512_add_ps(s2,_mm512_permutex2var_ps(x1,I2[q],x2)); }
        __m512 m=_mm512_set1_ps((float)lam[k]); acc1[a]=_mm512_fmadd_ps(s1,m,acc1[a]); acc2[a]=_mm512_fmadd_ps(s2,m,acc2[a]); } }
    __m512 t1=_mm512_add_ps(_mm512_add_ps(acc1[0],acc1[1]),acc1[2]), t2=_mm512_add_ps(_mm512_add_ps(acc2[0],acc2[1]),acc2[2]);
    for(int a=0;a<3;a++){ float*g=G[(c&3)*3+a]+(size_t)h*32; _mm512_store_ps(g,_mm512_sub_ps(t1,acc1[a])); _mm512_store_ps(g+16,_mm512_maskz_mov_ps(0xff,_mm512_sub_ps(t2,acc2[a]))); }
    alignas(64) float tt[32]; _mm512_store_ps(tt,t1);_mm512_store_ps(tt+16,t2); for(int s=0;s<24;s++)TOT[h*24+s]+=(double)tt[s]*sc; }
  if(c%10==0||c==DD)fprintf(stderr,"c=%d %.1fs\n",c,omp_get_wtime()-t0); }
 FILE*f=fopen(v[3],"wb"); fwrite(TOT,8,(size_t)NQ*24,f); fclose(f); printf("wing %d D=%d done %.1fs\n",wi,DD,omp_get_wtime()-t0); }
