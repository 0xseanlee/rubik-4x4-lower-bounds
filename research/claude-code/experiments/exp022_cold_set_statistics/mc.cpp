// ./mc nsamp seed mode(0 words,1 uniform) D out.f32  : feature vectors of random positions
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; int pm[3][3][3][24]; struct Ft{int ty; double u[24][24],v[24][24];}; vector<Ft> F;
int main(int c,char**a){ long n=atol(a[1]); int seed=atoi(a[2]),mode=atoi(a[3]),D=atoi(a[4]); FILE*f=fopen("perms.bin","rb"); if(!fread(pm,sizeof pm,1,f))return 1; fclose(f);
 f=fopen(c>6?a[6]:"feats_D35.bin","rb"); int nf; if(!fread(&nf,4,1,f))return 1; F.resize(nf); for(auto&x:F){ if(!fread(&x.ty,4,1,f)||!fread(x.u,sizeof x.u,1,f)||!fread(x.v,sizeof x.v,1,f)) return 1;} fclose(f);
 vector<array<int,3>> T[4]; for(int i=0;i<4;i++)for(int j=0;j<4;j++)for(int k=0;k<4;k++){int co=(i!=0)+(j!=i)+(k!=j); if(co)T[co].push_back({i,j,k});}
 vector<double> G(D+1); // words of cost<=r with a fixed forbidden first axis
 for(int r=0;r<=D;r++){G[r]=1; for(int co=1;co<=3&&co<=r;co++) G[r]+=2*T[co].size()*G[r-co];}
 // corner solved stickers -> for uniform sampling use words? sample corners uniformly directly on sticker perms via cubie structure
 vector<float> out(n*nf);
 // cubie structure of stickers from a long random word is unnecessary: uniform corners by random word of length 400 (exact enough for an estimate)
 #pragma omp parallel
 { mt19937_64 g(seed*1000+omp_get_thread_num()); auto U=[&]{return uniform_real_distribution<double>()(g);};
 #pragma omp for schedule(static)
 for(long i=0;i<n;i++){ int S[3][24]; for(int k=0;k<3;k++)for(int j=0;j<24;j++)S[k][j]=j; int r= mode?120:D, last=-1; auto ap=[&](int ax,array<int,3>&t){for(int l=0;l<3;l++)for(int q=0;q<t[l];q++)for(int k=0;k<3;k++)for(int j=0;j<24;j++)S[k][j]=pm[k][ax][l][S[k][j]];};
  if(mode){ for(int z=0;z<60;z++){int ax; do ax=g()%3; while(ax==last); last=ax; int e=1+g()%63; array<int,3>t={e&3,(e>>2)&3,e>>4}; ap(ax,t);} 
    for(int k=0;k<2;k++) for(int j=23;j>0;j--) swap(S[k][j],S[k][g()%(j+1)]); }
  else while(1){ // choose stop or syllable
    int na=last<0?3:2; double tot=1; for(int co=1;co<=3&&co<=r;co++) tot+=na*T[co].size()*G[r-co]; double x=U()*tot-1; if(x<0)break; int co=1; while(co<3&&co<r&& x>=na*T[co].size()*G[r-co]){x-=na*T[co].size()*G[r-co];co++;}
    int ax; do ax=g()%3; while(ax==last); last=ax; auto t=T[co][g()%T[co].size()]; ap(ax,t); r-=co; }
  for(int q=0;q<nf;q++){auto&x=F[q]; const int*A=S[x.ty==2?1:0],*B=S[x.ty==0?0:x.ty==3?2:1]; double e=0; for(int s=0;s<24;s++)for(int t=0;t<24;t++) e+=x.u[s][t]*x.v[A[s]][B[t]]; out[i*nf+q]=e;} } }
 f=fopen(a[5],"wb"); fwrite(out.data(),4,out.size(),f); fclose(f); }
