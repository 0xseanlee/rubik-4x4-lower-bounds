// Number of path classes per position, for every corner state (double DP).  Class = ordered complete C syllables (with lifts) + six ring phases of each I gap,
// counted once if its cheapest realisation has cost <= 30.   Class count / (24! Z).   Also: classes counted by exact minimal cost.
#include "c31.h"
struct IS{int a,p,c;};
int main(){ loadsyl();corners(); const D F=2014391545704297545527166474649600000000.0; u32 e0=E0(); vector<array<int,3>> Tt; for(int a=0;a<4;a++)for(int b=0;b<4;b++)for(int c=0;c<4;c++)if(a||b||c)Tt.push_back({a,b,c}); vector<IS> is_; for(size_t i=0;i<S.size();i++){auto&t=Tt[i%63]; if(S[i].r==0)is_.push_back({S[i].a,(t[0]*4+t[1])<<(4*S[i].a),S[i].c});}
 auto addp=[&](int x,int y){int r=0;for(int i=0;i<6;i++)r|=(((x>>(2*i))+(y>>(2*i)))&3)<<(2*i);return r;}; const int MC=12; const int INF=99;
 // minimal I-cost for (aL, last axis, phase); G[aL][aR][cost] = number of phase vectors
 long G[4][4][16]; memset(G,0,sizeof G); for(int aL=0;aL<4;aL++){ vector<array<int,3>> m(4096,{INF,INF,INF}); vector<vector<char>> at; for(int c=1;c<=MC;c++){ vector<array<int,3>> nw=m; for(int k=0;k<4096;k++)for(auto&s:is_){ if(c==s.c&&k==0&&s.a!=aL)nw[s.p][s.a]=min(nw[s.p][s.a],c); for(int b=0;b<3;b++)if(b!=s.a&&m[k][b]==c-s.c)nw[addp(k,s.p)][s.a]=min(nw[addp(k,s.p)][s.a],c);} m=nw; }
   for(int aR=0;aR<4;aR++)for(int k=0;k<4096;k++){int b=INF; if(k==0&&(aL!=aR||aL==3))b=0; for(int x=0;x<3;x++)if(x!=aR)b=min(b,m[k][x]); if(b==INF){printf("unreached %d %d %d\n",aL,aR,k);return 1;} G[aL][aR][b]++;} }
 int gm=0; for(int i=0;i<4;i++)for(int j=0;j<4;j++)for(int c=0;c<16;c++)if(G[i][j][c])gm=max(gm,c); printf("phase vectors by minimal gap cost: axes differ "); for(int c=0;c<=gm;c++)printf("%ld ",G[0][1][c]); printf("| same axis "); for(int c=0;c<=gm;c++)printf("%ld ",G[0][0][c]); printf("| end gap "); for(int c=0;c<=gm;c++)printf("%ld ",G[3][0][c]); printf("(max %d)\n",gm);
 int L=gm+4; vector<vector<D>> f(L,vector<D>(3*(size_t)NQ,0)); vector<D> tot(NQ,0),w29(NQ,0);
 // prefix DP: f_c(h,b): cost c, last syllable a C syllable on axis b.  f_c(h,b)= sum_{k,r!=0} n[k][r] sum_g ( G[a][b][g] f_{c-k-g}(h b^-r, a) + start gap )
 for(int c=1;c<=30;c++){ auto&fc=f[c%L];
  #pragma omp parallel for schedule(static)
  for(int h=0;h<NQ;h++)for(int b=0;b<3;b++){ D t=0; for(int k=1;k<=min(3,c);k++)for(int r=1;r<4;r++){ int nn=ncr[k][r]; if(!nn)continue; u32 hp=RT[b][(4-r)&3][h]; D x=0; for(int g=0;g<=gm&&g+k<=c;g++){ int cc=c-k-g; if(cc==0){ if(hp==e0)x+=G[3][b][g]; } else { const D*p=&f[cc%L][3*(size_t)hp]; for(int a=0;a<3;a++)if(G[a][b][g])x+=G[a][b][g]*p[a]; } } t+=nn*x; } fc[3*(size_t)h+b]=t; }
  #pragma omp parallel for schedule(static)
  for(int h=0;h<NQ;h++){ D x=0; for(int g=0;g<=30-c&&g<=gm;g++)for(int a=0;a<3;a++)x+=G[a][3][g]*fc[3*(size_t)h+a]; tot[h]+=x; } }
 for(int g=0;g<=gm;g++)tot[e0]+=G[3][3][g]; // words without C syllable
 int b=min_element(tot.begin(),tot.end())-tot.begin(); D s=0;for(D x:tot)s+=x; int below=0;for(D x:tot)below+=x<F; printf("path classes per position: minimum %.6f at state %d; mean %.6f; corner states below 1: %d; at 310237: %.6f; at 5103: %.6f\n",tot[b]/F,b,s/NQ/F,below,tot[310237]/F,tot[5103]/F); }
