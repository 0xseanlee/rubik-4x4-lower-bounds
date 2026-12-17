// Independent 96-facelet audit, exact color-state deduplication, depth <=4.
#include <array>
#include <vector>
#include <unordered_map>
#include <map>
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <fstream>
#include <numeric>
using namespace std;
using S=array<uint8_t,96>; using C=array<uint8_t,24>; using U=uint64_t;
struct Hash {size_t operator()(const S&s)const{U h=0x9e3779b97f4a7c15ULL;for(int i=0;i<96;i+=8){U x;memcpy(&x,s.data()+i,8);h^=x+0x9e3779b97f4a7c15ULL+(h<<6)+(h>>2);}return h;}};
struct F{array<int,3> x,n;};vector<F> fs;int corner[8][3]; S solved,identity;
int lookup(F a){for(int i=0;i<96;i++)if(fs[i].x==a.x&&fs[i].n==a.n)return i;abort();}
S mul(const S&a,const S&b){S c;for(int i=0;i<96;i++)c[i]=a[b[i]];return c;}
S move(int a,int lo,int hi,int q){S p;int j=(a+1)%3,k=(a+2)%3;for(int i=0;i<96;i++){F f=fs[i];if(lo<=f.x[a]&&f.x[a]<=hi)for(int z=0;z<q;z++){int x=f.x[j],n=f.n[j];f.x[j]=3-f.x[k];f.x[k]=x;f.n[j]=-f.n[k];f.n[k]=n;}p[lookup(f)]=i;}return p;}
int rankc(const C&p){int r=0;assert(p[0]==0&&p[1]==1&&p[2]==2);for(int i=3;i<24;i+=3){int d=0;for(int j=i+3;j<24;j+=3)d+=p[j]/3<p[i]/3;r=r*(8-i/3)+d;}for(int i=3;i<21;i+=3)r=r*3+p[i]%3;return r;}
int rankstate(const S&s){C p;for(int c=0;c<8;c++){int src=0;for(int a=0;a<3;a++){int col=s[corner[c][a]],ax=col/2;src|=(col%2)<<(2-ax);}for(int a=0;a<3;a++)p[3*c+a]=3*src+s[corner[c][a]]/2;}return rankc(p);}
// Original census.cpp corner transition and cost kernel, with sparse cumulative DP.
C cmove(int a){C p{};int u=(a+1)%3,v=(a+2)%3;for(int i=0;i<24;i++){int j=i/3,b=i%3,x[3]={j/4,j/2%2,j%2};if(x[a]){swap(x[u],x[v]);x[u]=1-x[u];if(b!=a)b=3-a-b;}p[3*(4*x[0]+2*x[1]+x[2])+b]=i;}return p;}
C cmul(const C&a,const C&b){C c;for(int i=0;i<24;i++)c[i]=a[b[i]];return c;}
using Bins=map<int,U>;
array<array<int,4>,4> kernel(bool block){int d[64];fill(d,d+64,-1);d[0]=0;vector<int> q{0};for(size_t i=0;i<q.size();i++)for(int l=0;l<4;l++)for(int h=l;h<4;h++){if((!block&&h!=l)||(l==0&&h==3))continue;for(int t=1;t<4;t++){int y=0;for(int j=1;j<=3;j++)y=4*y+((q[i]/(1<<(2*(3-j)))+t*((l<=j&&j<=h)-(l==0))+4)%4);if(d[y]<0){d[y]=d[q[i]]+1;q.push_back(y);}}}array<array<int,4>,4>K{};assert(q.size()==64);for(int i=1;i<64;i++)++K[d[i]][i%4];return K;}
vector<Bins> dp(bool block){auto K=kernel(block);C id; iota(id.begin(),id.end(),0);C mv[3][4];for(int a=0;a<3;a++){mv[a][0]=id;for(int r=1;r<4;r++)mv[a][r]=cmul(mv[a][r-1],cmove(a));}map<C,U> f[5][3];for(int a=0;a<3;a++)f[0][a][id]=1;vector<Bins> out(5);out[0][0]=1;for(int d=1;d<=4;d++){map<C,U> g[3],all;all[id]=1;for(int a=0;a<3;a++)for(int k=1;k<=3&&k<=d;k++)for(int r=0;r<4;r++)if(K[k][r])for(auto&[p,n]:f[d-k][a]){C z=cmul(p,mv[a][r]);g[a][z]+=n*K[k][r];all[z]+=n*K[k][r];}for(auto&[p,n]:all){out[d][rankc(p)]+=n;for(int a=0;a<3;a++){U v=n-g[a][p];if(v)f[d][a][p]=v;}}}return out;}
struct Info{uint8_t raw,canon;};using Table=unordered_map<S,Info,Hash>;
struct Letter{S p;int cost;};vector<Letter> letters[3];vector<Bins> words(5);Table *tab;
void enumerate(const S&s,int cost,int last){int r=rankstate(s);++words[cost][r];auto it=tab->find(s);assert(it!=tab->end());assert(it->second.raw<=cost);it->second.canon=min<int>(it->second.canon,cost);for(int a=0;a<3;a++)if(a!=last)for(auto&l:letters[a])if(cost+l.cost<=4)enumerate(mul(s,l.p),cost+l.cost,a);}
void audit(bool block,const vector<S>&rot){vector<S> gen;for(int a=0;a<3;a++){vector<S> axis;for(int l=0;l<4;l++)for(int h=l;h<4;h++){if((!block&&h!=l)||(l==0&&h==3))continue;for(int q=1;q<4;q++){S raw=move(a,l,h,q);int found=0;S norm;for(auto&R:rot){S p=mul(raw,R);bool ok=true;for(int b=0;b<3;b++)ok&=p[corner[0][b]]==corner[0][b];if(ok){norm=p;found++;}}assert(found==1);gen.push_back(norm);axis.push_back(norm);}}// Exact BFS on full sticker permutations of a single axis, no residue algebra.
map<S,int> cost;vector<S> queue{identity};cost[identity]=0;for(size_t i=0;i<queue.size();i++)for(auto&p:axis){S s=mul(queue[i],p);if(!cost.count(s)){cost[s]=cost[queue[i]]+1;queue.push_back(s);}}assert(cost.size()==64);letters[a].clear();for(auto&[p,c]:cost)if(c)letters[a].push_back({p,c});}
vector<S> unique=gen;sort(unique.begin(),unique.end());unique.erase(std::unique(unique.begin(),unique.end()),unique.end());cout<<(block?"BTM":"SSTM")<<" raw_generators="<<gen.size()<<" distinct_anchored="<<unique.size()<<endl;
Table states;states.max_load_factor(.8);states.reserve(block?3200000:800000);vector<const S*>front,next;auto [it,ok]=states.emplace(solved,Info{0,255});front.push_back(&it->first);vector<Bins> raw(5);raw[0][0]=1;for(int d=1;d<=4;d++){next.clear();raw[d]=raw[d-1];for(auto*s:front)for(auto&p:gen){auto [it,newly]=states.emplace(mul(*s,p),Info{(uint8_t)d,255});if(newly){next.push_back(&it->first);raw[d][rankstate(it->first)]++;}}cout<<"BFS depth="<<d<<" exact_shell="<<next.size()<<" cumulative="<<states.size()<<endl;front.swap(next);}tab=&states;words.assign(5,{});enumerate(solved,0,-1);U bad=0;for(auto&[s,i]:states)if(i.raw!=i.canon)bad++;cout<<"FULL_STATE_MIN_DEPTH_MISMATCH="<<bad<<endl;assert(!bad);auto D=dp(block);ofstream csv(string("/mnt/data/rubik_audit/")+(block?"btm":"sstm")+"_shallow_bins.csv");csv<<"depth,corner_rank,unique_states,canonical_words,dp_words\n";Bins cumulative;for(int d=0;d<=4;d++){for(auto&[r,n]:words[d])cumulative[r]+=n;assert(cumulative==D[d]);U total=0,viol=0,equal=0,strict=0,zero=0;for(auto&[r,n]:D[d]){U actual=raw[d][r];total+=n;viol+=actual>n;equal+=actual==n;strict+=actual<n;zero+=actual==0;csv<<d<<','<<r<<','<<actual<<','<<cumulative[r]<<','<<n<<'\n';}for(auto&[r,n]:raw[d])assert(!n||D[d].count(r));assert(!viol);cout<<"d="<<d<<" bins="<<D[d].size()<<" DP_words="<<total<<" canonical_word_mismatches=0 coverage_violations="<<viol<<" equal_bins="<<equal<<" strict_bins="<<strict<<" empty_actual_bins="<<zero<<" solved_corner_states="<<raw[d][0]<<" solved_corner_words="<<D[d][0]<<endl;}cout<<"PASS\n";}
int main(){for(int x=0;x<4;x++)for(int y=0;y<4;y++)for(int z=0;z<4;z++)for(int a=0;a<3;a++){array<int,3>p{x,y,z},n{};if(p[a]!=0&&p[a]!=3)continue;n[a]=p[a]==0?-1:1;int i=fs.size();fs.push_back({p,n});solved[i]=2*a+(p[a]==3);identity[i]=i;if((x==0||x==3)&&(y==0||y==3)&&(z==0||z==3))corner[4*(x==3)+2*(y==3)+(z==3)][a]=i;}assert(fs.size()==96);vector<S> rot{identity};for(size_t i=0;i<rot.size();i++)for(int a=0;a<3;a++){S s=mul(rot[i],move(a,0,3,1));if(find(rot.begin(),rot.end(),s)==rot.end())rot.push_back(s);}assert(rot.size()==24);cout<<"rotation_group="<<rot.size()<<endl;audit(false,rot);audit(true,rot);}
