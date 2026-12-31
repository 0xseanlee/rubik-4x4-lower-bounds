// Density of canonical words of cost <= 35 on a given centre-axis pattern (24 centre positions, three classes of 8; 9,465,511,770 patterns), relative to the uniform law.
// Unbiased meet in the middle: M sampled words are cut at the first syllable boundary with cost >= 17; within each of the 9 strata every first part meets every second part.
// usage: axis M(millions) seed < lines "name i j words 96-digit colouring" ; prints the density of the pattern of each line (distinct patterns once)
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef double D; struct Sf{int8_t p[3],n[3];};
int main(int c,char**a){ const int Dm=35; long M=atof(a[1])*1e6; int seed=atoi(a[2]);
 vector<Sf> F; map<array<int,6>,int> id; for(int ax=0;ax<3;ax++)for(int s=0;s<2;s++)for(int i=0;i<4;i++)for(int j=0;j<4;j++){Sf g;int b=(ax+1)%3,d=(ax+2)%3;g.p[ax]=s*3;g.p[b]=i;g.p[d]=j;g.n[0]=g.n[1]=g.n[2]=0;g.n[ax]=s?1:-1;id[{g.p[0],g.p[1],g.p[2],g.n[0],g.n[1],g.n[2]}]=F.size();F.push_back(g);}
 auto ID=[&](const Sf&g){return id.at({g.p[0],g.p[1],g.p[2],g.n[0],g.n[1],g.n[2]});}; auto rot=[&](int ax,Sf g){int b=(ax+1)%3,d=(ax+2)%3;Sf q=g;q.p[b]=3-g.p[d];q.p[d]=g.p[b];q.n[b]=-g.n[d];q.n[d]=g.n[b];return q;};
 int fc[96]; for(int i=0;i<96;i++)for(int x=0;x<3;x++)if(F[i].n[x])fc[i]=2*x+(F[i].n[x]>0);
 vector<int> C; for(int i=0;i<96;i++){int in=0;for(int x=0;x<3;x++)in+=F[i].p[x]==1||F[i].p[x]==2;if(in==2)C.push_back(i);} int ci[96];memset(ci,-1,sizeof ci);for(int i=0;i<24;i++)ci[C[i]]=i;
 // syllable tables on the 24 centres: (axis, t1,t2,t3) = total turn of layers 1,2,3
 static uint8_t SY[3][64][24]; for(int ax=0;ax<3;ax++)for(int v=0;v<64;v++){int L[4]={0,v&3,(v>>2)&3,v>>4};for(int q=0;q<24;q++){Sf g=F[C[q]];int e=L[g.p[ax]];while(e--)g=rot(ax,g);SY[ax][v][q]=ci[ID(g)];}}
 vector<int> T[4]; for(int i=0;i<4;i++)for(int j=0;j<4;j++)for(int k=0;k<4;k++){int co=(i!=0)+(j!=i)+(k!=j);if(co)T[co].push_back(i+4*j+16*k);} vector<D> G(Dm+1);for(int r=0;r<=Dm;r++){G[r]=1;for(int co=1;co<=3&&co<=r;co++)G[r]+=2*T[co].size()*G[r-co];}
 uint8_t ax0[24]; for(int q=0;q<24;q++)ax0[q]=fc[C[q]]/2; uint64_t p3[24];p3[0]=1;for(int i=1;i<24;i++)p3[i]=p3[i-1]*3;
 vector<string> nm; vector<array<uint8_t,24>> pat; map<array<uint8_t,24>,int> ix; vector<vector<string>> who; { array<uint8_t,24> h; for(int q=0;q<24;q++)h[q]=ax0[q]; ix[h]=0;pat.push_back(h);who.push_back({"home"}); string l; while(getline(cin,l)){stringstream ss(l);string n,i,j,w,col;ss>>n>>i>>j>>w>>col;if(col.size()!=96)continue;array<uint8_t,24> f;for(int q=0;q<24;q++)f[q]=(col[C[q]]-'0')/2;auto it=ix.find(f);if(it==ix.end()){it=ix.emplace(f,(int)pat.size()).first;pat.push_back(f);who.push_back({});}who[it->second].push_back(n+":"+i+(j=="-1"?"":","+j));} }
 int np=pat.size(); fprintf(stderr,"distinct patterns %d\n",np);
 const int HB=1<<27; vector<uint64_t> H(HB,0); vector<uint32_t> cn(HB,0); auto hs=[&](uint64_t k){return (k*0x9E3779B97F4A7C15ULL)>>37;}; double n1[9]={0};
 int nt=omp_get_max_threads(); 
 auto sample=[&](mt19937_64&g,uint8_t*x1,uint8_t*x2,int&s){ auto U=[&]{return (g()>>11)*0x1.0p-53;}; for(int q=0;q<24;q++)x1[q]=x2[q]=q; int r=Dm,last=-1,el=0; s=-1; while(1){int na=last<0?3:2;D tot=1;for(int c2=1;c2<=3&&c2<=r;c2++)tot+=na*T[c2].size()*G[r-c2];D x=U()*tot-1;if(x<0)break;int co=1;while(co<3&&co<r&&x>=na*T[co].size()*G[r-co]){x-=na*T[co].size()*G[r-co];co++;}int ax;do ax=g()%3;while(ax==last);last=ax;int v=T[co][g()%T[co].size()];uint8_t*y=el<17?x1:x2;for(int q=0;q<24;q++)y[q]=SY[ax][v][y[q]];if(el<17){el+=co;if(el>=17)s=3*ax+el-17;}else el+=co;r-=co;} };
 // first parts
 #pragma omp parallel
 { int t=omp_get_thread_num(); seed_seq sq{seed,t,1}; mt19937_64 g(sq); double nn[9]={0}; uint8_t x1[24],x2[24];
  #pragma omp for schedule(static)
  for(long i=0;i<M;i++){int s;sample(g,x1,x2,s);if(s<0)continue;nn[s]++;uint64_t k=0;for(int q=0;q<24;q++)k+=p3[x1[q]]*ax0[q];k=k*9+s+1;uint64_t h=hs(k);while(1){uint64_t z=__atomic_load_n(&H[h],__ATOMIC_RELAXED);if(z==k)break;if(!z){uint64_t e=0;if(__atomic_compare_exchange_n(&H[h],&e,k,false,__ATOMIC_RELAXED,__ATOMIC_RELAXED)||e==k)break;}h=(h+1)&(HB-1);}__atomic_fetch_add(&cn[h],1u,__ATOMIC_RELAXED);}
  #pragma omp critical
  for(int s=0;s<9;s++)n1[s]+=nn[s]; }
 // second parts (independent sample); batches for the error
 long M2=c>3?atof(a[3])*1e6:M/4; const int NB=20; vector<vector<D>> R(NB,vector<D>(np,0)); 
 #pragma omp parallel for schedule(dynamic,1)
 for(int b=0;b<NB;b++){ seed_seq sq{seed,b,2}; mt19937_64 g(sq); uint8_t x1[24],x2[24]; vector<array<double,9>> hit(np); for(auto&h:hit)h.fill(0); double n2[9]={0}; long mb=M2/NB; for(long i=0;i<mb;i++){int s;sample(g,x1,x2,s);if(s<0)continue;n2[s]++;for(int f=0;f<np;f++){uint64_t k=0;for(int q=0;q<24;q++)k+=p3[q]*pat[f][x2[q]];k=k*9+s+1;uint64_t h=hs(k);while(H[h]){if(H[h]==k){hit[f][s]+=cn[h];break;}h=(h+1)&(HB-1);}}}
  for(int f=0;f<np;f++)for(int s=0;s<9;s++)if(n2[s])R[b][f]+=hit[f][s]/n1[s]/n2[s]*(n1[s]/M); }
 const D NP=9465511770.0; vector<array<D,3>> res; for(int f=0;f<np;f++){D m=0,e=0;for(auto&r:R)m+=r[f]/NB;for(auto&r:R)e+=(r[f]-m)*(r[f]-m);e=sqrt(e/NB/(NB-1));res.push_back({m*NP,e*NP,(D)f});} sort(res.begin()+1,res.end()); for(auto&r:res){int f=r[2];printf("%10.4f +- %.4f ",r[0],r[1]);for(int q=0;q<24;q++)printf("%d",pat[f][q]);for(size_t i=0;i<who[f].size()&&i<8;i++)printf(" %s",who[f][i].c_str());if(who[f].size()>8)printf(" ... (%zu)",who[f].size());puts("");} }
