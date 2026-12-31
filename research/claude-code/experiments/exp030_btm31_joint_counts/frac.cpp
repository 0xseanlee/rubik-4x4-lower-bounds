#include "c31.h"
int main(){ loadsyl();corners(); D F=2014391545704297545527166474649600000000.0; for(int DD:{27,28,29,30}){ dp(DD,false); D s=0,un=0; int m=0; D mn=1e99; for(int h=0;h<NQ;h++){D l=TOT[h]/F; s+=l; mn=min(mn,l); if(l<1){un+=1-l;m++;}} printf("D=%d mean %.8f min %.8f classes below 1: %d (%.4f)  uncovered fraction >= %.8f\n",DD,s/NQ,mn,m,(D)m/NQ,un/NQ);} }
