// Exact-in-double test of split bounds for the >k-piece remainder of E_w[h] on a cluster of m <= 5 labelled pieces (OBTM, all canonical words of cost <= D).
// Words are cut at the first syllable boundary with cost >= n0; strata = (last axis b, cost n in {n0,n0+1,n0+2}); no straddle term.
// Column "max over x": sum p_i max_x (part of g_i[h] beyond k pieces)(x); it needs no information about the first half (no collision number).
// usage (start in p7/): split D n0 k  w:<piece> ... k:<free corner 0..6> ...
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef double D; typedef vector<D> V; int pm[3][3][3][24]; int face[24],K7[7],st[24][2];
int m; size_t N,nh,nl; vector<int> ty,o,hp,lp; static int P[2][3][3][4][24]; vector<char> adm; D Qs;
inline int pid(int ax,int cu,int k){return (ax*3+cu)*4+k;}
void S(int ax,int cu,const V&in,V&out){
 #pragma omp parallel for schedule(static)
 for(size_t h=0;h<nh;h++){ const D*A=&in[(size_t)hp[pid(ax,cu,1)*nh+h]*nl],*B=&in[(size_t)hp[pid(ax,cu,2)*nh+h]*nl],*C=&in[(size_t)hp[pid(ax,cu,3)*nh+h]*nl]; const int*x=&lp[pid(ax,cu,1)*nl],*y=&lp[pid(ax,cu,2)*nl],*z=&lp[pid(ax,cu,3)*nl]; D*O=&out[h*nl]; for(size_t l=0;l<nl;l++)O[l]=A[x[l]]+B[y[l]]+C[z[l]]; } }
D dot(const V&a,const V&b){D s=0;
 #pragma omp parallel for reduction(+:s) schedule(static)
 for(size_t i=0;i<N;i++)s+=a[i]*b[i]; return s;}
// S_{a,k}(in): sum over syllables of axis a with cost k ; e1,e2,e3 elementary symmetric in the three cut operators
void syl(int a,const V&in,V&e1,V&e2,V&e3,V&t0,V&t1,V&t2,V&u){ S(a,0,in,t0);S(a,1,in,t1);S(a,2,in,t2); for(size_t i=0;i<N;i++)e1[i]=t0[i]+t1[i]+t2[i]; S(a,0,t1,e2);S(a,0,t2,u);for(size_t i=0;i<N;i++)e2[i]+=u[i]; S(a,1,t2,u);for(size_t i=0;i<N;i++)e2[i]+=u[i]; S(a,0,u,e3);}
// run the word recursion from start vector s: X[a][c] = words of cost exactly c (<=C) not ending in axis a, applied to s; F[a][c] = ending in a
struct Run{ vector<vector<V>> X,F; vector<V> tot; };
// strata: forward: words with cost n>=n0 whose last syllable (axis b) starts at cost < n0.
void recur(const V&s,int C,vector<V>*accX,const vector<int>&ms,vector<V>*str,int n0,V*cum){
 // keeps only the last three costs. accX[b*|ms|+j] = sum_{c<=ms[j]} X_b[c] ; str[b*3+(n-n0)] forward strata ; cum = sum_{c<=C} of all words
 vector<array<V,4>> X(3); vector<array<array<V,4>,3>> E(3); // E[a][k-1][c mod 4] = S_{a,k} X_a[c]
 for(int a=0;a<3;a++){for(int j=0;j<4;j++){X[a][j]=V(N,0);for(int k=0;k<3;k++)E[a][k][j]=V(N,0);}X[a][0]=s;}
 if(cum)*cum=s; if(accX)for(int b=0;b<3;b++)for(size_t j=0;j<ms.size();j++)(*accX)[b*ms.size()+j]=s;
 V t0(N),t1(N),t2(N),u(N),tot(N); vector<V> F(3,V(N));
 for(int a=0;a<3;a++)syl(a,X[a][0],E[a][0][0],E[a][1][0],E[a][2][0],t0,t1,t2,u);
 for(int c=1;c<=C;c++){ for(int a=0;a<3;a++){ V&f=F[a]; fill(f.begin(),f.end(),0); for(int k=1;k<=3&&k<=c;k++){const V&e=E[a][k-1][(c-k)&3];
      if(str&&c>=n0&&c-k<n0){ V&q=(*str)[a*3+c-n0]; for(size_t i=0;i<N;i++)q[i]+=e[i]; }
      for(size_t i=0;i<N;i++)f[i]+=e[i];} }
   if(str&&c==n0+2)return;
   #pragma omp parallel for schedule(static)
   for(size_t i=0;i<N;i++)tot[i]=F[0][i]+F[1][i]+F[2][i];
   if(cum)for(size_t i=0;i<N;i++)(*cum)[i]+=tot[i];
   for(int a=0;a<3;a++){V&x=X[a][c&3];for(size_t i=0;i<N;i++)x[i]=tot[i]-F[a][i]; if(accX)for(size_t j=0;j<ms.size();j++)if(c<=ms[j]){V&q=(*accX)[a*ms.size()+j];for(size_t i=0;i<N;i++)q[i]+=x[i];} syl(a,x,E[a][0][c&3],E[a][1][c&3],E[a][2][c&3],t0,t1,t2,u);} } }
