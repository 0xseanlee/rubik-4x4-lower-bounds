// OBTM D=35: densities r(o->q) for ALL triples of labelled wings and corners (24 wings + 7 free corners = 31 pieces), exact DP in double, stored as float. Output tri.bin: for i<j<k 24^3 floats of log r. Also pairs and singles.
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef double D; int pm[3][3][3][24]; int face[24],K7[7];
static int P[2][9][4][24]; const int DD=35;
int main(){ FILE*f=fopen("perms.bin","rb"); if(!fread(pm,sizeof pm,1,f))return 1; fclose(f); f=fopen("energy_D35.bin","rb"); if(!fread(face,sizeof face,1,f)||!fread(K7,sizeof K7,1,f))return 1; fclose(f);
 for(int t=0;t<2;t++)for(int ax=0;ax<3;ax++)for(int cu=0;cu<3;cu++)for(int k=0;k<4;k++)for(int s=0;s<24;s++){int x=s;for(int l=cu;l<3;l++)for(int q=0;q<k;q++)x=pm[t?2:0][ax][l][x];P[t][ax*3+cu][k][s]=x;}
 int np=31; auto ty=[&](int i){return i>=24;}; auto st=[&](int i){return i<24?i:K7[i-24];}; vector<array<int,3>> tr; for(int i=0;i<np;i++)for(int j=i+1;j<np;j++)for(int k=j+1;k<np;k++)tr.push_back({i,j,k}); vector<float> out(tr.size()*13824); D t0=omp_get_wtime();
 #pragma omp parallel
 { const int N=13824; vector<vector<D>> G(3,vector<D>(N)),H2(3,vector<D>(N)),H1(3,vector<D>(N)),X3(3,vector<D>(N)),X2(3,vector<D>(N)),F(3,vector<D>(N)); vector<D> X1(N),tot(N); vector<int> ix(27*N);
 #pragma omp for schedule(dynamic,8)
 for(size_t z=0;z<tr.size();z++){ auto o=tr[z]; int T[3]={ty(o[0]),ty(o[1]),ty(o[2])}; 
   auto S=[&](int pl,const vector<D>&in,vector<D>&o2){ const int*a1=P[T[0]][pl][1],*a2=P[T[0]][pl][2],*a3=P[T[0]][pl][3],*b1=P[T[1]][pl][1],*b2=P[T[1]][pl][2],*b3=P[T[1]][pl][3],*c1=P[T[2]][pl][1],*c2=P[T[2]][pl][2],*c3=P[T[2]][pl][3]; for(int x=0;x<24;x++)for(int y=0;y<24;y++){const D*A=&in[(a1[x]*24+b1[y])*24],*B=&in[(a2[x]*24+b2[y])*24],*C=&in[(a3[x]*24+b3[y])*24];D*O=&o2[(x*24+y)*24];for(int w=0;w<24;w++)O[w]=A[c1[w]]+B[c2[w]]+C[c3[w]];} };
   for(int x=0;x<3;x++){fill(G[x].begin(),G[x].end(),0);fill(H2[x].begin(),H2[x].end(),0);fill(H1[x].begin(),H1[x].end(),0);} fill(tot.begin(),tot.end(),0); int i0=(st(o[0])*24+st(o[1]))*24+st(o[2]); tot[i0]=1;for(int x=0;x<3;x++)G[x][i0]=H2[x][i0]=H1[x][i0]=1; D W=1;
   for(int d=1;d<=DD;d++){ for(int x=0;x<3;x++){S(x*3+2,G[x],X3[x]);S(x*3+1,H2[x],X2[x]);S(x*3,H1[x],X1);for(int i=0;i<N;i++)F[x][i]=X3[x][i]+X2[x][i]+X1[i];} D w=0;for(int i=0;i<N;i++){D t=F[0][i]+F[1][i]+F[2][i];w+=t;tot[i]+=t;for(int x=0;x<3;x++){D g=t-F[x][i];G[x][i]=g;g+=X3[x][i];H2[x][i]=g;H1[x][i]=g+X2[x][i];}} W+=w; }
   int nw=3-T[0]-T[1]-T[2];D Q=1;for(int i=0;i<nw;i++)Q*=24-i;for(int i=0;i<3-nw;i++)Q*=21-3*i; for(int i=0;i<N;i++)out[z*N+i]=tot[i]>0?(float)log(tot[i]/W*Q):50.f; } }
 f=fopen("../sem2/tri.bin","wb");fwrite(out.data(),4,out.size(),f);fclose(f); printf("%zu triples, %.0f s\n",tr.size(),omp_get_wtime()-t0); }
