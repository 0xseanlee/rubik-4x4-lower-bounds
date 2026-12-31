// Model check on real cubes: n x n x n sticker permutations, quarter turns of single layers or block turns, modulo whole-cube rotation.
// Breadth-first enumeration of all move sequences' end states (labelled stickers and coloured stickers), against the canonical-word counts used in the bound.
// usage: bfs5 n metric depth
#include <bits/stdc++.h>
using namespace std; typedef vector<uint16_t> Pm; typedef unsigned __int128 u128; typedef uint64_t u64;
int n; struct St{int p[3];int ax,sg;}; vector<St> S; map<array<int,5>,int> ix;
static St rot(St s,int a){int b=(a+1)%3,c=(a+2)%3; St r=s; r.p[b]=n-1-s.p[c]; r.p[c]=s.p[b]; if(s.ax==b){r.ax=c;r.sg=s.sg;} else if(s.ax==c){r.ax=b;r.sg=-s.sg;} return r;}
static int id(const St&s){return ix.at({s.p[0],s.p[1],s.p[2],s.ax,s.sg});}
int main(int c,char**v){ n=atoi(v[1]); string M=v[2]; int D=atoi(v[3]);
 for(int a=0;a<3;a++)for(int sg=-1;sg<2;sg+=2)for(int i=0;i<n;i++)for(int j=0;j<n;j++){St s; s.ax=a;s.sg=sg;s.p[a]=sg<0?0:n-1;s.p[(a+1)%3]=i;s.p[(a+2)%3]=j; ix[{s.p[0],s.p[1],s.p[2],a,sg}]=S.size(); S.push_back(s);}
 int F=S.size(); auto comp=[&](const Pm&p,const Pm&q){Pm r(F);for(int i=0;i<F;i++)r[i]=q[p[i]];return r;}; // p then q
 Pm I(F); iota(I.begin(),I.end(),0); vector<Pm> lay[3]; for(int a=0;a<3;a++)for(int l=0;l<n;l++){Pm p(F);for(int i=0;i<F;i++)p[i]=S[i].p[a]==l?id(rot(S[i],a)):i;lay[a].push_back(p);}
 vector<Pm> gens; for(int a=0;a<3;a++)for(int l=0;l<n;l++)for(int h=l;h<n;h++){ if(h-l+1==n)continue; if(M[0]=='S'&&h!=l)continue; Pm b=I; for(int k=l;k<=h;k++)b=comp(b,lay[a][k]); Pm t=b; for(int e=1;e<4;e++){ if(e!=2||M.find("QTM")==string::npos)gens.push_back(t); t=comp(t,b);} }
 vector<Pm> R{I}; {vector<Pm> g; for(int a=0;a<3;a++){Pm b=I;for(int l=0;l<n;l++)b=comp(b,lay[a][l]);g.push_back(b);} set<Pm> seen{I}; for(size_t k=0;k<R.size();k++)for(auto&x:g){Pm y=comp(R[k],x);if(seen.insert(y).second)R.push_back(y);}}
 // the anchor is the x-face sticker of the corner (0,0,0); inverse-rotation table: rotation that brings slot s back to the anchor
 int an=ix[{0,0,0,0,-1}]; map<int,int> back; for(size_t r=0;r<R.size();r++)for(int i=0;i<F;i++)if(R[r][i]==an)back[i]=r;
 mt19937_64 g(7); vector<vector<u64>> z(F,vector<u64>(F)),y(6,vector<u64>(F)); for(auto&w:z)for(auto&x:w)x=g(); for(auto&w:y)for(auto&x:w)x=g();
 vector<int> col(F); for(int i=0;i<F;i++)col[i]=2*S[i].ax+(S[i].sg>0);
 // key: labelled = hash of sticker->slot after normalisation; coloured = hash of slot->colour of the normalised state.
 auto norm=[&](const Pm&p){return comp(p,R[back[p[an]]]);};
 auto hl=[&](const Pm&p){u64 h=0;for(int i=0;i<F;i++)h^=z[i][p[i]];return h;}; auto hc=[&](const Pm&p){u64 h=0;for(int i=0;i<F;i++)h+=y[col[i]][p[i]];return h;};
 // corner class key: only corner stickers
 vector<char> isc(F); for(int i=0;i<F;i++){int k=0;for(int a=0;a<3;a++)k+=(S[i].p[a]==0||S[i].p[a]==n-1);isc[i]=k==3;}
 auto hk=[&](const Pm&p){u64 h=0;for(int i=0;i<F;i++)if(isc[i])h^=z[i][p[i]];return h;};
 printf("n %d %s stickers %d moves %zu rotations %zu\n",n,M.c_str(),F,gens.size(),R.size());
 // breadth first in the labelled group modulo rotation; coloured states: distinct coloured keys with their own distance
 unordered_set<u64> L{hl(I)},C{hc(I)}; vector<Pm> fr{I}; map<u64,long> cls; 
 for(int d=1;d<=D;d++){ vector<Pm> nf; long nc=0; unordered_map<u64,long> cc; for(auto&p:fr)for(auto&m:gens){Pm q=norm(comp(p,m)); if(L.insert(hl(q)).second){nf.push_back(q); cc[hk(q)]++; if(C.insert(hc(q)).second)nc++;}}
   vector<long> v2; for(auto&e:cc)v2.push_back(e.second); sort(v2.rbegin(),v2.rend());
   printf("depth %d new labelled %zu new coloured %ld corner classes met %zu largest class counts",d,nf.size(),nc,cc.size()); for(size_t i=0;i<min<size_t>(5,v2.size());i++)printf(" %ld",v2[i]); printf("\n"); fflush(stdout); fr.swap(nf); }
}