vector<vector<int>> sub; // index maps per subset
struct Sb{vector<int> idx;size_t n;D cnt;}; vector<vector<Sb>> SS; // SS[k] subsets of size k
void applyM(const vector<Sb>&L,const V&f,V&out){ fill(out.begin(),out.end(),0); for(auto&s:L){ V a(s.n,0); 
   #pragma omp parallel
   { V b(s.n,0);
   #pragma omp for schedule(static) nowait
   for(size_t i=0;i<N;i++)if(adm[i])b[s.idx[i]]+=f[i];
   #pragma omp critical
   for(size_t i=0;i<s.n;i++)a[i]+=b[i]; }
   #pragma omp parallel for schedule(static)
   for(size_t i=0;i<N;i++)if(adm[i])out[i]+=a[s.idx[i]]/s.cnt; } }
V proj(int k,const V&f){ // orthogonal projection onto functions of <= k pieces (uniform measure), conjugate gradients
 V g(N,0); if(k==0){D s=0;for(size_t i=0;i<N;i++)if(adm[i])s+=f[i];s/=Qs;for(size_t i=0;i<N;i++)if(adm[i])g[i]=s;return g;}
 V r(N),p(N),Mp(N); applyM(SS[k],f,r); p=r; D rr=dot(r,r),r0=rr; for(int it=0;it<200&&rr>1e-26*r0;it++){applyM(SS[k],p,Mp);D al=rr/dot(p,Mp);for(size_t i=0;i<N;i++){g[i]+=al*p[i];r[i]-=al*Mp[i];}D n=dot(r,r),be=n/rr;rr=n;for(size_t i=0;i<N;i++)p[i]=r[i]+be*p[i];} return g; }
