#include <bits/stdc++.h>
#ifdef NDEBUG
#error Assertions required
#endif
using namespace std;
using U=uint32_t;
struct T{U tab[3][256];void read(){
 int to[24];
 for(int i=0;i<24;i++){int d;cin>>d;assert(cin && d>=0 && d<24);to[d]=i;}
 for(int j=0;j<3;j++)for(int k=0;k<256;k++){
 U x=0;
 for(int i=0;i<8;i++)if(k>>i&1)x|=1<<to[j*8+i];
 tab[j][k]=x;
 }
 }
 U operator()(U x)const{return tab[0][x%256]|tab[1][x>>8&255]|tab[2][x>>16];}
};
struct St{U r,u,x,w,p;bool operator==(const St&)const=default;};
struct Hash{size_t operator()(St a)const{return (((size_t(a.r)*10203427+a.u)*10203427+a.x)*10203427+a.w+16777216*a.p)*0x9e3779b97f4a7c15ULL;}};
struct M{T c,e;U flip;St operator()(St s)const{
 U r=c(s.r),u=c(s.u),x=c(s.x),w=e(s.w);
 return {r,min(u,0xffffff^r^u),min(x,r^x),min(w,0xffffff^w),s.p^flip};
}};
int main(){
 U r,u,f,w,x;
 cin>>r>>u>>f>>w;
 vector<St> start;
 for(int j=0;j<12;j++){cin>>x;if(x<(x^r)) start.push_back({r,min(u,f),x,min(w,w^0xffffff),0});}
 vector<M> h[3],q[3];
 int d,b,s;
 while(cin>>d>>b>>s){
 M m;cin>>m.flip;m.c.read();m.e.read();
 for(int j=0;j<3;j++)if(j==0||(j==1&&b)||(j==2&&s)) (d?q:h)[j].push_back(m);
 }
 assert(cin.eof()&&start.size()==6);
 for(int j=0;j<3;j++){
 unordered_set<St,Hash> seen;
 vector<St> V;
 for(auto m:q[j])for(auto y:start)if(seen.insert(m(y)).second)V.push_back(m(y));
 for(int i=1;V.size();i++){
 cout<<j<<" "<<i<<" "<<V.size()<<" total "<<seen.size()<<endl;
 vector<St> W;
 for(auto y:V)for(auto& m:h[j])if(seen.insert(m(y)).second)W.push_back(m(y));
 assert(seen.size()<15000000);
 V.swap(W);
 }
 }
}
