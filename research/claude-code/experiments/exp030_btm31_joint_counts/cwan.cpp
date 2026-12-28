#include "c31.h"
int main(int n,char**v){ loadsyl();corners();dp(30,false); D F=2014391545704297545527166474649600000000.0/24; vector<double> T((size_t)NQ*24); FILE*f=fopen(v[1],"rb"); if(fread(T.data(),8,T.size(),f)!=T.size())return 1; fclose(f);
 D maxrel=0; for(int h=0;h<NQ;h++){D s=0;for(int j=0;j<24;j++)s+=T[h*24+j]; maxrel=max(maxrel,fabs(s/TOT[h]-1));} printf("max rel. deviation of sum over slots from corner DP: %.2e\n",maxrel);
 int qs=min_element(TOT.begin(),TOT.end())-TOT.begin(); size_t b=0; for(size_t x=0;x<T.size();x++)if(T[x]<T[b])b=x; printf("min over (h,s): %.6f words/position at h=%zu s=%zu (corner-only ratio of h: %.6f)\n",T[b]/F,b/24,b%24,TOT[b/24]/(F*24));
 D m=1e99;int ms=0; for(int s=0;s<24;s++)if(T[qs*24+s]<m){m=T[qs*24+s];ms=s;} printf("at q*=%d: min over s %.6f (slot %d); densities:",qs,m/F,ms); for(int s=0;s<24;s++)printf(" %.3f",T[qs*24+s]/F/(TOT[qs]/(F*24))); puts("");
 vector<D> r(T.size()); for(size_t x=0;x<T.size();x++)r[x]=T[x]/F; sort(r.begin(),r.end()); for(size_t k:{0,1,10,100,1000,10000,100000})printf("rank %zu: %.4f\n",k,r[k]); }
