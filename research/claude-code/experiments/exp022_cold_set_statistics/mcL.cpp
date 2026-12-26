// ./mcL nsamp seed mode(0 words,1 uniform) D energy.bin metric(o|b) out.f32 : pair log-energy L of random positions
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; int pm[3][3][3][24]; int face[24],K7[7],st[24][2]; typedef double D;
static D w[24][24],c_[6][24],k_[7][24],ww[24][24][24][24],wc[24][6][24][24],cc[6][6][24][24],wk[24][7][24][24],ck[6][7][24][24],kk[7][7][24][24];
static float fWW[24][24][24][24],fWC[24][24][24][24],fCC[24][24][24][24],fWK[24][7][24][24],fKK[7][7][24][24],fCK[24][7][24][24];
int main(int c,char**a){ long n=atol(a[1]); int seed=atoi(a[2]),mode=atoi(a[3]),Dm=atoi(a[4]); bool btm=a[6][0]=='b'; FILE*f=fopen("perms.bin","rb"); if(!fread(pm,sizeof pm,1,f))return 1; fclose(f);
 f=fopen(a[5],"rb"); auto R=[&](void*p,size_t b){ if(fread(p,1,b,f)!=b) exit(1);}; R(face,sizeof face);R(K7,sizeof K7);R(st,sizeof st);R(w,sizeof w);R(c_,sizeof c_);R(k_,sizeof k_);R(ww,sizeof ww);R(wc,sizeof wc);R(cc,sizeof cc);R(wk,sizeof wk);R(ck,sizeof ck);R(kk,sizeof kk); fclose(f);
 for(int i=0;i<24;i++)for(int j=0;j<24;j++)for(int s=0;s<24;s++)for(int t=0;t<24;t++){fWW[i][j][s][t]=ww[i][j][s][t];fWC[i][j][s][t]=wc[i][face[j]][s][t];fCC[i][j][s][t]=cc[face[i]][face[j]][s][t]; if(j<7){fWK[i][j][s][t]=wk[i][j][s][t];fCK[i][j][s][t]=ck[face[i]][j][s][t]; if(i<7)fKK[i][j][s][t]=kk[i][j][s][t];}}
 auto cost=[&](int i,int j,int k){ if(!btm) return (i!=0)+(j!=i)+(k!=j); // OBTM
   int best=9; // BTM anchored: blocks of contiguous layers among 0..3 with layer 0 anchored (mod whole rotation): minimal number of block turns
   // steps along layer boundaries: vector (0,i,j,k) up to adding constant; difference vector d1=i,d2=j-i,d3=k-j,d0/d4 wrap; each block changes two boundaries (possibly outer) -> handled by table below
   return best; };
 // BTM syllable cost by BFS
 int bc[64]; { fill(bc,bc+64,99); bc[0]=0; vector<int> q={0}; for(size_t h=0;h<q.size();h++){int s=q[h]; for(int lo=1;lo<=3;lo++)for(int hi=lo;hi<=3;hi++)for(int e=1;e<4;e++){int t[3]={s&3,(s>>2)&3,s>>4}; for(int l=lo;l<=hi;l++)t[l-1]=(t[l-1]+e)&3; int z=t[0]|t[1]<<2|t[2]<<4; if(bc[z]==99){bc[z]=bc[s]+1;q.push_back(z);}}}}
 vector<array<int,3>> T[4]; for(int i=0;i<4;i++)for(int j=0;j<4;j++)for(int k=0;k<4;k++){int co=btm?bc[i|j<<2|k<<4]:cost(i,j,k); if(co)T[co].push_back({i,j,k});}
 vector<double> G(Dm+1); for(int r=0;r<=Dm;r++){G[r]=1; for(int co=1;co<=3&&co<=r;co++) G[r]+=2*T[co].size()*G[r-co];}
 double tt=1; for(int co=1;co<=3;co++) if(co<=Dm) tt+=3*T[co].size()*G[Dm-co]; fprintf(stderr,"syll by cost %zu %zu %zu  |L|=%.10e\n",T[1].size(),T[2].size(),T[3].size(),tt);
 vector<float> out(n);
 #pragma omp parallel
 { seed_seq sq{seed,omp_get_thread_num(),mode,Dm}; mt19937_64 g(sq); auto U=[&]{return uniform_real_distribution<double>()(g);};
 #pragma omp for schedule(static)
 for(long i=0;i<n;i++){ int S[3][24]; for(int k=0;k<3;k++)for(int j=0;j<24;j++)S[k][j]=j; int r=Dm,last=-1; auto ap=[&](int ax,const array<int,3>&t){for(int l=0;l<3;l++)for(int q=0;q<t[l];q++)for(int k=0;k<3;k++)for(int j=0;j<24;j++)S[k][j]=pm[k][ax][l][S[k][j]];};
  if(mode){ for(int z=0;z<40;z++){int ax; do ax=g()%3; while(ax==last); last=ax; int e=1+g()%63; array<int,3>t={e&3,(e>>2)&3,e>>4}; ap(ax,t);} for(int k=0;k<2;k++) for(int j=23;j>0;j--) swap(S[k][j],S[k][g()%(j+1)]); }
  else while(1){ int na=last<0?3:2; double tot=1; for(int co=1;co<=3&&co<=r;co++) tot+=na*T[co].size()*G[r-co]; double x=U()*tot-1; if(x<0)break; int co=1; while(co<3&&co<r&& x>=na*T[co].size()*G[r-co]){x-=na*T[co].size()*G[r-co];co++;}
    int ax; do ax=g()%3; while(ax==last); last=ax; auto&t=T[co][g()%T[co].size()]; ap(ax,t); r-=co; }
  const int*W=S[0],*C=S[1]; int Kp[7]; for(int q=0;q<7;q++)Kp[q]=S[2][K7[q]]; D e=0;
  for(int p=0;p<24;p++){ e+=w[p][W[p]]+c_[face[p]][C[p]]; for(int q=0;q<p;q++) e+=fWW[p][q][W[p]][W[q]]+fCC[p][q][C[p]][C[q]]; for(int q=0;q<24;q++) e+=fWC[p][q][W[p]][C[q]]; for(int q=0;q<7;q++) e+=fWK[p][q][W[p]][Kp[q]]+fCK[p][q][C[p]][Kp[q]]; }
  for(int p=0;p<7;p++){e+=k_[p][Kp[p]]; for(int q=0;q<p;q++)e+=fKK[p][q][Kp[p]][Kp[q]];}
  out[i]=e; } }
 f=fopen(a[7],"wb"); fwrite(out.data(),4,n,f); fclose(f); }
