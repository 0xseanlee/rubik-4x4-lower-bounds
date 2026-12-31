// Second, independent implementation of the test statistic of PREREGISTRATION_2/3.  ./rep3 n seed mode(0 words,1 uniform) [dump]
// Differences from mcF.cpp: move tables from integer rotation matrices (indep.py), xoshiro256** generator, words sampled from the LAST syllable backwards with
// 113-bit weights, uniform permutations by sorting random keys, energies in double, g accumulated directly.
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef unsigned __int128 u128; typedef uint64_t u64; typedef __float128 Q;  // |L|=1.67e46 exceeds 2^128, so weights are quad floats (113-bit)
struct Rng{ u64 s[4]; static u64 sm(u64&x){u64 z=(x+=0x9e3779b97f4a7c15ULL);z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;z=(z^(z>>27))*0x94d049bb133111ebULL;return z^(z>>31);} static u64 rl(u64 x,int k){return x<<k|x>>(64-k);} 
 Rng(u64 a){for(int i=0;i<4;i++)s[i]=sm(a);} u64 operator()(){u64 r=rl(s[1]*5,7)*9,t=s[1]<<17;s[2]^=s[0];s[3]^=s[1];s[1]^=s[2];s[0]^=s[3];s[2]^=t;s[3]=rl(s[3],45);return r;}
 u64 below(u64 n){ u64 lim=-n%n; while(1){u64 x=(*this)(); if(x>=lim) return x%n;} }   // exact, by rejection
 Q unit(){ u128 x=((u128)(*this)()<<64|(*this)())>>15; return (Q)x/(Q)((u128)1<<113); } Q below128(Q n){ return unit()*n; } };
