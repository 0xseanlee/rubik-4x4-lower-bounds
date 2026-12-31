#include "c31.h"
int main(){ auto t0=chrono::steady_clock::now(); auto T=[&](){return chrono::duration<D>(chrono::steady_clock::now()-t0).count();}; loadsyl();corners(); printf("tables %.1fs  ncr: ",T()); for(int c=1;c<4;c++)for(int r=0;r<4;r++)printf("%d ",ncr[c][r]); puts("");
 dp(30,true); printf("dp %.1fs\n",T()); D F=2014391545704297545527166474649600000000.0; int b=0; for(int h=0;h<NQ;h++)if(TOT[h]<TOT[b])b=h; int m=0; for(int h=0;h<NQ;h++)m+=TOT[h]<TOT[b]*(1+1e-9); D s=0;for(int h=0;h<NQ;h++)s+=TOT[h]; printf("min words %.12e = %.8f per position (expected 17.84381166), multiplicity %d; mean %.8f\n",TOT[b],TOT[b]/F,m,s/NQ/F);
 // histogram of low classes
 vector<D> v(TOT); sort(v.begin(),v.end()); for(int i:{0,10,100,1000,10000,100000,1000000})printf("rank %d: %.4f\n",i,v[i]/F);
 // rank of corner HTM distance of best
 vector<int> d(NQ,-1); vector<u32> Q{E0()}; d[E0()]=0; for(size_t i=0;i<Q.size();i++)for(int a=0;a<3;a++)for(int r=1;r<4;r++){u32 w=RT[a][r][Q[i]];if(d[w]<0){d[w]=d[Q[i]]+1;Q.push_back(w);}} printf("best state %d HTM distance %d\n",b,d[b]);
 // sampler test
 RNG r(5); vector<uint8_t> w; int bad=0; auto t1=T(); map<int,int> len; vector<int> lc(4); for(int i=0;i<20000;i++){w.clear(); if(!sampw(r,b,30,3,w,E0())){bad++;continue;} int c=0;for(auto x:w)c+=S[x].c; if(c!=30||cornerof(w.data(),w.size(),E0())!=(u32)b)bad++; len[w.size()]++; int n0=0; for(auto x:w)n0+=S[x].r==0; lc[0]+=n0; } printf("20000 samples %.2fs, bad %d, mean #syllables with r=0: %.3f; lengths:",T()-t1,bad,lc[0]/2e4); for(auto&x:len)printf(" %d:%d",x.first,x.second); puts("");
 // unconditional number of r=0 syllables for comparison: average over random h weighted by TOT -> use words of cost 30 with random h ~ TOT
 D cum=0; vector<D> C(NQ); for(int h=0;h<NQ;h++){cum+=TOT[h];C[h]=cum;} D n0=0,nt=0; for(int i=0;i<20000;i++){u32 h=lower_bound(C.begin(),C.end(),r.u()*cum)-C.begin(); w.clear(); sampw(r,h,30,3,w,E0()); for(auto x:w)n0+=S[x].r==0; nt+=w.size();} printf("unconditional: r=0 %.3f of %.3f syllables\n",n0/2e4,nt/2e4); }
