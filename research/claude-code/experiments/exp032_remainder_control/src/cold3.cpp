// coldest partial assignments of a wings + b corners, using exact one-, two- and three-piece marginals (OBTM D=35): log r ~ sum of 1-, 2-, 3-body log terms. EXPERIMENTAL (truncated expansion).
// usage: cold3 proposals(thousands) reps a,b a,b ...
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef double D; static float *T3; static int tid[31][31][31]; static D p1[31][24],p2[31][31][24][24];
static inline D l3(int i,int j,int k,int a,int b,int c){ if(i>j){swap(i,j);swap(a,b);} if(j>k){swap(j,k);swap(b,c);} if(i>j){swap(i,j);swap(a,b);} return T3[(size_t)tid[i][j][k]*13824+(a*24+b)*24+c]; }
int main(int c,char**v){ const size_t N=4495*(size_t)13824; T3=(float*)malloc(N*4); FILE*f=fopen("tri.bin","rb"); if(fread(T3,4,N,f)!=N)return 1; fclose(f); int z=0; for(int i=0;i<31;i++)for(int j=i+1;j<31;j++)for(int k=j+1;k<31;k++)tid[i][j][k]=z++;
 auto cor=[&](int i){return i>=24;}; // pair and single marginals from triples
 #pragma omp parallel for schedule(dynamic,1)
 for(int i=0;i<31;i++)for(int j=i+1;j<31;j++){ int k=0; while(k==i||k==j)k++; for(int a=0;a<24;a++)for(int b=0;b<24;b++){D s=0;int n=0;for(int u=0;u<24;u++){D x=l3(i,j,k,a,b,u);if(x<49){s+=exp(x);n++;}} p2[i][j][a][b]=n?log(s/n):50; p2[j][i][b][a]=p2[i][j][a][b];} }
 for(int i=0;i<31;i++){int j=i?0:1;for(int a=0;a<24;a++){D s=0;int n=0;for(int b=0;b<24;b++){D x=p2[i][j][a][b];if(x<49){s+=exp(x);n++;}}p1[i][a]=n?log(s/n):50;}}
 printf("check: single wing min %.6f, pair (0,1) min %.6f\n",exp(*min_element(p1[0],p1[0]+24)),exp(*min_element(&p2[0][1][0][0],&p2[0][1][0][0]+576)));
 auto f2=[&](int i,int j,int a,int b){return p2[i][j][a][b]>49?50.0:p2[i][j][a][b]-p1[i][a]-p1[j][b];}; auto f3=[&](int i,int j,int k,int a,int b,int c){return l3(i,j,k,a,b,c)-p1[i][a]-p1[j][b]-p1[k][c]-f2(i,j,a,b)-f2(i,k,a,c)-f2(j,k,b,c);};
 long NS=atol(v[1])*1000; int reps=atoi(v[2]); vector<array<int,2>> J; for(int i=3;i<c;i++){int a,b;sscanf(v[i],"%d,%d",&a,&b);J.push_back({a,b});}
 struct R{D e3,e2;vector<int> p,s;}; vector<R> best(J.size(),{1e9,0,{},{}});
 #pragma omp parallel for schedule(dynamic,1) collapse(2)
 for(size_t jj=0;jj<J.size();jj++)for(int rep=0;rep<reps;rep++){ int A=J[jj][0],B=J[jj][1],m=A+B; mt19937_64 g(jj*1000+rep); auto U=[&]{return (g()>>11)*0x1.0p-53;}; vector<int> p(m),s(m); auto one=[&](int i,int pi,int si)->D{ D e=p1[pi][si]; if(e>49)return 1e3; for(int j=0;j<m;j++)if(j!=i){if(p[j]==pi)return 1e3;if(cor(p[j])==cor(pi)&&s[j]==si)return 1e3;D x=p2[pi][p[j]][si][s[j]];if(x>49)return 1e3;e+=f2(pi,p[j],si,s[j]);} for(int j=0;j<m;j++)if(j!=i)for(int k=j+1;k<m;k++)if(k!=i){if(p2[p[j]][p[k]][s[j]][s[k]]>49)continue;D x=l3(pi,p[j],p[k],si,s[j],s[k]);if(x>49)return 1e3;e+=f3(pi,p[j],p[k],si,s[j],s[k]);} return e;};
   // legal random start
   for(int i=0;i<m;i++){while(1){p[i]=i<A?g()%24:24+g()%7;s[i]=g()%24;if(p1[p[i]][s[i]]>49)continue;bool ok=true;for(int j=0;j<i;j++)if(p[j]==p[i]||p2[p[i]][p[j]][s[i]][s[j]]>49)ok=false;if(ok)break;}}
   for(long q=0;q<NS;q++){ D Tt=0.12*pow(0.0015/0.12,(D)q/NS); int i=g()%m; int r=g()%4; if(r==3){ int j=g()%m; if(j==i||cor(p[i])!=cor(p[j]))continue; D e0=one(i,p[i],s[i]); int sj=s[j],si=s[i]; /* swap slots */ D a0=e0+one(j,p[j],s[j]); s[i]=sj;s[j]=si; D a1=1e3; if(p1[p[i]][s[i]]<49&&p1[p[j]][s[j]]<49&&p2[p[i]][p[j]][s[i]][s[j]]<49){a1=one(i,p[i],s[i])+one(j,p[j],s[j]);} /* double counted pair and triple terms: use exact difference */ auto pt=[&](){D e=f2(p[i],p[j],s[i],s[j]);for(int k=0;k<m;k++)if(k!=i&&k!=j)e+=f3(p[i],p[j],p[k],s[i],s[j],s[k]);return e;}; if(a1<900){a1-=pt();} s[i]=si;s[j]=sj; a0-=pt(); if(a1-a0<=0||U()<exp(-(a1-a0)/Tt)){s[i]=sj;s[j]=si;} continue; }
     int np=p[i],ns=s[i]; if(r==0||r==2)np=i<A?g()%24:24+g()%7; if(r==1||r==2)ns=g()%24; if(np==p[i]&&ns==s[i])continue; D e0=one(i,p[i],s[i]),e1=one(i,np,ns); if(e1-e0<=0||U()<exp(-(e1-e0)/Tt)){p[i]=np;s[i]=ns;} }
   D e2=0,e3=0; for(int i=0;i<m;i++){e2+=p1[p[i]][s[i]];for(int j=0;j<i;j++)e2+=f2(p[i],p[j],s[i],s[j]);} e3=e2;for(int i=0;i<m;i++)for(int j=0;j<i;j++)for(int k=0;k<j;k++)e3+=f3(p[i],p[j],p[k],s[i],s[j],s[k]);
   #pragma omp critical
   if(e3<best[jj].e3)best[jj]={e3,e2,p,s}; }
 for(size_t jj=0;jj<J.size();jj++){ auto&b=best[jj]; D lg=0;for(int i=0;i<J[jj][0];i++)lg+=log10(24-i);for(int i=0;i<J[jj][1]&&i<6;i++)lg+=log10(21-3*i);if(J[jj][1]==7)lg-=0; printf("%2dW+%dK log10|Q|=%.2f  1+2-body %.4f  with 3-body %.4f :",J[jj][0],J[jj][1],lg,exp(b.e2),exp(b.e3)); vector<int> o(b.p.size());iota(o.begin(),o.end(),0);sort(o.begin(),o.end(),[&](int x,int y){return b.p[x]<b.p[y];}); for(int i:o)printf(" %c%d>%d",b.p[i]<24?'w':'k',b.p[i]<24?b.p[i]:b.p[i]-24,b.s[i]); puts(""); } }
