// Hot-hot correlation between two halves of the wings: how often are the six dedges of half A (of half B, all twelve) paired at the end of a random canonical OBTM word of cost <= 35?
// usage (start in p7/): halves words(millions) seed
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef double D; int pm[3][3][3][24];
int DG[12][2]={{8,12},{2,4},{0,1},{9,13},{6,7},{3,5},{18,20},{16,17},{10,14},{22,23},{19,21},{11,15}};
int main(int c,char**a){ const int Dm=35; long n=atof(a[1])*1e6; int seed=atoi(a[2]); FILE*f=fopen("perms.bin","rb"); if(!fread(pm,sizeof pm,1,f))return 1; fclose(f);
 vector<array<int,3>> T[4]; static uint8_t W[3][64][24]; for(int i=0;i<4;i++)for(int j=0;j<4;j++)for(int k=0;k<4;k++){int co=(i!=0)+(j!=i)+(k!=j); if(co)T[co].push_back({i,j,k}); for(int ax=0;ax<3;ax++)for(int s=0;s<24;s++){int x=s;int t[3]={i,j,k};for(int l=0;l<3;l++)for(int q=0;q<t[l];q++)x=pm[0][ax][l][x];W[ax][i+4*j+16*k][s]=x;}}
 vector<D> G(Dm+1); for(int r=0;r<=Dm;r++){G[r]=1; for(int co=1;co<=3&&co<=r;co++) G[r]+=2*T[co].size()*G[r-co];}
 int partner[24]; for(auto&d:DG){partner[d[0]]=d[1];partner[d[1]]=d[0];}
 // geometry of the dedge slots: layer code on each axis = number of layer turns that move the slot
 auto code=[&](int s,int ax){int r=-1;for(int l=0;l<3;l++)if(pm[0][ax][l][s]!=s)r=l;return r;}; for(auto&d:DG)printf("dedge %d-%d: layers x %d/%d y %d/%d z %d/%d\n",d[0],d[1],code(d[0],0),code(d[1],0),code(d[0],1),code(d[1],1),code(d[0],2),code(d[1],2));
 vector<long> H(4096,0);
 #pragma omp parallel
 { seed_seq sq{seed,omp_get_thread_num()}; mt19937_64 g(sq); auto U=[&]{return (g()>>11)*0x1.0p-53;}; vector<long> h(4096,0);
 #pragma omp for schedule(static)
 for(long i=0;i<n;i++){ uint8_t w[24]; for(int j=0;j<24;j++)w[j]=j; int r=Dm,last=-1;
  while(1){ int na=last<0?3:2; D tot=1; for(int co=1;co<=3&&co<=r;co++) tot+=na*T[co].size()*G[r-co]; D x=U()*tot-1; if(x<0)break; int co=1; while(co<3&&co<r&& x>=na*T[co].size()*G[r-co]){x-=na*T[co].size()*G[r-co];co++;}
    int ax; do ax=g()%3; while(ax==last); last=ax; auto&t=T[co][g()%T[co].size()]; const uint8_t*q=W[ax][t[0]+4*t[1]+16*t[2]]; for(int j=0;j<24;j++)w[j]=q[w[j]]; r-=co; }
  int m=0; for(int d=0;d<12;d++)if(partner[w[DG[d][0]]]==w[DG[d][1]])m|=1<<d; h[m]++; }
 #pragma omp critical
 for(int i=0;i<4096;i++)H[i]+=h[i]; }
 FILE*o=fopen(a[3],"wb"); fwrite(H.data(),8,4096,o); fclose(o); long all=H[4095]; printf("words %ld, all twelve paired %ld\n",n,all); }
