#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <vector>
#include <numeric>
#include <iostream>
#include <boost/multiprecision/cpp_int.hpp>
using namespace std; using U=uint64_t; using boost::multiprecision::cpp_int;
constexpr int P=5040,T=729,N=P*T;
constexpr U MASK=(1ULL<<56)-1;
struct Num{U a=0,b=0,c=0;};
Num norm(Num x){x.b+=x.a>>56;x.a&=MASK;x.c+=x.b>>56;x.b&=MASK;assert(x.c<=MASK);return x;}
cpp_int big(Num x){return (cpp_int(x.c)<<112)+(cpp_int(x.b)<<56)+x.a;}
int rp(array<int,7> p){int r=0;for(int i=0;i<7;i++){int s=0;for(int j=i+1;j<7;j++)s+=p[j]<p[i];r=r*(7-i)+s;}return r;}
array<int,7> unt(int t){array<int,7>a{};int s=0;for(int i=5;i>=0;i--){a[i]=t%3;t/=3;s+=a[i];}a[6]=(3-s%3)%3;return a;}
int rt(array<int,7>a){int r=0;for(int i=0;i<6;i++)r=3*r+a[i];return r;}
int bit(int p,int i){return(p>>(2-i))&1;}
int dest(int p,int i){if(!bit(p,i))return p;int j=(i+1)%3,k=(i+2)%3,b[3]={bit(p,0),bit(p,1),bit(p,2)};b[j]=1-bit(p,k);b[k]=bit(p,j);return 4*b[0]+2*b[1]+b[2];}
int shift(int p,int i){if(!bit(p,i))return 0;int oldaxis=i==0?0:(i==1?2:1),odd=__builtin_popcount((unsigned)p)%2,f[3]={0,odd?1:2,odd?2:1};for(int r=0;r<3;r++)if(f[r]==oldaxis)return r;abort();}
int ip[3][4][P],it[3][4][T];
void transitions(){for(int a=0;a<3;a++){array<int,7>p={1,2,3,4,5,6,7};do{auto q=p;for(int s=1;s<8;s++)q[dest(s,a)-1]=p[s-1];ip[a][1][rp(q)]=rp(p);}while(next_permutation(p.begin(),p.end()));for(int t=0;t<T;t++){auto p=unt(t),q=p;for(int s=1;s<8;s++)q[dest(s,a)-1]=(p[s-1]+shift(s,a))%3;assert(accumulate(q.begin(),q.end(),0)%3==0);it[a][1][rt(q)]=t;}for(int p=0;p<P;p++){ip[a][0][p]=p;ip[a][2][p]=ip[a][1][ip[a][1][p]];ip[a][3][p]=ip[a][1][ip[a][2][p]];assert(ip[a][1][ip[a][3][p]]==p);}for(int t=0;t<T;t++){it[a][0][t]=t;it[a][2][t]=it[a][1][it[a][1][t]];it[a][3][t]=it[a][1][it[a][2][t]];assert(it[a][1][it[a][3][t]]==t);}}}
int add(int x,int y){int z=0;for(int i=0;i<3;i++){z|=(((x&3)+(y&3))&3)<<(2*i);x>>=2;y>>=2;}return z;}
array<array<int,4>,4>weights(bool btm){vector<int>g;for(int l=0;l<4;l++)for(int h=l;h<4;h++){if(l==0&&h==3)continue;if(!btm&&h!=l)continue;for(int t=1;t<4;t++){int r=0;for(int j=1;j<=3;j++)r|=((t*((l<=j&&j<=h)-(l==0))+4)&3)<<(2*(3-j));g.push_back(r);}}int d[64];fill(d,d+64,-1);vector<int>q={0};d[0]=0;for(size_t i=0;i<q.size();i++)for(int r:g){int s=add(q[i],r);if(d[s]<0){d[s]=d[q[i]]+1;q.push_back(s);}}assert(q.size()==64);array<array<int,4>,4>K{};for(int i=1;i<64;i++)K[d[i]][i&3]++;return K;}
void run(bool btm){auto K=weights(btm);int D=btm?29:32;cout<<(btm?"BTM":"SSTM")<<" weights";for(int k=1;k<=3;k++){cout<<" [";for(int r:K[k])cout<<r<<",";cout<<"]";}cout<<endl;
vector<Num>hist[3][3],con[3];for(int a=0;a<3;a++){for(int k=0;k<3;k++)hist[a][k].resize(N);hist[a][0][0].a=1;con[a].resize(N);}int target=rp({1,3,5,2,4,6,7})*T+rt({2,2,2,1,1,1,0});cout<<"target rank (twist convention) "<<target<<endl;
for(int d=1;d<=D;d++){
#pragma omp parallel for schedule(static)
for(int ap=0;ap<3*P;ap++){int a=ap/P,p=ap%P;Num*out=con[a].data()+p*T;for(int t=0;t<T;t++)out[t]={};for(int k=1;k<=3&&k<=d;k++)for(int r=0;r<4;r++){U w=K[k][r];if(!w)continue;const Num*in=hist[a][(d-k)%3].data()+ip[a][r][p]*T;const int*m=it[a][r];for(int t=0;t<T;t++){const Num v=in[m[t]];out[t].a+=w*v.a;out[t].b+=w*v.b;out[t].c+=w*v.c;}}}
#pragma omp parallel for schedule(static)
for(int i=0;i<N;i++){Num x=con[0][i],y=con[1][i],z=con[2][i];U e=i==0;hist[0][d%3][i]=norm({y.a+z.a+e,y.b+z.b,y.c+z.c});hist[1][d%3][i]=norm({x.a+z.a+e,x.b+z.b,x.c+z.c});hist[2][d%3][i]=norm({x.a+y.a+e,x.b+y.b,x.c+y.c});}
if(d%4==0||d==D){Num x=con[0][target],y=con[1][target],z=con[2][target];cout<<"depth "<<d<<" target "<<big(norm({x.a+y.a+z.a,x.b+y.b+z.b,x.c+y.c+z.c}))<<endl;}
}}
int main(){transitions();run(false);run(true);}
