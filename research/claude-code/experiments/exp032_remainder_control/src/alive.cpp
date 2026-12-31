// OBTM: exact dynamic programme on the set of contacts that have never been cut (as placed contacts, i.e. a subset of the slot pairs).
// contact = pair of face-adjacent surface cubies; mode 0: all 108 (cw 24, dd 12, cc 24, wc 48), mode 1: only cw+dd (36)
// state = (alive set, last axis) modulo the 48 symmetries; canonical form has last axis z and is minimal under the 16 symmetries fixing the axis z.
// usage: alive D mode maxstates(millions)
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef unsigned __int128 M; typedef double W; typedef array<int8_t,3> P;
static inline uint64_t mix(uint64_t x){x^=x>>32;x*=0xd6e8feb86659fd93ULL;x^=x>>32;x*=0xd6e8feb86659fd93ULL;x^=x>>32;return x;}
static inline uint64_t H(M m){return mix((uint64_t)m*0x9E3779B97F4A7C15ULL ^ mix((uint64_t)(m>>64)+0x632BE59BD9B4E019ULL));}
struct Tab{ vector<M> k; vector<W> v; size_t n=0,cap=0; void init(size_t c){cap=1;while(cap<c)cap<<=1;k.assign(cap,~(M)0);v.assign(cap,0);n=0;} void grow(){Tab t;t.init(cap*2);for(size_t i=0;i<cap;i++)if(k[i]!=~(M)0)t.add(k[i],v[i]);*this=move(t);} void add(M key,W w){ if(!cap)init(1024); size_t i=H(key)&(cap-1); while(k[i]!=~(M)0&&k[i]!=key)i=(i+1)&(cap-1); if(k[i]==key){v[i]+=w;return;} k[i]=key;v[i]=w; if(++n*10>cap*6)grow(); } };
int nc; vector<array<P,2>> C; map<array<P,2>,int> id;
int main(int argc,char**av){ int DD=atoi(av[1]),mode=atoi(av[2]); size_t lim=(size_t)(atof(av[3])*1e6);
 auto ext=[](P p){int k=0;for(int a=0;a<3;a++)k+=(p[a]==0||p[a]==3);return k;}; // 1 centre 2 wing 3 corner
 auto key=[](P a,P b){array<P,2> r={a,b};if(b<a)swap(r[0],r[1]);return r;};
 int cnt[4]={0}; vector<int> tp; for(int x=0;x<64;x++){P p={(int8_t)(x&3),(int8_t)(x>>2&3),(int8_t)(x>>4&3)};if(!ext(p))continue;for(int a=0;a<3;a++)if(p[a]<3){P q=p;q[a]++;if(!ext(q))continue; bool same=false;for(int b=0;b<3;b++)if(b!=a&&(p[b]==0||p[b]==3))same=true; if(!same)continue; int s=ext(p)+ext(q); int t=s==5?0:s==4?1:s==3?2:3; if(t==1&&ext(p)!=2)continue; /* cw=5, dd=4 (2+2), wc=3, cc=2 */ if(mode==1&&t>1)continue; id[key(p,q)]=C.size();C.push_back(key(p,q));tp.push_back(t);cnt[t]++;}} nc=C.size(); printf("contacts %d: cw %d dd %d wc %d cc %d\n",nc,cnt[0],cnt[1],cnt[2],cnt[3]);
 auto rot=[](int a,P p,int e){int b=(a+1)%3,c=(a+2)%3;for(int i=0;i<e;i++){int8_t u=p[b],v=p[c];p[b]=3-v;p[c]=u;}return p;};
 // syllable tables for axes x (0) and y (1) [last axis z] : for angles e[1..3]: image of each contact or -1
 struct Sy{int cost;int16_t to[108];}; vector<Sy> sy[3]; for(int a=0;a<3;a++)for(int x=1;x<64;x++){int e[4]={0,x&3,x>>2&3,x>>4&3};Sy s;s.cost=(e[1]>0)+(e[2]>0)+(e[3]>0);for(int i=0;i<nc;i++){P p=C[i][0],q=C[i][1];int Ep=0,Eq=0;for(int l=1;l<=p[a];l++)Ep+=e[l];for(int l=1;l<=q[a];l++)Eq+=e[l]; bool cut=false;if(p[a]!=q[a]&&e[max(p[a],q[a])])cut=true; s.to[i]=cut?-1:id.at(key(rot(a,p,Ep&3),rot(a,q,Eq&3)));}sy[a].push_back(s);}
 // symmetries: signed permutations of the axes
 vector<vector<int16_t>> gz,g3; vector<array<int,3>> per={{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}}; int ax2z[3]={-1,-1,-1}; for(auto&pr:per)for(int f=0;f<8;f++){auto S=[&](P p){P q;for(int a=0;a<3;a++){int8_t v=p[a];if(f>>a&1)v=3-v;q[pr[a]]=v;}return q;};vector<int16_t> t(nc);for(int i=0;i<nc;i++)t[i]=id.at(key(S(C[i][0]),S(C[i][1])));if(pr[2]==2)gz.push_back(t);g3.push_back(t);for(int a=0;a<3;a++)if(pr[a]==2&&ax2z[a]<0)ax2z[a]=g3.size()-1;}
 // byte tables for fast application of the 16 symmetries fixing z, preceded by a map axis a -> z
 int nb=(nc+7)/8; static M bt[3][16][14][256]; for(int a=0;a<3;a++)for(int g=0;g<16;g++)for(int b=0;b<nb;b++)for(int x=0;x<256;x++){M r=0;for(int i=0;i<8;i++)if((x>>i&1)&&b*8+i<nc){int j=g3[ax2z[a]][b*8+i];j=gz[g][j];r|=(M)1<<j;}bt[a][g][b][x]=r;}
 auto canon=[&](int a,M m){M best=~(M)0;for(int g=0;g<16;g++){M r=0,t=m;for(int b=0;b<nb&&t;b++,t>>=8)r|=bt[a][g][b][(int)(t&255)];if(r<best)best=r;}return best;};
 // byte tables for the syllables of axes x,y
 vector<vector<array<array<M,256>,14>>> st(2); for(int a=0;a<2;a++){st[a].resize(63);for(int s=0;s<63;s++)for(int b=0;b<nb;b++)for(int x=0;x<256;x++){M r=0;for(int i=0;i<8;i++)if((x>>i&1)&&b*8+i<nc){int j=sy[a][s].to[b*8+i];if(j>=0)r|=(M)1<<j;}st[a][s][b][x]=r;}}
 const int SH=256; int nt=omp_get_max_threads(); vector<vector<Tab>> F(DD+4,vector<Tab>(SH)); vector<omp_lock_t> lk((DD+4)*SH); for(auto&l:lk)omp_init_lock(&l);
 vector<W> empty(DD+4,0),tot(DD+4,0); // words of cost exactly c ending with empty alive set (last axis z), scaled by 20^-c
 M full=nc==128?~(M)0:(((M)1<<nc)-1); vector<W> sc(4);sc[0]=1;for(int k=1;k<4;k++)sc[k]=sc[k-1]/20.; // first syllable: axis z
 vector<double> hist(nc+1,0); double totcum=1; hist[nc]+=1; double E0=0; tot[0]=1;
 for(auto&s:sy[2]){M r=0;for(int i=0;i<nc;i++)if(s.to[i]>=0)r|=(M)1<<s.to[i];r=canon(2,r);F[s.cost][H(r)>>56].add(r,3*sc[s.cost]);}
 // scaled words by last axis: number of words of cost c = 3*g_c ; empty states are handled by a scalar recursion
 vector<W> em(DD+4,0); // total scaled weight of empty states at cost c
 for(int c=1;c<=DD;c++){ // merge shards at cost c, count, then expand
  size_t ns=0;W w=0;for(auto&t:F[c]){ns+=t.n;} vector<double> h(nc+1,0); for(auto&t:F[c])for(size_t i=0;i<t.cap;i++)if(t.k[i]!=~(M)0){int p=__builtin_popcountll((uint64_t)t.k[i])+__builtin_popcountll((uint64_t)(t.k[i]>>64));h[p]+=t.v[i];} h[0]+=em[c]; for(double x:h)w+=x; double s=pow(20.,c); double cum=0;for(int i=0;i<=nc;i++){hist[i]+=h[i]*s;cum+=hist[i];} double m1=0;for(int i=0;i<=nc;i++)m1+=i*hist[i];
  printf("cost %2d states %zu words %.6e P(alive empty | cost<=c) %.10f mean alive %.6f\n",c,ns,w*s,hist[0]/cum,m1/cum);fflush(stdout); if(ns>lim){puts("state limit reached");break;} if(c==DD)break;
  em[c+1]+=em[c]*18*sc[1];if(c+2<=DD)em[c+2]+=em[c]*54*sc[2];if(c+3<=DD)em[c+3]+=em[c]*54*sc[3];
  #pragma omp parallel
  { vector<vector<pair<M,W>>> buf(3*SH); auto flush=[&](int b){int cc=c+1+b/SH,sh=b%SH;omp_set_lock(&lk[cc*SH+sh]);for(auto&q:buf[b])F[cc][sh].add(q.first,q.second);omp_unset_lock(&lk[cc*SH+sh]);buf[b].clear();}; vector<W> e0(4,0);
    #pragma omp for schedule(dynamic,1)
    for(int sh=0;sh<SH;sh++){Tab&t=F[c][sh];for(size_t i=0;i<t.cap;i++)if(t.k[i]!=~(M)0){M m=t.k[i];W v=t.v[i];for(int a=0;a<2;a++)for(int s=0;s<63;s++){int k=sy[a][s].cost;if(c+k>DD)continue;M r=0,x=m;for(int b=0;b<nb&&x;b++,x>>=8)r|=st[a][s][b][(int)(x&255)];if(!r){e0[k]+=v*sc[k];continue;}r=canon(a,r);int b=(k-1)*SH+(H(r)>>56);buf[b].push_back({r,v*sc[k]});if(buf[b].size()>=512)flush(b);}} Tab z;t=move(z);}
    for(int b=0;b<3*SH;b++)if(buf[b].size())flush(b);
    #pragma omp critical
    for(int k=1;k<4;k++)if(c+k<=DD)em[c+k]+=e0[k]; } }
 double cum=0;for(double x:hist)cum+=x; printf("total words %.12e\nP(number alive = k):",cum);for(int i=0;i<=12;i++)printf(" %.10f",hist[i]/cum);puts(""); double b[7]={0};for(int i=0;i<=nc;i++){double q=1;for(int j=1;j<7;j++){q=q*(i-j+1)/j;b[j]+=q*hist[i]/cum;}} printf("binomial moments:");for(int j=1;j<7;j++)printf(" %.8f",b[j]);puts(""); }
