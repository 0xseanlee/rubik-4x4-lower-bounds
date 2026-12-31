// Joint density r(o -> q) at cost <= D for up to six labelled pieces (OBTM, all alternating words). Single precision, eleven arrays of 24^m, scaled by 1/lam per unit of cost.
// usage: lab6 OUT D  w:<piece> ... k:<free corner 0..6> ... x:<centre slot> ...
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef float R; int pm[3][3][3][24]; int face[24],K7[7];
int main(int c,char**a){ FILE*f=fopen("perms.bin","rb"); if(!fread(pm,sizeof pm,1,f))return 1; fclose(f); f=fopen("energy_D35.bin","rb"); if(!fread(face,sizeof face,1,f)||!fread(K7,sizeof K7,1,f))return 1; fclose(f);
 int DD=atoi(a[2]); vector<int> ty,o; for(int i=3;i<c;i++){int t=a[i][0]=='k'?1:a[i][0]=='x'?2:0;ty.push_back(t);int p=atoi(a[i]+2);o.push_back(t==1?K7[p]:p);} int m=o.size(); size_t N=1;for(int i=0;i<m;i++)N*=24;
 static int P[3][3][3][4][24]; for(int t=0;t<3;t++)for(int ax=0;ax<3;ax++)for(int cu=0;cu<3;cu++)for(int k=0;k<4;k++)for(int s=0;s<24;s++){int x=s;for(int l=cu;l<3;l++)for(int q=0;q<k;q++)x=pm[t==1?2:t==2?1:0][ax][l][x];P[t][ax][cu][k][s]=x;}
 int hi=m-min(m,3); size_t nh=1;for(int i=0;i<hi;i++)nh*=24; size_t nl=N/nh; vector<int> hp(36*nh),lp(36*nl); auto pid=[&](int ax,int cu,int k){return (ax*3+cu)*4+k;};
 for(int ax=0;ax<3;ax++)for(int cu=0;cu<3;cu++)for(int k=1;k<4;k++){ for(size_t h=0;h<nh;h++){size_t z=h,r=0,mu=1;for(int i=hi-1;i>=0;i--){r+=mu*P[ty[i]][ax][cu][k][z%24];mu*=24;z/=24;}hp[pid(ax,cu,k)*nh+h]=r;} for(size_t h=0;h<nl;h++){size_t z=h,r=0,mu=1;for(int i=m-1;i>=hi;i--){r+=mu*P[ty[i]][ax][cu][k][z%24];mu*=24;z/=24;}lp[pid(ax,cu,k)*nl+h]=r;} }
 const double lam=20.7305096; const R il=1/lam; typedef unique_ptr<R[]> V; auto mk=[&](){V v(new R[N]);
   #pragma omp parallel for schedule(static)
   for(size_t i=0;i<N;i++)v[i]=0; return v;};
 V G[3],H2[3],H1[3],tmp=mk(),tot=mk(); for(int x=0;x<3;x++){G[x]=mk();H2[x]=mk();H1[x]=mk();}
 auto S=[&](int ax,int cu,V&in){ R*O=tmp.get(); const R*I=in.get();
   #pragma omp parallel for schedule(static)
   for(size_t h=0;h<nh;h++){ const R*A=I+(size_t)hp[pid(ax,cu,1)*nh+h]*nl,*B=I+(size_t)hp[pid(ax,cu,2)*nh+h]*nl,*C=I+(size_t)hp[pid(ax,cu,3)*nh+h]*nl; const int*x=&lp[pid(ax,cu,1)*nl],*y=&lp[pid(ax,cu,2)*nl],*z=&lp[pid(ax,cu,3)*nl]; R*Q=O+h*nl; for(size_t l=0;l<nl;l++)Q[l]=il*(A[x[l]]+B[y[l]]+C[z[l]]); }
   swap(in,tmp); };
 size_t i0=0;for(int i=0;i<m;i++)i0=i0*24+o[i]; tot[i0]=1; for(int x=0;x<3;x++)G[x][i0]=H2[x][i0]=H1[x][i0]=1; double W=1;
 for(int d=1;d<=DD;d++){ for(int x=0;x<3;x++){S(x,2,G[x]);S(x,1,H2[x]);S(x,0,H1[x]);} double w=0;
  #pragma omp parallel for schedule(static) reduction(+:w)
  for(size_t i=0;i<N;i++){ R F[3],t=0; for(int x=0;x<3;x++){F[x]=G[x][i]+H2[x][i]+H1[x][i];t+=F[x];} w+=t; tot[i]=tot[i]*il+t; for(int x=0;x<3;x++){R g=t-F[x],X3=G[x][i],X2=H2[x][i];G[x][i]=g;H2[x][i]=g+X3;H1[x][i]=g+X3+X2;} } W=W/lam+w; }
 int nw=0,nk=0,nx=0;for(int t:ty)t==1?nk++:t==2?nx++:nw++; double Q=1;for(int i=0;i<nw;i++)Q*=24-i;for(int i=0;i<nx;i++)Q*=24-i;for(int i=0;i<nk;i++)Q*=21-3*i; size_t reach=0,am=0;double mn=1e99,mx=0,s2=0;
 #pragma omp parallel for reduction(+:reach,s2)
 for(size_t i=0;i<N;i++)if(tot[i]>0){reach++;double r=tot[i]/W*Q;tot[i]=r;s2+=r*r;} for(size_t i=0;i<N;i++)if(tot[i]>0){if(tot[i]<mn){mn=tot[i];am=i;}mx=max(mx,(double)tot[i]);}
 printf("D=%d words %.10e placements %.0f reached %zu  min %.6f max %.4f  E_u r^2 = %.6f\n",DD,W*pow(lam,DD),Q,reach,mn,mx,s2/Q); size_t z=am; vector<int> q(m); for(int i=m-1;i>=0;i--){q[i]=z%24;z/=24;} printf("coldest target:");for(int x:q)printf(" %d",x);puts("");
 FILE*g=fopen(a[1],"wb"); fwrite(tot.get(),4,N,g); fclose(g); }