int main(int c,char**a){ FILE*f=fopen("perms.bin","rb"); if(!fread(pm,sizeof pm,1,f))return 1; fclose(f); f=fopen("energy_D35.bin","rb"); if(!fread(face,sizeof face,1,f)||!fread(K7,sizeof K7,1,f))return 1; fclose(f);
 int DD=atoi(a[1]),n0=atoi(a[2]),kk=atoi(a[3]); for(int i=4;i<c;i++){int t=a[i][0]=='k';ty.push_back(t);int p=atoi(a[i]+2);o.push_back(t?K7[p]:p);} m=o.size(); N=1;for(int i=0;i<m;i++)N*=24;
 for(int t=0;t<2;t++)for(int ax=0;ax<3;ax++)for(int cu=0;cu<3;cu++)for(int k=0;k<4;k++)for(int s=0;s<24;s++){int x=s;for(int l=cu;l<3;l++)for(int q=0;q<k;q++)x=pm[t?2:0][ax][l][x];P[t][ax][cu][k][s]=x;}
 int hi=m-min(m,3); nh=1;for(int i=0;i<hi;i++)nh*=24; nl=N/nh; hp.assign(36*nh,0);lp.assign(36*nl,0);
 for(int ax=0;ax<3;ax++)for(int cu=0;cu<3;cu++)for(int k=1;k<4;k++){ for(size_t h=0;h<nh;h++){size_t z=h,r=0,mu=1;for(int i=hi-1;i>=0;i--){r+=mu*P[ty[i]][ax][cu][k][z%24];mu*=24;z/=24;}hp[pid(ax,cu,k)*nh+h]=r;} for(size_t h=0;h<nl;h++){size_t z=h,r=0,mu=1;for(int i=m-1;i>=hi;i--){r+=mu*P[ty[i]][ax][cu][k][z%24];mu*=24;z/=24;}lp[pid(ax,cu,k)*nl+h]=r;} }
 V s0(N,0); size_t i0=0;for(int i=0;i<m;i++)i0=i0*24+o[i]; s0[i0]=1; V r35; recur(s0,DD,nullptr,{},nullptr,0,&r35); adm.assign(N,0); size_t rc=0; for(size_t i=0;i<N;i++)if(r35[i]>0){adm[i]=1;rc++;} int nw=0,nk=0;for(int t:ty)t?nk++:nw++; Qs=1;for(int i=0;i<nw;i++)Qs*=24-i;for(int i=0;i<nk;i++)Qs*=21-3*i; if(rc!=(size_t)Qs){printf("reached %zu of %.0f\n",rc,Qs);return 1;} D L=0;for(D x:r35)L+=x; for(D&x:r35)x*=Qs/L; size_t q=0;D mn=1e9;for(size_t i=0;i<N;i++)if(adm[i]&&r35[i]<mn){mn=r35[i];q=i;}
 printf("pieces"); for(int i=4;i<c;i++)printf(" %s",a[i]); printf(" ; |Q| = %.0f ; |L| = %.12e ; coldest density %.6f, home density %.4f\n",Qs,L,mn,r35[i0]);
 SS.resize(m+1); for(int k=1;k<=m;k++)for(int T=0;T<(1<<m);T++)if(__builtin_popcount(T)==k){Sb s; s.n=1;for(int j=0;j<k;j++)s.n*=24; s.idx.resize(N); D qq=1;int a1=0,b1=0;for(int j=0;j<m;j++)if(T>>j&1)ty[j]?b1++:a1++;for(int i=0;i<a1;i++)qq*=24-i;for(int i=0;i<b1;i++)qq*=21-3*i; s.cnt=Qs/qq;
   for(size_t i=0;i<N;i++){size_t z=i;int d[8];for(int j=m-1;j>=0;j--){d[j]=z%24;z/=24;}size_t r=0;for(int j=0;j<m;j++)if(T>>j&1)r=r*24+d[j];s.idx[i]=r;} SS[k].push_back(s);}
 // forward strata
 vector<V> F(9,V(N,0)); recur(s0,n0+2,nullptr,{},&F,n0,nullptr); vector<D> cf(9); for(int i=0;i<9;i++){cf[i]=0;for(D x:F[i])cf[i]+=x;for(D&x:F[i])x*=Qs/cf[i];}
 vector<int> ms={DD-n0,DD-n0-1,DD-n0-2};
 vector<V> Fl(9),Fk4(9); for(int i=0;i<9;i++)Fl[i]=proj(kk,F[i]);
 // weights
 struct W{string n;V h;}; vector<W> ws; { V h(N,0); h[q]=Qs; ws.push_back({"point (coldest state)",h}); vector<D> v;for(size_t i=0;i<N;i++)if(adm[i])v.push_back(r35[i]);sort(v.begin(),v.end()); for(D de:{1e-4,1e-3,1e-2,1e-1}){D t=v[(size_t)(de*Qs)];D cn=0;for(size_t i=0;i<N;i++){h[i]=adm[i]&&r35[i]<=t;cn+=h[i];}for(D&x:h)x*=Qs/cn;char b[64];snprintf(b,64,"coldest set, density %.0e",de);ws.push_back({b,h});} for(D be:{8.,16.}){D Z=0;for(size_t i=0;i<N;i++){h[i]=adm[i]?pow(r35[i],-be):0;Z+=h[i];}for(D&x:h)x*=Qs/Z;char b[64];snprintf(b,64,"tilt r^-%g",be);ws.push_back({b,h});} }
 printf("remainder = part of E_w[h] beyond functions of %d pieces; cut at cost >= %d\n",kk,n0); printf("%-32s %9s %9s %11s | %10s %10s %10s %10s | %8s %8s %8s\n","weight","E_w[h]","main","remainder","L1","CS model","CS L2","max over x","|h|_2","|f>|","|g>|");
 for(auto&w:ws){ vector<V> G(9,V(N,0)); recur(w.h,DD-n0,&G,ms,nullptr,0,nullptr); // G[b*3+j]: words with first axis != b and cost <= DD-n0-j
   V one(N,0); vector<D> cg(9); D z0=0; { V sone(N,0); for(size_t i=0;i<N;i++)sone[i]=adm[i]; vector<V> G1(9,V(N,0)); static vector<D> cgs; if(cgs.empty()){recur(sone,DD-n0,&G1,ms,nullptr,0,nullptr);for(int i=0;i<9;i++)cgs.push_back(G1[i][i0]);} cg=cgs; }
   D Ew=0,R=0,B1=0,Bm=0,B2=0,Bop=0,fn=0,gn=0; for(size_t i=0;i<N;i++)z0+=r35[i]*w.h[i]; z0/=Qs; V hl=proj(kk,w.h); D hn=0,hh=0;for(size_t i=0;i<N;i++)if(adm[i]){hn+=pow(w.h[i]-hl[i],2);hh+=w.h[i]*w.h[i];} hn=sqrt(hn/Qs);hh=sqrt(hh/Qs);
   for(int i=0;i<9;i++){ for(D&x:G[i])x/=cg[i]; D p=cf[i]*cg[i]/L; Ew+=p*dot(F[i],G[i])/Qs; V gl=proj(kk,G[i]); D s=0,s1=0,a2=0,b2=0,am=0,bm=0,mx=-1e300;
     #pragma omp parallel for reduction(+:s,s1,a2,b2,am,bm) reduction(max:mx)
     for(size_t j=0;j<N;j++)if(adm[j]){D x=F[i][j]-Fl[i][j],y=G[i][j]-gl[j];s+=x*y;s1+=fabs(x*y);a2+=x*x;b2+=y*y;am+=x*x/F[i][j];bm+=y*y*F[i][j];mx=max(mx,y);}
     R+=p*s/Qs;B1+=p*s1/Qs;B2+=p*sqrt(a2*b2)/Qs;Bm+=p*sqrt(am*bm)/Qs;Bop+=p*mx;fn+=p*a2/Qs;gn+=p*b2/Qs; }
   printf("%-32s %9.6f %9.6f %+.4e | %10.3e %10.3e %10.3e %10.3e | %8.3g %8.3g %8.3g  (split sum - direct: %.1e, |h>|=%.3g)\n",w.n.c_str(),z0,Ew-R,R,B1,Bm,B2,Bop,hh,sqrt(fn),sqrt(gn),Ew-z0,hn); fflush(stdout); } }
