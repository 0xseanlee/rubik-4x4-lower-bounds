// SSTM d<=32 word counts per anchored corner state, in the Lean model's conventions
// (cPos/cOri, (s1,t1)*(s2,t2) = (s1 o s2, t1 o s2 + t2)), then the best Fano-type coset class:
// class(y) = (pullback mask of plane F' under sigma_y, tau_y + delta o sigma_y), |class| = 168.
#include <bits/stdc++.h>
using namespace std; typedef double D;
int GP[3][7]={{0,1,2,5,3,6,4},{0,2,6,3,4,1,5},{4,1,0,3,6,5,2}};
int GO[3][7]={{0,0,0,0,0,0,0},{0,2,1,0,0,1,2},{1,0,2,0,2,0,1}};
int BC[4][4]={{0,0,0,0},{6,2,2,2},{9,12,12,12},{0,2,2,2}}; // blockCount SSTM c k
const int NP=5040,NT=729,N=NP*NT; int R[NP][7]; map<vector<int>,int> RI;
int enc(const int*t){int x=0;for(int i=0;i<6;i++)x=x*3+t[i];return x;} // encodeTw digits d0..d5 (d0 most significant)
void dec(int x,int*t){int s=0;for(int i=5;i>=0;i--){t[i]=x%3;x/=3;s+=t[i];}t[6]=(300-s)%3;}
int main(int argc,char**argv){int d=atoi(argv[1]);
 vector<int>p(7);iota(p.begin(),p.end(),0);int n=0;do{for(int i=0;i<7;i++)R[n][i]=p[i];RI[p]=n++;}while(next_permutation(p.begin(),p.end()));
 // inverse step: y*g^-1. g=(s,t): y*g = (sy o s, ty o s + t). Precompute forward step table and invert.
 vector<int> ST[3],IS[3];
 for(int a=0;a<3;a++){ST[a].resize(N);IS[a].resize(N);
  for(int y=0;y<N;y++){int r=y/NT,t[7];dec(y%NT,t);vector<int>s2(7);int t2[7];
   for(int c=0;c<7;c++){s2[c]=R[r][GP[a][c]];t2[c]=(t[GP[a][c]]+GO[a][c])%3;}
   ST[a][y]=RI[s2]*NT+enc(t2);}
  for(int y=0;y<N;y++)IS[a][ST[a][y]]=y;}
 int y0=0*NT+0; // identity: R[0]=id, twist 0
 // dpEnd[m][a], dpAvail derived. keep last 4 levels.
 vector<vector<D>> E(4*3,vector<D>(N,0)); // ring buffer index (m%4)*3+a
 vector<D> tot(N,0); tot[y0]=1;
 auto avail=[&](int m,int a,int y)->D{ if(m==0) return y==y0?1:0; D s=0;for(int b=0;b<3;b++)if(b!=a)s+=E[(m%4)*3+b][y];return s;};
 for(int m=1;m<=d;m++){
  for(int a=0;a<3;a++){vector<D>&e=E[(m%4)*3+a]; 
   #pragma omp parallel for
   for(int y=0;y<N;y++){D s=0;int q=y; for(int k=0;k<4;k++){ for(int c=1;c<=3;c++)if(c<=m&&BC[c][k])s+=BC[c][k]*avail(m-c,a,q); q=IS[a][q];} e[y]=s;}
  }
  for(int a=0;a<3;a++)for(int y=0;y<N;y++)tot[y]+=E[(m%4)*3+a][y];
 }
 D W=0;for(int y=0;y<N;y++)W+=tot[y]; printf("total words %.10e\n",W);
 FILE*f=fopen(argv[2],"wb");fwrite(tot.data(),sizeof(D),N,f);fclose(f);
}
