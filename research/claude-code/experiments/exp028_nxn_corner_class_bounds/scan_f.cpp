// Best counting ratio of coset spaces H\C with a free start, for many subgroups H, in ascending index.
//   ratio(H) = min_{x,z in C} sum_{h in H} f(x^-1 h z) / (F |H|),  f = word counts per corner state.
// x runs over representatives of N_C(H)\C.  Sums over T = H meet K are done first when that is cheaper.
// Elements: state (r,d), r[pos] = cubie, d[pos] = twist; a*b = a then b:
//   r_ab[j] = r_a[r_b[j]], d_ab[j] = d_a[r_b[j]] + d_b[j].
// usage: scan f.bin subgroups.txt [MININDEX MAXINDEX STOP]   STOP=1: stop after the first index with a hit
#include <bits/stdc++.h>
using namespace std; typedef double D; typedef uint16_t U;
const int NP=5040, NT=729, N=NP*NT; int R[NP][7], fact[8];
int rk(const int*r){int x=0;bool u[7]={};for(int i=0;i<7;i++){int c=0;for(int j=0;j<r[i];j++)if(!u[j])c++;x+=c*fact[6-i];u[r[i]]=1;}return x;}
void dec(int t,int*d){int s=0;for(int i=0;i<6;i++){d[i]=t%3;t/=3;s+=d[i];}d[6]=(9999-s)%3;}
int enc(const int*d){int t=0;for(int i=5;i>=0;i--)t=3*t+d[i];return t;}
vector<U> PP,TR,AD;
inline int mul(int a,int b){return PP[(a/NT)*NP+b/NT]*NT+AD[TR[(b/NT)*NT+a%NT]*NT+b%NT];}
int inv(int a){int d[7],ri[7],e[7];dec(a%NT,d);const int*r=R[a/NT];for(int j=0;j<7;j++)ri[r[j]]=j;for(int j=0;j<7;j++)e[j]=(3-d[ri[j]])%3;int x=rk(ri)*NT+enc(e);if(mul(a,x)||mul(x,a))abort();return x;}
string str(int e){string o;int d[7];dec(e%NT,d);for(int j=0;j<7;j++)o+=char('0'+R[e/NT][j]);o+=":";for(int j=0;j<7;j++)o+=char('0'+d[j]);return o;}
int cosets(const vector<int>&g,vector<int>&lab,vector<int>&rep){lab.assign(N,-1);rep.clear();vector<int>q;int L=0;for(int s=0;s<N;s++)if(lab[s]<0){lab[s]=L;rep.push_back(s);q.assign(1,s);for(size_t h=0;h<q.size();h++)for(int k:g){int v=mul(k,q[h]);if(lab[v]<0){lab[v]=L;q.push_back(v);}}if((size_t)q.size()*(L+1)>(size_t)N)abort();L++;}return L;}
struct Job{string name;int idx;vector<int>g,n;};
int main(int ac,char**av){
 fact[0]=1;for(int i=1;i<8;i++)fact[i]=fact[i-1]*i; {int r[7]={0,1,2,3,4,5,6},i=0;do{copy(r,r+7,R[i]);i++;}while(next_permutation(r,r+7));}
 PP.resize(NP*NP);TR.resize(NP*NT);AD.resize(NT*NT); int c[7],d[7],e[7];
 for(int a=0;a<NP;a++)for(int b=0;b<NP;b++){for(int j=0;j<7;j++)c[j]=R[a][R[b][j]];PP[a*NP+b]=rk(c);}
 for(int b=0;b<NP;b++)for(int t=0;t<NT;t++){dec(t,d);for(int j=0;j<7;j++)e[j]=d[R[b][j]];TR[b*NT+t]=enc(e);}
 for(int s=0;s<NT;s++)for(int t=0;t<NT;t++){dec(s,d);dec(t,e);for(int j=0;j<7;j++)c[j]=(d[j]+e[j])%3;AD[s*NT+t]=enc(c);}
 vector<D> f(N);{FILE*q=fopen(av[1],"rb");if(!q||fread(f.data(),8,N,q)!=(size_t)N)return 1;fclose(q);}
 const D F=getenv("SCANF")?atof(getenv("SCANF")):2014391545704297545527166474649600000000.0; vector<Job> J; {ifstream in(av[2]);string l;while(getline(in,l)){if(l.empty())continue;if(l[0]=='H'){istringstream s(l);string h,nm,w;int i;s>>h>>nm>>w>>i;J.push_back({nm,i,{},{}});continue;}bool n=l[0]=='N';istringstream s(n?l.substr(1):l);int r[7],t[7],S=0;for(int&x:r)s>>x;for(int&x:t){s>>x;S+=x;}if(!s||S%3)abort();(n?J.back().n:J.back().g).push_back(rk(r)*NT+enc(t));}}
 stable_sort(J.begin(),J.end(),[](const Job&a,const Job&b){return a.idx<b.idx;});
 int lo=ac>3?atoi(av[3]):0,hi=ac>4?atoi(av[4]):1<<30,stop=ac>5?atoi(av[5]):0,hit=-1; int done=0;
 for(auto&j:J){ if(j.idx<lo||j.idx>hi)continue; if(stop&&hit>=0&&j.idx>hit)break;
  vector<int> lab,rep,ln,xr; int L=cosets(j.g,lab,rep); if(L!=j.idx){printf("INDEX MISMATCH %s\n",j.name.c_str());return 1;}
  for(int n:j.n)for(int g:j.g)if(lab[mul(mul(inv(n),g),n)]!=lab[0]){printf("NOT NORMALISING %s\n",j.name.c_str());return 1;}
  cosets(j.n,ln,xr); int H=N/L;
  vector<int> T; for(int t=0;t<NT;t++)if(lab[t]==lab[0])T.push_back(t); int nT=T.size(),nr=NT/nT;       // T = twists in H
  vector<int> gT; {vector<char>in(NT,0);in[0]=1;for(int t:T)if(!in[t]){gT.push_back(t);vector<char>o=in;for(int s=0;s<NT;s++)if(o[s]){in[AD[s*NT+t]]=1;in[AD[AD[s*NT+t]*NT+t]]=1;}}}
  vector<U> rp((size_t)NP*nr); vector<int> rl((size_t)NP*nr);
  for(int b=0;b<NP;b++){char s[NT]={};int k=0;for(int q=0;q<NT;q++)if(!s[q]){rp[b*nr+k]=q;rl[b*nr+k]=lab[b*NT+q];k++;for(int t:T)s[AD[q*NT+TR[b*NT+t]]]=1;}if(k!=nr)abort();}
  map<vector<int>,vector<int>> G; for(int x:xr){int a=inv(x); vector<int> k; int ri=x/NT; for(int t:T)k.push_back(TR[ri*NT+t]); sort(k.begin(),k.end()); G[k].push_back(x);} // T moved by x: x^-1 T x
  vector<pair<vector<int>,vector<int>>> W; for(auto&g:G){ // split large groups for load balance
    for(size_t i=0;i<g.second.size();i+=4096)W.push_back({g.first,vector<int>(g.second.begin()+i,g.second.begin()+min(i+4096,g.second.size()))}); }
  D best=1e300;int bx=0,bz=0;
  #pragma omp parallel
  { vector<D> arr(L),g; D b=1e300;int px=0,pz=0;
   #pragma omp for schedule(dynamic,1)
   for(size_t w=0;w<W.size();w++){ auto&K=W[w].first; auto&X=W[w].second; bool pre=nT>1&&(D)X.size()*(1-1.0/nT)>3.0*gT.size(); const D*src=f.data();
    if(pre){ vector<int> gK; vector<char>in(NT,0);in[0]=1;for(int t:K)if(!in[t]){gK.push_back(t);vector<char>o=in;for(int s=0;s<NT;s++)if(o[s]){in[AD[s*NT+t]]=1;in[AD[AD[s*NT+t]*NT+t]]=1;}}
     g=f; D tmp[NT]; for(int r=0;r<NP;r++){D*p=&g[r*NT];for(int t0:gK){int t=TR[r*NT+t0];const U*a1=&AD[t*NT],*a2=&AD[AD[t*NT+t]*NT];for(int q=0;q<NT;q++)tmp[q]=p[q]+p[a1[q]]+p[a2[q]];memcpy(p,tmp,sizeof tmp);}} src=g.data(); }
    for(int x:X){ int a=inv(x),ra=a/NT,da=a%NT; fill(arr.begin(),arr.end(),0.0);
     for(int rb=0;rb<NP;rb++){ const D*p=src+(size_t)PP[ra*NP+rb]*NT; const U*ad=&AD[TR[rb*NT+da]*NT];
      if(pre){const U*q=&rp[rb*nr];const int*l=&rl[rb*nr];for(int k=0;k<nr;k++)arr[l[k]]+=p[ad[q[k]]];}
      else{const int*l=&lab[rb*NT];for(int q=0;q<NT;q++)arr[l[q]]+=p[ad[q]];} }
     int z=min_element(arr.begin(),arr.end())-arr.begin(); if(arr[z]<b){b=arr[z];px=x;pz=rep[z];} } }
   #pragma omp critical
   if(b<best||(b==best&&px<bx)){best=b;bx=px;bz=pz;} }
  D r=best/(F*H); done++; if(r<1&&hit<0)hit=j.idx;
  printf("%s %-22s index %6d |H| %6d xs %6zu ratio %.6f x %s z %s\n",r<1?"HIT ":"fail",j.name.c_str(),L,H,xr.size(),r,str(bx).c_str(),str(bz).c_str()); fflush(stdout); }
 printf("END scanned %d of %zu listed subgroups, first hit index %d\n",done,J.size(),hit); }
