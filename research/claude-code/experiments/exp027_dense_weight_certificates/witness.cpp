// Find physical states with prescribed contact counts (n_cw, n_dd, n_cc, n_wc1, n_wc2): simulated annealing over wings, corners, centres.
// usage: witness sampler.bin seed < targets (5 integers per line)   prints the state: 24 wing pieces, 24 centre colours, 24 corner stickers
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <vector>
#include <random>
using namespace std; typedef uint8_t u8;
u8 cw[24][2],dd[12][2],cc[24][2],w1[24][2],w2[24][2],pk[24],pw[24],c1[24],c2[24],face[24],cub[24],tw[24]; int base[8];
struct St{int w[24],c[24],s[8],o[8];};
static void counts(const St&x,int*n,int*k){ for(int i=0;i<8;i++){int sl=base[i],pc=base[x.s[i]];for(int j=0;j<x.o[i];j++)pc=tw[pc];for(int j=0;j<3;j++){k[sl]=pc;sl=tw[sl];pc=tw[pc];}}
  for(int i=0;i<5;i++)n[i]=0; for(auto&t:cw)n[0]+=k[t[1]]==pk[x.w[t[0]]]; for(auto&t:dd)n[1]+=x.w[t[1]]==pw[x.w[t[0]]]; for(auto&t:cc)n[2]+=x.c[t[0]]==x.c[t[1]];
  for(auto&t:w1)n[3]+=x.c[t[1]]==c1[x.w[t[0]]]; for(auto&t:w2)n[4]+=x.c[t[1]]==c2[x.w[t[0]]]; }
int main(int argc,char**argv){ FILE*f=fopen(argv[1],"rb"); fseek(f,3*63*3*24,SEEK_SET); vector<u8> b(2000); size_t z=fread(b.data(),1,2000,f); (void)z; fclose(f); u8*p=b.data();
  memcpy(cw,p,48);p+=48;memcpy(dd,p,24);p+=24;memcpy(cc,p,48);p+=48;memcpy(w1,p,48);p+=48;memcpy(w2,p,48);p+=48; for(u8*q:{pk,pw,c1,c2,face,cub,tw}){memcpy(q,p,24);p+=24;}
  for(int q=0;q<8;q++)for(int i=23;i>=0;i--)if(cub[i]==q)base[q]=i; mt19937_64 g(atoi(argv[2])); int t[5];
  while(scanf("%d %d %d %d %d",t,t+1,t+2,t+3,t+4)==5){ bool ok=false;
    for(int rs=0;rs<200&&!ok;rs++){ St x; for(int i=0;i<24;i++){x.w[i]=i;x.c[i]=face[i];} for(int i=23;i>0;i--){swap(x.w[i],x.w[g()%(i+1)]);swap(x.c[i],x.c[g()%(i+1)]);} int s=0; for(int i=0;i<8;i++)x.s[i]=i; for(int i=7;i>1;i--)swap(x.s[i],x.s[1+g()%i]); x.o[0]=0; for(int i=1;i<7;i++){x.o[i]=g()%3;s+=x.o[i];} x.o[7]=(3-s%3)%3;
      int n[5],k[24]; counts(x,n,k); auto E=[&](int*n){int e=0;for(int i=0;i<5;i++)e+=abs(n[i]-t[i]);return e;}; int e=E(n);
      for(long it=0;it<400000;it++){ if(e==0){ok=true; for(int i=0;i<5;i++)printf("%d ",t[i]); printf("|"); for(int i=0;i<24;i++)printf(" %d",x.w[i]); printf(" |"); for(int i=0;i<24;i++)printf(" %d",x.c[i]); printf(" |"); for(int i=0;i<24;i++)printf(" %d",k[i]); printf("\n"); break;}
        double T=1.5*(1-it/400000.0)+0.15; St y=x; int m=g()%4; if(m==0){swap(y.w[g()%24],y.w[g()%24]);}else if(m==1){swap(y.c[g()%24],y.c[g()%24]);}else if(m==2){swap(y.s[1+g()%7],y.s[1+g()%7]);}else{int a=1+g()%7,b2=1+g()%7;if(a!=b2){y.o[a]=(y.o[a]+1)%3;y.o[b2]=(y.o[b2]+2)%3;}}
        int n2[5]; counts(y,n2,k); int e2=E(n2); if(e2<=e||exp((e-e2)/T)>(g()>>11)*0x1.0p-53){x=y;e=e2;} } }
    if(!ok){for(int i=0;i<5;i++)printf("%d ",t[i]);printf("| NOT FOUND\n");} fflush(stdout); } }