int turnT[3][3][3][24],K7[7],face[24],slots[7][3],Mc[7][24][3],cub[24]; double w1[24][24],c1[6][24],k1[7][24],ww[24][24][24][24],wc[24][6][24][24],cc[6][6][24][24],wk[24][7][24][24],ck[6][7][24][24],kk[7][7][24][24];
struct Ft{int ty; double u[24][24],v[24][24];}; vector<Ft> F; vector<double> B;
int main(int c,char**a){ long n=atol(a[1]); u64 seed=atoll(a[2]); int mode=atoi(a[3]); const int D=35; FILE*f=fopen("rep3_tables.bin","rb"); auto R=[&](void*p,size_t b){if(fread(p,1,b,f)!=b){puts("read");exit(1);}};
 R(turnT,sizeof turnT);R(K7,sizeof K7);R(face,sizeof face);R(slots,sizeof slots);R(Mc,sizeof Mc);R(cub,sizeof cub);R(w1,sizeof w1);R(c1,sizeof c1);R(k1,sizeof k1);R(ww,sizeof ww);R(wc,sizeof wc);R(cc,sizeof cc);R(wk,sizeof wk);R(ck,sizeof ck);R(kk,sizeof kk); int nf;R(&nf,4);F.resize(nf);for(auto&x:F){R(&x.ty,4);R(x.u,sizeof x.u);R(x.v,sizeof x.v);} int nb;R(&nb,4);B.resize(nb);R(B.data(),8*nb);
 // syllables: composite tables per axis and code, piece -> slot
 vector<int> code[4]; static int syl[3][3][64][24]; for(int s=1;s<64;s++){int t[3]={s&3,(s>>2)&3,s>>4}; code[(t[0]!=0)+(t[1]!=t[0])+(t[2]!=t[1])].push_back(s);} 
 for(int k=0;k<3;k++)for(int ax=0;ax<3;ax++)for(int s=0;s<64;s++){int t[3]={s&3,(s>>2)&3,s>>4}; for(int j=0;j<24;j++){int x=j; for(int l=0;l<3;l++)for(int q=0;q<t[l];q++)x=turnT[k][ax][l][x]; syl[k][ax][s][j]=x;}}
 // A[d] = number of canonical words of cost exactly d ending on a FIXED axis; H[d] = words of cost exactly d whose last axis differs from a fixed axis (incl. empty word at d=0)
 vector<Q> A(D+1,0),H(D+1,0); H[0]=1; for(int d=1;d<=D;d++){for(int co=1;co<=3&&co<=d;co++)A[d]+=(Q)code[co].size()*H[d-co]; H[d]=2*A[d];}
 vector<Q> cum(D+2,0); cum[1]=1; for(int d=1;d<=D;d++) cum[d+1]=cum[d]+3*A[d]; fprintf(stderr,"|L|=%.18Le (exact 1.67053468565783055144e+46)\n",(long double)cum[D+1]);
 double S1=0,S2=0; long kept=0,pos=0; vector<double> dump; bool dm=c>4;
 #pragma omp parallel reduction(+:S1,S2,kept,pos)
 { Rng g(seed*1000003ULL+7919ULL*omp_get_thread_num()+mode*17ULL); double s1=0,s2=0;
 #pragma omp for schedule(static)
 for(long it=0;it<n;it++){ int X[3][24],Kf[24]; 
  if(mode==0){ for(int k=0;k<3;k++)for(int j=0;j<24;j++)X[k][j]=j; Q r=g.below128(cum[D+1]); int d=0; while(d<D&&r>=cum[d+1])d++; int prev=-1;   // cost exactly d
    while(d>0){ int ax= prev<0? (int)g.below(3): (prev+1+(int)g.below(2))%3; prev=ax; Q z=g.below128(A[d]); int co=1; while(co<3&&co<d&&z>=(Q)code[co].size()*H[d-co]){z-=(Q)code[co].size()*H[d-co];co++;}
      int s=code[co][g.below(code[co].size())]; for(int k=0;k<3;k++){int Y[24]; for(int j=0;j<24;j++)Y[j]=X[k][syl[k][ax][s][j]]; memcpy(X[k],Y,sizeof Y);} d-=co; }
    memcpy(Kf,X[2],sizeof Kf); }
  else { for(int k=0;k<2;k++){ pair<u64,int> q[24]; for(int j=0;j<24;j++)q[j]={g(),j}; sort(q,q+24); for(int j=0;j<24;j++)X[k][j]=q[j].second; }
    // corners: uniform cubie permutation of the 7 free cubies and uniform independent rotations conditioned on zero total twist, by rejection on reachability
    pair<u64,int> q[7]; for(int j=0;j<7;j++)q[j]={g(),j}; sort(q,q+7); int tw=0; for(int j=0;j<24;j++)Kf[j]=j;
    // rotation index of a corner = which of the three stickers of the target cubie, in cyclic order seen from outside, receives the x-sticker, counted from the x facelet
    int rr[7]; do{ tw=0; for(int j=0;j<7;j++){rr[j]=g.below(3);tw+=rr[j];} }while(tw%3);
    for(int j=0;j<7;j++){ int h=K7[j],tgt=slots[q[j].second][0]; /* x facelet of target cubie (d=0) */ int base=slots[q[j].second][0]; (void)tgt; int cid=cub[base]; int ch=__builtin_popcount(cid)&1; int d=(ch? (3-rr[j])%3: rr[j]); int t=slots[q[j].second][d]; (void)h; for(int e=0;e<3;e++) Kf[slots[j][e]]=Mc[j][t][e]; } }
  const int*W=X[0],*C=X[1]; int Kr[7]; for(int j=0;j<7;j++)Kr[j]=Kf[K7[j]]; double E[5]={0,0,0,0,0};
  for(int p=0;p<24;p++){E[0]+=w1[p][W[p]];E[1]+=c1[face[p]][C[p]];for(int q=0;q<p;q++){E[0]+=ww[p][q][W[p]][W[q]];E[1]+=cc[face[p]][face[q]][C[p]][C[q]];}for(int q=0;q<24;q++)E[2]+=wc[p][face[q]][W[p]][C[q]];for(int q=0;q<7;q++){E[3]+=wk[p][q][W[p]][Kr[q]];E[4]+=ck[face[p]][q][C[p]][Kr[q]];}}
  for(int p=0;p<7;p++){E[4]+=k1[p][Kr[p]];for(int q=0;q<p;q++)E[4]+=kk[p][q][Kr[p]][Kr[q]];} double L=E[0]+E[1]+E[2]+E[3]+E[4]; double gv=0;
  if(L<=-0.75){ kept++; double x[16]; int m=0; for(int j=0;j<4;j++)x[m++]=E[j]; for(int z=0;z<nf;z++){ if(z==6)continue; auto&Q=F[z]; const int*P=Q.ty==2?C:W,*O=Q.ty==0?W:Q.ty==3?Kf:C; double y=0; for(int s=0;s<24;s++)for(int t=0;t<24;t++)y+=Q.u[s][t]*Q.v[P[s]][O[t]]; x[m++]=y; } x[m++]=L; // z==6 duplicates z==5
    double q=B[0]; int k=1; for(int i=0;i<m;i++)q+=B[k++]*x[i]; for(int i=0;i<m-1;i++)for(int j=i;j<m-1;j++)q+=B[k++]*x[i]*x[j]; if(k!=nb){puts("size");exit(1);} gv=max(0.,.443-exp(q)); }
  if(dm){
   #pragma omp critical
   { for(int j=0;j<24;j++)dump.push_back(W[j]); for(int j=0;j<24;j++)dump.push_back(C[j]); for(int j=0;j<24;j++)dump.push_back(Kf[j]); dump.push_back(L); dump.push_back(gv);} }
  s1+=gv; s2+=gv*gv; pos+=gv>0; }
 S1+=s1; S2+=s2; }
 printf("mode %d seed %llu n %ld kept %ld g>0 %ld sum_g %.12e sum_g2 %.12e\n",mode,(unsigned long long)seed,n,kept,pos,S1,S2); if(dm){f=fopen(a[4],"wb");fwrite(dump.data(),8,dump.size(),f);fclose(f);} }
