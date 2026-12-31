// ./mcL nsamp seed mode(0 words,1 uniform) D energy.bin metric(o|b) out.f32 : pair log-energy L of random positions
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; int pm[3][3][3][24]; int face[24],K7[7],st[24][2]; typedef double D;
static D w[24][24],c_[6][24],k_[7][24],ww[24][24][24][24],wc[24][6][24][24],cc[6][6][24][24],wk[24][7][24][24],ck[6][7][24][24],kk[7][7][24][24];
static float fWW[24][24][24][24],fWC[24][24][24][24],fCC[24][24][24][24],fWK[24][7][24][24],fKK[7][7][24][24],fCK[24][7][24][24];
struct Ft{int ty; double u[24][24],v[24][24];}; vector<Ft> F;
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
 {FILE*q=fopen("feats_D35.bin","rb"); int nf; if(!fread(&nf,4,1,q))return 1; F.resize(nf); for(auto&x:F) if(!fread(&x.ty,4,1,q)||!fread(x.u,sizeof x.u,1,q)||!fread(x.v,sizeof x.v,1,q)) return 1; fclose(q);} double cut=atof(a[8]); vector<float> out; const int NC=6+(int)F.size(); vector<double> thr; for(int z=8;z<c;z++) thr.push_back(atof(a[z])); vector<long> cnt(thr.size(),0);
 int cubie[24],axs[24]; for(int q=0;q<24;q++){cubie[q]=st[q][0];axs[q]=st[q][1];} int stk[8][3]; for(int q=0;q<24;q++) stk[cubie[q]][axs[q]]=q; int anc=-1; {set<int> z; for(int q=0;q<7;q++) z.insert(cubie[K7[q]]); for(int q=0;q<8;q++) if(!z.count(q)) anc=q;}
 int chi[8]; {/* chirality of cubie q: parity of number of coordinates equal to 3 (index = 4a+2b+c order of itertools.product) */ for(int q=0;q<8;q++) chi[q]=__builtin_popcount(q)&1;}
 auto ord=[&](int cub,int p){p=((p%3)+3)%3; return chi[cub]? (3-p)%3:p;}; auto posi=[&](int stic){int ax=axs[stic]; return chi[cubie[stic]]?(3-ax)%3:ax;}; auto tw=[&](int stic){int ax=axs[stic]; return chi[cubie[stic]]? (3-ax)%3:ax;}; fprintf(stderr,"anchor cubie %d\n",anc);
 #pragma omp parallel
 { seed_seq sq{seed,omp_get_thread_num(),mode,Dm}; mt19937_64 g(sq); auto U=[&]{return uniform_real_distribution<double>()(g);};
 vector<float> mine; vector<long> my(thr.size(),0); long bad=0;
 #pragma omp for schedule(static)
 for(long i=0;i<n;i++){ int S[3][24]; vector<int> wd; for(int k=0;k<3;k++)for(int j=0;j<24;j++)S[k][j]=j; int r=Dm,last=-1; auto ap=[&](int ax,const array<int,3>&t){for(int l=0;l<3;l++)for(int q=0;q<t[l];q++)for(int k=0;k<3;k++)for(int j=0;j<24;j++)S[k][j]=pm[k][ax][l][S[k][j]];};
  int Kp[7]; if(mode){ for(int k=0;k<2;k++) for(int j=23;j>0;j--) swap(S[k][j],S[k][uniform_int_distribution<int>(0,j)(g)]);
    int P[7]; for(int q=0;q<7;q++)P[q]=cubie[K7[q]]; for(int j=6;j>0;j--) swap(P[j],P[uniform_int_distribution<int>(0,j)(g)]); int sum=0; for(int q=0;q<7;q++){int o=q<6?uniform_int_distribution<int>(0,2)(g):(12-sum)%3; if(q<6)sum+=o; for(int x=0;x<3;x++) if(tw(stk[P[q]][x])==o) Kp[q]=stk[P[q]][x]; } }
  else while(1){ int na=last<0?3:2; double tot=1; for(int co=1;co<=3&&co<=r;co++) tot+=na*T[co].size()*G[r-co]; double x=U()*tot-1; if(x<0)break; int co=1; while(co<3&&co<r&& x>=na*T[co].size()*G[r-co]){x-=na*T[co].size()*G[r-co];co++;}
    int ax; do ax=g()%3; while(ax==last); last=ax; auto&t=T[co][g()%T[co].size()]; ap(ax,t); wd.push_back(ax*64+t[0]+4*t[1]+16*t[2]); r-=co; }
  const int*W=S[0],*C=S[1]; if(!mode){int sm=0; for(int q=0;q<7;q++){Kp[q]=S[2][K7[q]]; sm+=tw(Kp[q]);} if(sm%3) bad++;} D e=0;
  D E[5]={0,0,0,0,0}; for(int p=0;p<24;p++){ E[0]+=w[p][W[p]]; E[1]+=c_[face[p]][C[p]]; for(int q=0;q<p;q++){E[0]+=fWW[p][q][W[p]][W[q]]; E[1]+=fCC[p][q][C[p]][C[q]];} for(int q=0;q<24;q++) E[2]+=fWC[p][q][W[p]][C[q]]; for(int q=0;q<7;q++){E[3]+=fWK[p][q][W[p]][Kp[q]]; E[4]+=fCK[p][q][C[p]][Kp[q]];} }
  for(int p=0;p<7;p++){E[4]+=k_[p][Kp[p]]; for(int q=0;q<p;q++)E[4]+=fKK[p][q][Kp[p]][Kp[q]];}
  e=E[0]+E[1]+E[2]+E[3]+E[4];
  if(e<=cut){ mine.push_back(e); for(int z=0;z<5;z++) mine.push_back(E[z]); int KK[24]; for(int z=0;z<24;z++)KK[z]=mode?-1:S[2][z];
    if(mode){ // reconstruct all stickers from the reference stickers (cyclic order at each cubie)
      for(int q=0;q<7;q++){int h=K7[q]; for(int x=1;x<3;x++){ int hs=stk[cubie[h]][ord(cubie[h],posi(h)+x)]; KK[hs]=stk[cubie[Kp[q]]][ord(cubie[Kp[q]],posi(Kp[q])+x)];} KK[h]=Kp[q];} for(int x=0;x<3;x++) KK[stk[anc][x]]=stk[anc][x]; }
    for(auto&x:F){const int*A=x.ty==2?C:W,*B=x.ty==0?W:x.ty==3?KK:C; double y=0; for(int s=0;s<24;s++)for(int t=0;t<24;t++) y+=x.u[s][t]*x.v[A[s]][B[t]]; mine.push_back(y);} }
   if(e<=cut){
#pragma omp critical(dmp)
 { static FILE*df=fopen("dump.bin","wb"); int rec[24+24+7+40]; for(int z=0;z<24;z++){rec[z]=W[z];rec[24+z]=C[z];} for(int z=0;z<7;z++)rec[48+z]=Kp[z]; for(int z=0;z<40;z++)rec[55+z]=z<(int)wd.size()?wd[z]:-1; fwrite(rec,4,95,df); fflush(df);} }
   for(size_t z=0;z<thr.size();z++) my[z]+=(e<=thr[z]); }
 #pragma omp critical
 { out.insert(out.end(),mine.begin(),mine.end()); for(size_t z=0;z<thr.size();z++) cnt[z]+=my[z]; if(bad) fprintf(stderr,"BAD twist %ld\n",bad);} }
 printf("mode %d D %d seed %d n %ld",mode,Dm,seed,n); for(size_t z=0;z<thr.size();z++) printf("  L<=%.3f: %ld",thr[z],cnt[z]); puts("");
 fprintf(stderr,"kept %zu\n",out.size()/NC); f=fopen(a[7],"wb"); fwrite(out.data(),4,out.size(),f); fclose(f); }
