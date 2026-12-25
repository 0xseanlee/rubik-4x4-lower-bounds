// Coset-space bounds from the full corner distribution f.
// For a subgroup H of the anchored corner group C (given by generators), computes
//   min over x in C and cosets Hy of  sum_{u in Hy} f(x^{-1} u) / (F |H|),
// i.e. the best counting ratio of the coset space with a free start (all conjugates of H).
// Elements are states (r,d): r[pos] = cubie at pos, d[pos] = twist at pos; product a*b = "a then b":
//   r_ab[j] = r_a[r_b[j]],  d_ab[j] = d_a[r_b[j]] + d_b[j].
// usage: agg f.bin gensfile     (gensfile: blocks "H name" then lines of 14 ints, blank-separated)
#include <bits/stdc++.h>
using namespace std; typedef double D; typedef uint16_t U;
const int NP=5040, NT=729, N=NP*NT;
int R[NP][7]; int fact[8];
int rk(const int*r){int x=0;bool used[7]={};for(int i=0;i<7;i++){int c=0;for(int j=0;j<r[i];j++)if(!used[j])c++;x+=c*fact[6-i];used[r[i]]=1;}return x;}
void dec(int t,int*d){int s=0;for(int i=0;i<6;i++){d[i]=t%3;t/=3;s+=d[i];}d[6]=(9999-s)%3;}
int enc(const int*d){int t=0;for(int i=5;i>=0;i--)t=3*t+d[i];return t;}
vector<U> PP,TR,ADD;
inline int mul(int a,int b){int ra=a/NT,da=a%NT,rb=b/NT,db=b%NT;return PP[ra*NP+rb]*NT+ADD[TR[rb*NT+da]*NT+db];}
int main(int ac,char**av){
 fact[0]=1;for(int i=1;i<8;i++)fact[i]=fact[i-1]*i;
 {int r[7]={0,1,2,3,4,5,6};int i=0;do{for(int j=0;j<7;j++)R[i][j]=r[j];assert(rk(r)==i);i++;}while(next_permutation(r,r+7));}
 PP.resize((size_t)NP*NP);TR.resize((size_t)NP*NT);ADD.resize(NT*NT);
 for(int a=0;a<NP;a++)for(int b=0;b<NP;b++){int c[7];for(int j=0;j<7;j++)c[j]=R[a][R[b][j]];PP[(size_t)a*NP+b]=rk(c);}
 for(int b=0;b<NP;b++)for(int t=0;t<NT;t++){int d[7],e[7];dec(t,d);for(int j=0;j<7;j++)e[j]=d[R[b][j]];TR[(size_t)b*NT+t]=enc(e);}
 for(int s=0;s<NT;s++)for(int t=0;t<NT;t++){int d[7],e[7],g[7];dec(s,d);dec(t,e);for(int j=0;j<7;j++)g[j]=(d[j]+e[j])%3;ADD[s*NT+t]=enc(g);}
 vector<D> f(N); {FILE*fi=fopen(av[1],"rb"); if(fread(f.data(),8,N,fi)!=(size_t)N)return 1; fclose(fi);}
 const D F=2014391545704297545527166474649600000000.0;
 ifstream in(av[2]); string line,name; vector<int> gens,xs;
 auto run=[&](){ if(name.empty())return;
  vector<int> lab(N,-1); int L=0; vector<int> q; q.reserve(N);
  for(int s=0;s<N;s++) if(lab[s]<0){ lab[s]=L; q.clear(); q.push_back(s); for(size_t h=0;h<q.size();h++){int u=q[h]; for(int g:gens){int v=mul(g,u); if(lab[v]<0){lab[v]=L;q.push_back(v);}}} L++; }
  vector<int> sz(L,0),rep(L,-1); for(int s=0;s<N;s++){sz[lab[s]]++; if(rep[lab[s]]<0)rep[lab[s]]=s;}
  int H=sz[0]; for(int c=0;c<L;c++) if(sz[c]!=H){printf("%s: unequal classes\n",name.c_str());return;}
  // x^{-1} ranges over inverses of one representative per right coset; equivalently over left-coset reps of H.
  // (x -> hx gives the same multiset of sums.)  Inverse of an element:
  auto inv=[&](int a){int ra=a/NT,da=a%NT; int r[7],ri[7],d[7],e[7]; for(int j=0;j<7;j++)r[j]=R[ra][j]; for(int j=0;j<7;j++)ri[r[j]]=j; dec(da,d); for(int j=0;j<7;j++)e[j]=(3-d[ri[j]])%3; int x=rk(ri)*NT+enc(e); assert(mul(a,x)==0); return x;};
  vector<int> xorig; if(!xs.empty()) xorig=xs; else for(int c=0;c<L;c++) xorig.push_back(rep[c]);
  vector<int> xin; for(int x:xorig) xin.push_back(inv(x));
  int NX=xin.size();
  D best=1e300; int bx=-1,bc=-1;
  #pragma omp parallel
  { vector<D> arr(L); D lb=1e300; int lx=-1,lc=-1;
    #pragma omp for schedule(dynamic,4)
    for(int c=0;c<NX;c++){ int a=xin[c]; fill(arr.begin(),arr.end(),0.0);
      int ra=a/NT,da=a%NT; const U*pr=&PP[(size_t)ra*NP];
      for(int rb=0;rb<NP;rb++){ int base=pr[rb]*NT; int t=TR[(size_t)rb*NT+da]; const U*ad=&ADD[t*NT]; const int*lb2=&lab[rb*NT]; for(int db=0;db<NT;db++) arr[lb2[db]]+=f[base+ad[db]]; }
      for(int k=0;k<L;k++) if(arr[k]<lb){lb=arr[k];lx=c;lc=k;} }
    #pragma omp critical
    if(lb<best){best=lb;bx=lx;bc=lc;} }
  auto pr=[&](int e){string o; int d[7]; dec(e%NT,d); for(int j=0;j<7;j++)o+=to_string(R[e/NT][j]); o+=":"; for(int j=0;j<7;j++)o+=to_string(d[j]); return o;};
  printf("%-46s index %7d  |H| %7d  xs %6d  ratio %.6f  x %s  z %s\n",name.c_str(),L,H,NX,best/(F*H),pr(xorig[bx]).c_str(),pr(rep[bc]).c_str()); fflush(stdout); };
 while(getline(in,line)){ if(line.rfind("H ",0)==0){run(); name=line.substr(2); gens.clear(); xs.clear(); continue;}
  bool isx=false; if(line.rfind("X ",0)==0){isx=true; line=line.substr(2);}
  istringstream ss(line); int r[7],d[7]; bool ok=true; for(int j=0;j<7;j++) if(!(ss>>r[j]))ok=false; if(!ok)continue; for(int j=0;j<7;j++)ss>>d[j];
  int s=0;for(int j=0;j<7;j++)s+=d[j]; assert(s%3==0); (isx?xs:gens).push_back(rk(r)*NT+enc(d)); }
 run(); }
