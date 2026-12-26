// 2x2x2 calibration, part 2: per-position canonical word counts W_d(q) (exact, as long double), compared with
// coset-space averages (orientation quotient 729 classes, permutation quotient 5040 classes) at each depth d.
// usage: c22b gens.txt "c:j:n,..." D
#include <bits/stdc++.h>
using namespace std; typedef long double L;
int pm[3][7],dt[3][7];
int main(int ac,char**av){ ifstream f(av[1]); for(int a=0;a<3;a++){for(int i=0;i<7;i++)f>>pm[a][i];for(int i=0;i<7;i++)f>>dt[a][i];}
 vector<array<int,3>> mv; { stringstream ss(av[2]); string t; while(getline(ss,t,',')){int c,j,n; sscanf(t.c_str(),"%d:%d:%d",&c,&j,&n); mv.push_back({c,j,n});} }
 int D=atoi(av[3]);
 string s="abcdefg"; vector<string> P; map<string,int> id; do{id[s]=P.size();P.push_back(s);}while(next_permutation(s.begin(),s.end()));
 int N=P.size()*729; vector<int> T[3][4];
 auto dec=[&](int t,int*d){int r=0;for(int i=0;i<6;i++){d[i]=t%3;t/=3;r+=d[i];}d[6]=(9999-r)%3;}; auto enc=[&](int*d){int t=0;for(int i=5;i>=0;i--)t=3*t+d[i];return t;};
 for(int a=0;a<3;a++){ for(int j=0;j<4;j++)T[a][j].assign(N,0);
   for(int q=0;q<N;q++){ string p=P[q/729],r=p; int d[7],e[7]; dec(q%729,d); for(int i=0;i<7;i++) r[pm[a][i]]=p[i]; for(int i=0;i<7;i++) e[pm[a][i]]=(d[i]+dt[a][pm[a][i]])%3; T[a][1][q]=id[r]*729+enc(e); T[a][0][q]=q; }
   for(int j=2;j<4;j++) for(int q=0;q<N;q++) T[a][j][q]=T[a][1][T[a][j-1][q]]; }
 // forward DP: A[k][a][q] = number of canonical words of cost k ending in state q whose last syllable is NOT on axis a (k=0: empty word)
 vector<array<vector<L>,3>> A(D+1); vector<L> tot(N,0);
 { vector<L> z(N,0); z[0]=1; A[0]={z,z,z}; tot[0]=1; }
 printf("d words/N  exact_min_W  #positions_with_W=0  orient_quot_min/F  perm_quot_min/F\n");
 for(int k=1;k<=D;k++){ array<vector<L>,3> E; for(int a=0;a<3;a++){ E[a].assign(N,0); for(auto&m:mv) if(m[0]<=k){ auto&src=A[k-m[0]][a]; const int*t=T[a][m[1]].data(); for(int q=0;q<N;q++) if(src[q]!=0) E[a][t[q]]+=m[2]*src[q]; } }
   for(int a=0;a<3;a++){ A[k][a].resize(N); for(int q=0;q<N;q++) A[k][a][q]=E[(a+1)%3][q]+E[(a+2)%3][q]; }
   L S=0; for(int q=0;q<N;q++){ tot[q]+=E[0][q]+E[1][q]+E[2][q]; S+=tot[q]; }
   L mn=*min_element(tot.begin(),tot.end()); long long z=0; for(L x:tot) if(x==0) z++;
   vector<L> o(729,0), p(5040,0); for(int q=0;q<N;q++){ o[q%729]+=tot[q]; p[q/729]+=tot[q]; }
   L om=*min_element(o.begin(),o.end())/5040, pmn=*min_element(p.begin(),p.end())/729;
   printf("%d %.5Lg %.0Lf %lld %.5Lg %.5Lg\n",k,S/N,mn,z,om,pmn); }
}
