// minimise / sample the pair-approximate log density over full positions
#include <bits/stdc++.h>
using namespace std; typedef double D;
int face[24],K7[7],st[24][2]; static D w[24][24],c[6][24],k[7][24],ww[24][24][24][24],wc[24][6][24][24],cc[6][6][24][24],wk[24][7][24][24],ck[6][7][24][24],kk[7][7][24][24];
static D CC[24][24][24][24],WC[24][24][24][24],CK[24][7][24][24];
mt19937_64 rng(1); D U(){return uniform_real_distribution<D>()(rng);}
int W[24],C[24],Kp[7],Ko[7]; // slot of wing i, slot of centre piece i, cubie slot index (0..6) & ori of corner i
int cubslot[7], stick[8][3]; int onC=1,onW=1,onK=1;
D ew(int i,int s){D e=w[i][s]; for(int j=0;j<24;j++){ if(j!=i) e+=ww[i][j][s][W[j]]; if(onC) e+=WC[i][j][s][C[j]];} if(onK)for(int q=0;q<7;q++) e+=wk[i][q][s][stick[cubslot[Kp[q]]][Ko[q]]]; return e;}
D ec(int i,int s){D e=c[face[i]][s]; for(int j=0;j<24;j++){ if(j!=i) e+=CC[i][j][s][C[j]]; if(onW)e+=WC[j][i][W[j]][s];} if(onK)for(int q=0;q<7;q++) e+=CK[i][q][s][stick[cubslot[Kp[q]]][Ko[q]]]; return e;}
D ekall(){D e=0; for(int q=0;q<7;q++){int s=stick[cubslot[Kp[q]]][Ko[q]]; e+=k[q][s]; for(int r=0;r<q;r++) e+=kk[q][r][s][stick[cubslot[Kp[r]]][Ko[r]]]; if(onW)for(int i=0;i<24;i++) e+=wk[i][q][W[i]][s]; if(onC)for(int i=0;i<24;i++) e+=CK[i][q][C[i]][s];} return e;}
D total(){D e=0; if(onK) e+=ekall(); for(int i=0;i<24;i++){ if(onW){e+=w[i][W[i]]; for(int j=0;j<i;j++) e+=ww[i][j][W[i]][W[j]];} if(onC){e+=c[face[i]][C[i]]; for(int j=0;j<i;j++) e+=CC[i][j][C[i]][C[j]];} if(onW&&onC) for(int j=0;j<24;j++) e+=WC[i][j][W[i]][C[j]];} return e;}
void rnd(){iota(W,W+24,0);shuffle(W,W+24,rng);iota(C,C+24,0);shuffle(C,C+24,rng);iota(Kp,Kp+7,0);shuffle(Kp,Kp+7,rng);int s=0;for(int i=0;i<6;i++){Ko[i]=rng()%3;s+=Ko[i];}Ko[6]=(12-s)%3; }
int main(int n,char**v){ FILE*f=fopen(v[1],"rb"); auto R=[&](void*p,size_t b){ if(fread(p,1,b,f)!=b) exit(1);};
 R(face,sizeof face);R(K7,sizeof K7);R(st,sizeof st);R(w,sizeof w);R(c,sizeof c);R(k,sizeof k);R(ww,sizeof ww);R(wc,sizeof wc);R(cc,sizeof cc);R(wk,sizeof wk);R(ck,sizeof ck);R(kk,sizeof kk);
 if(n>2){onW=strchr(v[2],'W')!=0;onC=strchr(v[2],'C')!=0;onK=strchr(v[2],'K')!=0;}
 for(int i=0;i<24;i++)for(int j=0;j<24;j++)for(int s=0;s<24;s++)for(int t=0;t<24;t++){CC[i][j][s][t]=cc[face[i]][face[j]][s][t];WC[i][j][s][t]=wc[i][face[j]][s][t]; if(j<7)CK[i][j][s][t]=ck[face[i]][j][s][t];}
 int q=0; for(int i=0;i<24;i++) stick[st[i][0]][st[i][1]]=i; // ori index = axis of reference sticker (only relative coldness matters)
 // home cubies
 for(int i=0;i<7;i++) cubslot[i]=st[K7[i]][0];
 // random stats
 D m=0,m2=0,me=0; int NS=20000; for(int t=0;t<NS;t++){rnd();D e=total();m+=e;m2+=e*e;me+=exp(e);} m/=NS; printf("random: mean logR %.5f sd %.5f mean R %.5f\n",m,sqrt(m2/NS-m*m),me/NS);
 D best=1e9; for(int rep=0;rep<12;rep++){ rnd(); D e=total(); int IT=3000000; for(int it=0;it<IT;it++){ D T=0.05*pow(1e-3,(D)it/IT); int ty=rng()%3; D d=0;
   if(ty==0&&onW){int a=rng()%24,b=rng()%24;if(a==b)continue;int sa=W[a],sb=W[b]; D o=ew(a,sa)+ew(b,sb)-ww[a][b][sa][sb]; W[a]=sb;W[b]=sa; D nn=ew(a,sb)+ew(b,sa)-ww[a][b][sb][sa]; d=nn-o; if(d>0&&U()>=exp(-d/T)){W[a]=sa;W[b]=sb;d=0;}}
   else if(ty==1&&onC){int a=rng()%24,b=rng()%24;if(face[a]==face[b])continue;int sa=C[a],sb=C[b]; D o=ec(a,sa)+ec(b,sb)-CC[a][b][sa][sb]; C[a]=sb;C[b]=sa; D nn=ec(a,sb)+ec(b,sa)-CC[a][b][sb][sa]; d=nn-o; if(d>0&&U()>=exp(-d/T)){C[a]=sa;C[b]=sb;d=0;}}
   else if(ty==2&&onK){int P[7],O[7];memcpy(P,Kp,28);memcpy(O,Ko,28); D o=ekall(); int a=rng()%7,b=rng()%7; if(a==b)continue; swap(Kp[a],Kp[b]); int r=rng()%3; Ko[a]=(Ko[a]+r)%3;Ko[b]=(Ko[b]+3-r)%3; d=ekall()-o; if(d>0&&U()>=exp(-d/T)){memcpy(Kp,P,28);memcpy(Ko,O,28);d=0;}}
   e+=d; }
  D e2=total(); best=min(best,e2); printf("rep %d min logR %.5f (check %.5f) R=%.4f\n",rep,e2,e,exp(e2));fflush(stdout);} printf("BEST log %.5f  R %.5f\n",best,exp(best)); }
