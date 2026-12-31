// Exact-in-double DP: a wings + b corners as labelled pieces, OBTM, all alternating words of cost <= D. Density r(o -> q) for every placement q of the chosen pieces.
// usage: lab5 D  w:<piece> ... k:<free corner index 0..6> ...   (at most 5 pieces, wings first)
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef double D; int pm[3][3][3][24]; int face[24],K7[7],st[24][2];
int main(int c,char**a){ FILE*f=fopen("perms.bin","rb"); if(!fread(pm,sizeof pm,1,f))return 1; fclose(f); f=fopen("energy_D35.bin","rb"); if(!fread(face,sizeof face,1,f)||!fread(K7,sizeof K7,1,f))return 1; fclose(f);
 int DD=atoi(a[1]); vector<int> ty,o; for(int i=2;i<c;i++){int t=a[i][0]=='k'?1:a[i][0]=='x'?2:0;ty.push_back(t);int p=atoi(a[i]+2);o.push_back(t==1?K7[p]:p);} int m=o.size(); size_t N=1;for(int i=0;i<m;i++)N*=24;
 // coordinate permutations: turn of layers >= l+1 by k quarter turns; pm[kind][axis][layer-1]
 static int P[3][3][3][4][24]; for(int t=0;t<3;t++)for(int ax=0;ax<3;ax++)for(int cu=0;cu<3;cu++)for(int k=0;k<4;k++)for(int s=0;s<24;s++){int x=s;for(int l=cu;l<3;l++)for(int q=0;q<k;q++)x=pm[t==1?2:t==2?1:0][ax][l][x];P[t][ax][cu][k][s]=x;}
 int hi=m-min(m,3); size_t nh=1;for(int i=0;i<hi;i++)nh*=24; size_t nl=N/nh; vector<int> hp(36*nh),lp(36*nl); auto pid=[&](int ax,int cu,int k){return (ax*3+cu)*4+k;};
 for(int ax=0;ax<3;ax++)for(int cu=0;cu<3;cu++)for(int k=1;k<4;k++){ for(size_t h=0;h<nh;h++){size_t z=h,r=0,mu=1;for(int i=hi-1;i>=0;i--){r+=mu*P[ty[i]][ax][cu][k][z%24];mu*=24;z/=24;}hp[pid(ax,cu,k)*nh+h]=r;} for(size_t h=0;h<nl;h++){size_t z=h,r=0,mu=1;for(int i=m-1;i>=hi;i--){r+=mu*P[ty[i]][ax][cu][k][z%24];mu*=24;z/=24;}lp[pid(ax,cu,k)*nl+h]=r;} }
 auto S=[&](int ax,int cu,const vector<D>&in,vector<D>&out){
   #pragma omp parallel for schedule(static)
   for(size_t h=0;h<nh;h++){ const D*A=&in[hp[pid(ax,cu,1)*nh+h]*nl],*B=&in[hp[pid(ax,cu,2)*nh+h]*nl],*C=&in[hp[pid(ax,cu,3)*nh+h]*nl]; const int*x=&lp[pid(ax,cu,1)*nl],*y=&lp[pid(ax,cu,2)*nl],*z=&lp[pid(ax,cu,3)*nl]; D*O=&out[h*nl]; for(size_t l=0;l<nl;l++)O[l]=A[x[l]]+B[y[l]]+C[z[l]]; } };
 vector<vector<D>> G(3,vector<D>(N,0)),H2(3,vector<D>(N,0)),H1(3,vector<D>(N,0)),X3(3,vector<D>(N)),X2(3,vector<D>(N)),F(3,vector<D>(N)); vector<D> X1(N),tot(N,0); size_t i0=0;for(int i=0;i<m;i++)i0=i0*24+o[i]; tot[i0]=1; for(int x=0;x<3;x++)G[x][i0]=H2[x][i0]=H1[x][i0]=1; D W=1; // scaled by 1/20^c to stay in range
 for(int d=1;d<=DD;d++){ for(int x=0;x<3;x++){S(x,2,G[x],X3[x]);S(x,1,H2[x],X2[x]);S(x,0,H1[x],X1);
   #pragma omp parallel for schedule(static)
   for(size_t i=0;i<N;i++)F[x][i]=X3[x][i]+X2[x][i]+X1[i]; }
  D w=0;
  #pragma omp parallel for schedule(static) reduction(+:w)
  for(size_t i=0;i<N;i++){D t=F[0][i]+F[1][i]+F[2][i];w+=t;tot[i]+=t;for(int x=0;x<3;x++){D g=t-F[x][i];G[x][i]=g;g+=X3[x][i];H2[x][i]=g;H1[x][i]=g+X2[x][i];}} W+=w; }
 // number of admissible placements
 int nw=0,nk=0;for(int t:ty)t?nk++:nw++; D Q=1;for(int i=0;i<nw;i++)Q*=24-i;for(int i=0;i<nk;i++)Q*=21-3*i; size_t reach=0,am=0;D mn=1e99,mx=0; for(size_t i=0;i<N;i++)if(tot[i]>0){reach++;D r=tot[i]/W*Q;if(r<mn){mn=r;am=i;}mx=max(mx,r);} printf("D=%d words %.12e placements %.0f reached %zu  min %.6f max %.4f\n",DD,W,Q,reach,mn,mx);
 vector<int> q(m);{size_t z=am;for(int i=m-1;i>=0;i--){q[i]=z%24;z/=24;}} printf("coldest target:");for(int x:q)printf(" %d",x);puts("");
 // marginal densities at the coldest target and Moebius terms
 vector<D> rT(1<<m); for(int T=0;T<(1<<m);T++){ D s=0; for(size_t i=0;i<N;i++)if(tot[i]>0){size_t z=i;bool ok=true;for(int j=m-1;j>=0;j--){if((T>>j&1)&&(int)(z%24)!=q[j]){ok=false;break;}z/=24;}if(ok)s+=tot[i];} int a1=0,b1=0;for(int j=0;j<m;j++)if(T>>j&1)ty[j]?b1++:a1++; D qq=1;for(int i=0;i<a1;i++)qq*=24-i;for(int i=0;i<b1;i++)qq*=21-3*i; rT[T]=s/W*qq; }
 vector<D> lev(m+1,0),mxs(m+1,0); for(int S1=0;S1<(1<<m);S1++){D k=0;for(int T=S1;;T=(T-1)&S1){k+=(__builtin_popcount(S1^T)&1?-1:1)*rT[T];if(!T)break;}lev[__builtin_popcount(S1)]+=k;mxs[__builtin_popcount(S1)]=max(mxs[__builtin_popcount(S1)],fabs(k));} printf("Moebius terms by number of pieces: ");D cs=0;for(int k=0;k<=m;k++){cs+=lev[k];printf(" [%d] %+.5f (sum %.5f, largest %.4f)",k,lev[k],cs,mxs[k]);}puts("");
 D lp2=0;for(int i=0;i<m;i++)lp2+=log(rT[1<<i]);for(int i=0;i<m;i++)for(int j=0;j<i;j++)lp2+=log(rT[1<<i|1<<j]/rT[1<<i]/rT[1<<j]);printf("pair-model value at this target %.5f\n",exp(lp2)); if(m<=5){string nm="../cp24/labx_";for(int i=2;i<c;i++)nm+=string(a[i]).substr(0,1)+string(a[i]+2)+"_";FILE*g=fopen((nm+to_string(DD)+".bin").c_str(),"wb");vector<float> R(N);for(size_t i=0;i<N;i++)R[i]=tot[i]/W*Q;fwrite(R.data(),4,N,g);fclose(g);} }
