// Exact calibration on the 2x2x2 (= anchored corner state of the 4x4): distance distribution by
// bucket BFS and canonical alternating-axis word counts, for a metric given as (cost, power, count).
// usage: c22 gens.txt "c:j:n,c:j:n,..."   (corner tables in the format of exp017 gens.txt)
#include <bits/stdc++.h>
using namespace std;
int pm[3][7],dt[3][7];
int main(int ac,char**av){ ifstream f(av[1]); for(int a=0;a<3;a++){for(int i=0;i<7;i++)f>>pm[a][i];for(int i=0;i<7;i++)f>>dt[a][i];}
 vector<array<int,3>> mv; { string s=av[2]; stringstream ss(s); string t; while(getline(ss,t,',')){int c,j,n; sscanf(t.c_str(),"%d:%d:%d",&c,&j,&n); mv.push_back({c,j,n});} }
 string s="abcdefg"; vector<string> P; map<string,int> id; do{id[s]=P.size();P.push_back(s);}while(next_permutation(s.begin(),s.end()));
 int N=P.size()*729; vector<int> T[3][4];
 auto dec=[&](int t,int*d){int r=0;for(int i=0;i<6;i++){d[i]=t%3;t/=3;r+=d[i];}d[6]=(9999-r)%3;}; auto enc=[&](int*d){int t=0;for(int i=5;i>=0;i--)t=3*t+d[i];return t;};
 for(int a=0;a<3;a++){ for(int j=0;j<4;j++)T[a][j].assign(N,0);
   for(int q=0;q<N;q++){ string p=P[q/729],r=p; int d[7],e[7]; dec(q%729,d); for(int i=0;i<7;i++) r[pm[a][i]]=p[i]; for(int i=0;i<7;i++) e[pm[a][i]]=(d[i]+dt[a][pm[a][i]])%3; T[a][1][q]=id[r]*729+enc(e); T[a][0][q]=q; }
   for(int j=2;j<4;j++) for(int q=0;q<N;q++) T[a][j][q]=T[a][1][T[a][j-1][q]]; }
 // distances
 vector<int> dist(N,INT_MAX); dist[0]=0; int maxc=0; for(auto&m:mv)maxc=max(maxc,m[0]);
 vector<vector<int>> B(1,vector<int>{0});
 for(int d=0;d<(int)B.size();d++){ for(int q:B[d]){ if(dist[q]!=d)continue; for(int a=0;a<3;a++)for(auto&m:mv){ int z=T[a][m[1]][q], nd=d+m[0]; if(nd<dist[z]){dist[z]=nd; if((int)B.size()<=nd)B.resize(nd+1); B[nd].push_back(z);} } } }
 int D=0; for(int x:dist)D=max(D,x); vector<long long> cnt(D+1,0); for(int x:dist)cnt[x]++;
 // canonical word counts by exact cost (alternating axes, one syllable per axis)
 int L=D+6; vector<long double> E(L+1,0), A(L+1,0); A[0]=1; // A[k]: words of cost k that end on a given axis's "other" side... use symmetric axes
 // per axis: e(k) = sum_m n_m * a(k-c_m) where a(k) = number of words of cost k not ending on this axis (= 2*e(k) for k>0 by symmetry, 1 for k=0)
 vector<long double> e(L+1,0); for(int k=1;k<=L;k++){ long double x=0; for(auto&m:mv) if(m[0]<=k){ long double prev=(k-m[0]==0)?1.0L:2*e[k-m[0]]; x+=m[2]*prev; } e[k]=x; }
 long double cum=1, pos=0; printf("d  positions_at_d  words_le_d/N  fraction_beyond_d\n");
 for(int d=0;d<=D+1;d++){ if(d>0) cum+=3*e[d]; pos+=(d<=D?cnt[d]:0); printf("%d %lld %.6Lg %.6g\n",d,(d<=D?cnt[d]:0LL),cum/N,(double)(N-pos)/N); }
 printf("diameter %d, N %d\n",D,N);
}
