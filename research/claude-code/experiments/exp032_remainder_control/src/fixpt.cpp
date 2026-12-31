// Mean hot return on k labelled pieces = factorial moment of the number of fixed pieces: average over all start tuples x of r_D(x -> x) = E_w[(fix_W)_a * 3^b (fix_K)_b].
// SAMPLED: uniform canonical OBTM words of cost <= D. usage (start in p7/): fixpt D words(millions) seed
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef double D; int pm[3][3][3][24]; int face[24],K7[7];
int main(int c,char**a){ const int Dm=atoi(a[1]); long n=atof(a[2])*1e6; int seed=atoi(a[3]); FILE*f=fopen("perms.bin","rb"); if(!fread(pm,sizeof pm,1,f))return 1; fclose(f); f=fopen("energy_D35.bin","rb"); if(!fread(face,sizeof face,1,f)||!fread(K7,sizeof K7,1,f))return 1; fclose(f);
 vector<array<int,3>> T[4]; static uint8_t W[3][64][24],KK[3][64][24]; for(int i=0;i<4;i++)for(int j=0;j<4;j++)for(int k=0;k<4;k++){int co=(i!=0)+(j!=i)+(k!=j); if(co)T[co].push_back({i,j,k}); for(int ax=0;ax<3;ax++)for(int s=0;s<24;s++){int x=s,y=s;int t[3]={i,j,k};for(int l=0;l<3;l++)for(int q=0;q<t[l];q++){x=pm[0][ax][l][x];y=pm[2][ax][l][y];}W[ax][i+4*j+16*k][s]=x;KK[ax][i+4*j+16*k][s]=y;}}
 vector<D> G(Dm+1); for(int r=0;r<=Dm;r++){G[r]=1; for(int co=1;co<=3&&co<=r;co++) G[r]+=2*T[co].size()*G[r-co];}
 static double H[25][8]; 
 #pragma omp parallel
 { seed_seq sq{seed,omp_get_thread_num(),Dm}; mt19937_64 g(sq); auto U=[&]{return (g()>>11)*0x1.0p-53;}; vector<array<long,8>> h(25); for(auto&x:h)x.fill(0);
 #pragma omp for schedule(static)
 for(long i=0;i<n;i++){ int w[24],k[7]; for(int j=0;j<24;j++)w[j]=j; for(int j=0;j<7;j++)k[j]=K7[j]; int r=Dm,last=-1;
  while(1){ int na=last<0?3:2; D tot=1; for(int co=1;co<=3&&co<=r;co++) tot+=na*T[co].size()*G[r-co]; D x=U()*tot-1; if(x<0)break; int co=1; while(co<3&&co<r&& x>=na*T[co].size()*G[r-co]){x-=na*T[co].size()*G[r-co];co++;}
    int ax; do ax=g()%3; while(ax==last); last=ax; auto&t=T[co][g()%T[co].size()]; int id=t[0]+4*t[1]+16*t[2]; const uint8_t*q=W[ax][id],*v=KK[ax][id]; for(int j=0;j<24;j++)w[j]=q[w[j]]; for(int j=0;j<7;j++)k[j]=v[k[j]]; r-=co; }
  int fw=0,fk=0; for(int j=0;j<24;j++)fw+=w[j]==j; for(int j=0;j<7;j++)fk+=k[j]==K7[j]; h[fw][fk]++; }
 #pragma omp critical
 for(int x=0;x<25;x++)for(int y=0;y<8;y++)H[x][y]+=h[x][y]; }
 printf("D=%d words %ld\nfixed wings:",Dm,n); for(int x=0;x<25;x++){D s=0;for(int y=0;y<8;y++)s+=H[x][y];if(s>0)printf(" %d:%.3e",x,s/n);} puts("");
 for(int b:{0,1,2,3,5,7}){ printf("b=%d corners, a=0..12 wings: ",b); for(int A=0;A<=12;A++){ D s=0,s2=0; for(int x=A;x<25;x++)for(int y=b;y<8;y++)if(H[x][y]>0){D v=1;for(int i=0;i<A;i++)v*=x-i;for(int i=0;i<b;i++)v*=3*(y-i);s+=v*H[x][y];s2+=v*v*H[x][y];} s/=n;s2/=n; printf(" %.4g(%.1g)",s,sqrt((s2-s*s)/n)); } puts(""); } }
