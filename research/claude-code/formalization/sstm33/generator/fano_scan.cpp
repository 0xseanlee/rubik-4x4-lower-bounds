// For all 30 Fano planes F' and all 729 twist offsets delta: class(y)=(mask_F'(sigma), tau+delta o sigma).
// Reports the best (smallest) class sum of f, its ratio vs F*168 (F = mean f * 21870/... computed as N/|C| normaliser).
#include <bits/stdc++.h>
using namespace std; typedef double D;
const int NP=5040,NT=729,N=NP*NT; int R[NP][7];
int enc(const int*t){int x=0;for(int i=0;i<6;i++)x=x*3+t[i];return x;}
void dec(int x,int*t){int s=0;for(int i=5;i>=0;i--){t[i]=x%3;x/=3;s+=t[i];}t[6]=(300-s)%3;}
int main(int argc,char**argv){
 vector<D> f(N); FILE*fp=fopen(argv[1],"rb"); if(fread(f.data(),sizeof(D),N,fp)!=(size_t)N)return 1; fclose(fp);
 double Wtot=0; for(D x:f)Wtot+=x; double Fcl=Wtot/N; // mean words per corner state
 vector<int>p(7);iota(p.begin(),p.end(),0);int n=0;do{for(int i=0;i<7;i++)R[n][i]=p[i];n++;}while(next_permutation(p.begin(),p.end()));
 int L0[7][3]={{0,1,3},{1,2,4},{2,3,5},{3,4,6},{4,5,0},{5,6,1},{6,0,2}};
 // triple index
 int TI[7][7][7]; int nt=0; for(int a=0;a<7;a++)for(int b=a+1;b<7;b++)for(int c=b+1;c<7;c++){int v[3]={a,b,c};do{TI[v[0]][v[1]][v[2]]=nt;}while(next_permutation(v,v+3));nt++;}
 auto planeMask=[&](int r){uint64_t m=0;for(int l=0;l<7;l++)m|=1ull<<TI[R[r][L0[l][0]]][R[r][L0[l][1]]][R[r][L0[l][2]]];return m;};
 vector<uint64_t> planes; for(int r=0;r<NP;r++){uint64_t m=planeMask(r); if(find(planes.begin(),planes.end(),m)==planes.end())planes.push_back(m);}
 printf("planes %zu\n",planes.size());
 static uint16_t ADD[NT][NT]; for(int x=0;x<NT;x++)for(int y=0;y<NT;y++){int a[7],b[7],c[7];dec(x,a);dec(y,b);for(int i=0;i<7;i++)c[i]=(a[i]+b[i])%3;ADD[x][y]=enc(c);}
 double best=1e300; int bP=-1,bD=-1,bC=-1,bT=-1; vector<double> perPlane(planes.size(),1e300);
 for(size_t pi=0;pi<planes.size();pi++){uint64_t F=planes[pi];
  // coset id of sigma: pullback mask {T: sigma(T) in F}
  vector<int> cid(NP); vector<uint64_t> cm;
  for(int r=0;r<NP;r++){uint64_t m=0;for(int a=0;a<7;a++)for(int b=a+1;b<7;b++)for(int c=b+1;c<7;c++) if(F>>TI[R[r][a]][R[r][b]][R[r][c]]&1) m|=1ull<<TI[a][b][c];
   auto it=find(cm.begin(),cm.end(),m); if(it==cm.end()){cm.push_back(m);cid[r]=cm.size()-1;} else cid[r]=it-cm.begin();}
  if(cm.size()!=30){printf("coset count %zu\n",cm.size());return 1;}
  #pragma omp parallel
  { vector<D> bins(30*NT); double lb=1e300;int lD=-1,lC=-1,lT=-1;
   #pragma omp for schedule(dynamic)
   for(int dl=0;dl<(getenv("D0")?1:NT);dl++){ int del[7];dec(dl,del); fill(bins.begin(),bins.end(),0.0);
    for(int r=0;r<NP;r++){int v[7];for(int c=0;c<7;c++)v[c]=del[R[r][c]]; int vi=enc(v); D* b=&bins[cid[r]*NT]; const D* fr=&f[(size_t)r*NT];
     for(int t=0;t<NT;t++) b[ADD[t][vi]]+=fr[t];}
    for(int k=0;k<30*NT;k++) if(bins[k]<lb){lb=bins[k];lD=dl;lC=k/NT;lT=k%NT;} }
   #pragma omp critical
   { if(lb<perPlane[pi])perPlane[pi]=lb; if(lb<best){best=lb;bP=pi;bD=lD;bC=lC;bT=lT;} }
  }
  printf("plane %2zu mask %010llx best ratio %.8f\n",pi,(unsigned long long)F,perPlane[pi]/(168*Fcl)); fflush(stdout);
 }
 printf("BEST ratio %.10f plane %d (mask %llx) delta %d coset %d twist %d\n",best/(168*Fcl),bP,(unsigned long long)planes[bP],bD,bC,bT);
}
