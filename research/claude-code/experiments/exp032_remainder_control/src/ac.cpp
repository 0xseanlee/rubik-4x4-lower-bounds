// count alternating words of cost <= 35 avoiding all patterns (Aho-Corasick, long double)
#include <bits/stdc++.h>
using namespace std; typedef long double D;
int main(int c,char**v){ ifstream g(v[1]); string l; vector<array<int,190>> nx(1); nx[0].fill(-1); vector<char> bad(1,0); vector<int> ax(1,-1); long np=0; while(getline(g,l)){stringstream ss(l);int x,u=0;while(ss>>x){if(nx[u][x]<0){int k=nx.size();nx.push_back({});nx[k].fill(-1);bad.push_back(0);ax.push_back(x/63);nx[u][x]=k;}u=nx[u][x];}bad[u]=1;np++;}
 int n=nx.size(); vector<int> fail(n,0); deque<int> q; for(int s=0;s<189;s++){int&k=nx[0][s];if(k<0)k=0;else{fail[k]=0;q.push_back(k);}} vector<int> ord; while(q.size()){int u=q.front();q.pop_front();ord.push_back(u);if(bad[fail[u]])bad[u]=1;for(int s=0;s<189;s++){int k=nx[u][s];if(k<0)nx[u][s]=nx[fail[u]][s];else{fail[k]=nx[fail[u]][s];q.push_back(k);}}}
 // states: trie nodes; need last axis: node depth>=1 gives last axis; root after a syllable that is no prefix start: keep axis separately -> add 3 pseudo roots
 printf("patterns %ld nodes %d\n",np,n); int cs[189]; for(int i=0;i<189;i++){int r=i%63+1,x=r&3,y=(r>>2)&3,z=r>>4;cs[i]=(x!=0)+(y!=x)+(z!=y);} 
 int DD=atoi(v[2]); vector<vector<D>> a(DD+1,vector<D>((n+3),0)); a[0][0]=1; D tot=1,allw=1; vector<D> plain(DD+1,0); 
 auto go=[&](int st,int s)->int{ int u=st>=n?0:st; int la=st>=n?st-n:(st==0?-1:ax[st]); if(la==s/63)return -1; int k=nx[u][s]; if(bad[k])return -1; return k==0?n+s/63:k; };
 for(int d=0;d<DD;d++){ for(int st=0;st<n+3;st++){D x=a[d][st]; if(x==0)continue; for(int s=0;s<189;s++){ if(d+cs[s]>DD)continue; int k=go(st,s); if(k>=0)a[d+cs[s]][k]+=x; }} D t=0;for(D x:a[d+1])t+=x;tot+=t; if(d+1<=8||d+1>=30)printf("cost %d words %.15Lg cumulative %.18Lg\n",d+1,t,tot); }
}
