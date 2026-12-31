// Word counts over the full anchored corner state (7!*3^6 = 3674160 states) from the solved state.
// Same dynamic program as q/search.cpp with all seven cubies distinct; dumps tot as doubles.
// usage: fullf gens.txt METRIC out.bin
#include <bits/stdc++.h>
using namespace std; typedef double D;
int pm[3][7],dt[3][7]; struct Mt{string n;int B;vector<array<int,3>>c;}; vector<Mt> M;
int main(int ac,char**av){ ifstream f(av[1]); for(int a=0;a<3;a++){for(int i=0;i<7;i++)f>>pm[a][i];for(int i=0;i<7;i++)f>>dt[a][i];}
 string n;int B,k; while(f>>n>>B>>k){Mt m{n,B,{}};while(k--){int a,b,c;f>>a>>b>>c;m.c.push_back({a,b,c});}M.push_back(m);}
 string s="abcdefg"; vector<string> P; map<string,int> id; do{id[s]=P.size();P.push_back(s);}while(next_permutation(s.begin(),s.end()));
 int np=P.size(),N=np*729; vector<int> inv[3][4];
 auto dec=[&](int t,int*d){int r=0;for(int i=0;i<6;i++){d[i]=t%3;t/=3;r+=d[i];}d[6]=(9999-r)%3;}; auto enc=[&](int*d){int t=0;for(int i=5;i>=0;i--)t=3*t+d[i];return t;};
 for(int a=0;a<3;a++){for(int j=0;j<4;j++)inv[a][j].assign(N,0); for(int q=0;q<N;q++){string p=P[q/729],r=p;int d[7],e[7];dec(q%729,d);for(int i=0;i<7;i++){r[pm[a][i]]=p[i];}for(int i=0;i<7;i++)e[pm[a][i]]=(d[i]+dt[a][pm[a][i]])%3; int z=id[r]*729+enc(e); inv[a][1][z]=q;inv[a][0][q]=q;}
  for(int j=2;j<4;j++)for(int q=0;q<N;q++)inv[a][j][q]=inv[a][1][inv[a][j-1][q]];}
 for(auto&m:M){ if(m.n!=av[2])continue; vector<array<vector<D>,3>> A0; vector<D> tot(N,0); vector<D> d0(N,0); d0[0]=1; tot[0]=1; A0.push_back({d0,d0,d0});
   for(int k=1;k<=m.B;k++){ array<vector<D>,3> E;
    #pragma omp parallel for
    for(int a=0;a<3;a++){E[a].assign(N,0); for(auto&c:m.c) if(c[0]<=k){const D*s=A0[k-c[0]][a].data();const int*v=inv[a][c[1]].data();D*e=E[a].data();double nn=c[2]; for(int q=0;q<N;q++)e[q]+=nn*s[v[q]];}}
    array<vector<D>,3> A; for(int a=0;a<3;a++){A[a].resize(N);auto&x=E[(a+1)%3];auto&y=E[(a+2)%3];for(int q=0;q<N;q++)A[a][q]=x[q]+y[q];} for(int q=0;q<N;q++)tot[q]+=E[0][q]+E[1][q]+E[2][q]; A0.push_back(move(A)); if(A0.size()>5) A0[A0.size()-6]={}; }
   double F=2014391545704297545527166474649600000000.0, S=0; for(D x:tot)S+=x; D mn=*min_element(tot.begin(),tot.end());
   printf("%s B=%d words/N %.6f  min state ratio %.6f\n",m.n.c_str(),m.B,S/(F*N),mn/F);
   FILE*o=fopen(av[3],"wb"); fwrite(tot.data(),8,N,o); fclose(o);}
}
