// OBTM D=35: contacts of the solved cube, which of them are never cut by a word, and the link with "no contact at the end".
// contact = pair of neighbouring facelets on one face of the solved cube belonging to different pieces, pieces adjacent across one cut plane: cw 24, dd 12, cc 24, wc 48.
// usage: nevercut words(millions) uniform(millions) seed
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef double D;
struct S{int8_t p[3],n[3];}; // facelet: position 0..3 and outward normal
int main(int n,char**v){ long NW=(long)(atof(v[1])*1e6),NU=(long)(atof(v[2])*1e6); int seed=atoi(v[3]);
 vector<S> F; map<array<int,6>,int> id; for(int a=0;a<3;a++)for(int s=0;s<2;s++)for(int i=0;i<4;i++)for(int j=0;j<4;j++){S f;int b=(a+1)%3,c=(a+2)%3;f.p[a]=s*3;f.p[b]=i;f.p[c]=j;f.n[0]=f.n[1]=f.n[2]=0;f.n[a]=s?1:-1;id[{f.p[0],f.p[1],f.p[2],f.n[0],f.n[1],f.n[2]}]=F.size();F.push_back(f);}
 auto rot=[&](int a,S f){int b=(a+1)%3,c=(a+2)%3;S q=f;q.p[b]=3-f.p[c];q.p[c]=f.p[b];q.n[b]=-f.n[c];q.n[c]=f.n[b];return q;}; auto ID=[&](const S&f){return id[{f.p[0],f.p[1],f.p[2],f.n[0],f.n[1],f.n[2]}];};
 // twist: axis a, layers >= cut (1..3) by e quarter turns (relative motion only matters; DBL layer 0 fixed)
 static uint8_t T[3][4][4][96]; for(int a=0;a<3;a++)for(int c=1;c<4;c++)for(int e=0;e<4;e++)for(int i=0;i<96;i++){S f=F[i];if(f.p[a]>=c)for(int k=0;k<e;k++)f=rot(a,f);T[a][c][e][i]=ID(f);}
 auto kind=[&](const S&f){return (f.p[0]%3==0)+(f.p[1]%3==0)+(f.p[2]%3==0);}; // 1 centre 2 wing 3 corner
 vector<array<int,2>> K; vector<int> ax,cu,ty; for(int i=0;i<96;i++)for(int a=0;a<3;a++)if(F[i].n[a]==0&&F[i].p[a]<3){S g=F[i];g.p[a]++;K.push_back({i,ID(g)});} // neighbouring facelets on the same face
 // drop duplicates that are the same piece pair seen on two faces (cw and dd pairs lie on an edge and are seen on both faces): keep one facelet pair per piece pair
 vector<array<int,2>> C; set<vector<int>> seen; for(auto&k:K){auto A=F[k[0]],B=F[k[1]]; vector<int> key={A.p[0],A.p[1],A.p[2],B.p[0],B.p[1],B.p[2]}; if(seen.insert(key).second)C.push_back(k);} 
 vector<int> tp; int cnt[4]={0}; for(auto&k:C){int x=kind(F[k[0]]),y=kind(F[k[1]]);int t=(x==1&&y==1)?2:(x+y==3)?3:(x==2&&y==2)?1:0;tp.push_back(t);cnt[t]++;} printf("contacts: cw %d dd %d cc %d wc %d total %zu\n",cnt[0],cnt[1],cnt[2],cnt[3],C.size());
 // neighbour test at the end: pieces k in contact iff facelet images are neighbours in the same way: image pair (i',j') with j' = neighbour of i' on the same face in the direction carried along by the rigid motion.
 // for cw, dd: piece pair rigid iff image facelets are neighbours on a face and (orientation) second facelet also matches; use facelet neighbour + same cut geometry: since wings have a fixed handedness, facelet adjacency determines it.
 static uint8_t nb[96][96]; memset(nb,0,sizeof nb); for(auto&k:K)nb[k[0]][k[1]]=nb[k[1]][k[0]]=1;
 // colour contacts: for cc and wc use colours of centre facelets
 auto face=[&](int i){for(int a=0;a<3;a++)if(F[i].n[a])return a*2+(F[i].n[a]>0);return -1;};
 vector<int> cen,win; for(int i=0;i<96;i++){int k=kind(F[i]);if(k==1)cen.push_back(i);if(k==2)win.push_back(i);} // facelet lists
 // final contacts from the facelet content: at each neighbouring facelet slot pair (list C positions and their wc/cc roles)
 int DD=35; vector<D> cn(DD+1,0); cn[0]=1.5; int nc[4]={0,9,27,27}; for(int c=1;c<=DD;c++)for(int k=1;k<=min(3,c);k++)cn[c]+=2*nc[k]*(c==k?1.5:cn[c-k]); int NT=omp_get_max_threads(); D pU0=0,pA0=0,pA0U0=0,sA=0,sAU0=0,sU=0,bad=0; vector<D> hu(40,0),sk(6,0); D cntU0=0; vector<D> hA(60,0),hA0(60,0),hAu(60,0);
 auto contacts=[&](const uint8_t*x,int&A){ // x[i] = slot of facelet i. cw,dd by pieces, cc,wc by colour
   A=0; uint8_t at[96]; for(int i=0;i<96;i++)at[x[i]]=i; for(size_t c=0;c<C.size();c++){ if(tp[c]<=1)A+=nb[x[C[c][0]]][x[C[c][1]]]; else { int a=at[C[c][0]],b=at[C[c][1]]; A+=face(a)==face(b);} } };
 #pragma omp parallel reduction(+:pU0,pA0,pA0U0,sA,sAU0,sU,bad)
 { mt19937_64 e(seed*1000+omp_get_thread_num()); auto U=[&](){return (e()>>11)*0x1.0p-53;}; vector<D> h1(40,0),s1(6,0),a1(60,0),a0(60,0); long m=NW/NT; for(long it=0;it<m;it++){ uint8_t x[96];for(int i=0;i<96;i++)x[i]=i; bool alive[108];fill(alive,alive+108,true); int na=108; int c=DD; {D tt=0;for(int k=0;k<=DD;k++)tt+=cn[k];D z=U()*tt;while(c>0&&z>=cn[c]){z-=cn[c];c--;}} int la=-1; while(c>0){ D w1[4],t=0;int k;for(k=1;k<=min(3,c);k++){w1[k]=nc[k]*(c==k?1.5:cn[c-k]);t+=w1[k];} D z=U()*t;for(k=1;k<min(3,c)&&z>=w1[k];k++)z-=w1[k]; la=la<0?e()%3:(la+1+(e()&1))%3; int cuts[3],nq=0; if(k==3){cuts[0]=1;cuts[1]=2;cuts[2]=3;nq=3;} else if(k==1){cuts[0]=1+e()%3;nq=1;} else {int o=1+e()%3;for(int q=1;q<4;q++)if(q!=o)cuts[nq++]=q;}
      for(int q=0;q<nq;q++){int ct=cuts[q]; if(na)for(int j=0;j<108;j++)if(alive[j]){ if((F[x[C[j][0]]].p[la]>=ct)!=(F[x[C[j][1]]].p[la]>=ct)){alive[j]=false;na--;} } int ang=1+e()%3; const uint8_t*tw=T[la][ct][ang]; for(int i=0;i<96;i++)x[i]=tw[x[i]]; } c-=k; }
     int A; contacts(x,A); for(int j=0;j<108;j++)if(alive[j]&&!nb[x[C[j][0]]][x[C[j][1]]])bad++; sA+=A; sU+=na; h1[min(na,39)]++; D b=1; for(int q=1;q<6;q++){b=b*(na-q+1)/q; s1[q]+=b;} a1[min(A,59)]++; if(!na){pU0++;sAU0+=A;a0[min(A,59)]++;if(!A)pA0U0++;} if(!A)pA0++; }
  #pragma omp critical
  {for(int i=0;i<40;i++)hu[i]+=h1[i];for(int i=0;i<6;i++)sk[i]+=s1[i];for(int i=0;i<60;i++){hA[i]+=a1[i];hA0[i]+=a0[i];}} }
 D M=(NW/NT)*NT; printf("words %.0f, inconsistent never-cut contacts %.0f\nE[number never cut] %.5f ; P(all 108 cut) = %.5f +- %.5f\n",M,bad,sU/M,pU0/M,sqrt(pU0)/M); printf("distribution of the number never cut: ");for(int i=0;i<12;i++)printf("%.4f ",hu[i]/M);puts(""); printf("binomial moments S1..S5 of the number never cut: ");for(int q=1;q<6;q++)printf("%.4f ",sk[q]/M);puts(""); D bf=1;printf("Bonferroni partial sums 1-S1+S2-...: ");for(int q=1;q<6;q++){bf+=(q&1?-1:1)*sk[q]/M;printf("%.4f ",bf);}puts("");
 // uniform positions
 vector<int> kc,kw,kk; vector<vector<int>> pcs; // pieces by facelets: group facelets by position
 map<array<int,3>,vector<int>> pm; for(int i=0;i<96;i++)pm[{F[i].p[0],F[i].p[1],F[i].p[2]}].push_back(i); vector<vector<int>> PC[4]; for(auto&q:pm)PC[q.second.size()].push_back(q.second); D uA=0,uA0=0; long mu=NU/NT;
 // wings: slot orientation fixed by handedness: map facelet order: for a wing piece at position p with middle coordinate m (1 or 2) facelets ordered so that chirality is constant
 auto chir=[&](vector<int>&g){ if(g.size()==2){ auto a=F[g[0]],b=F[g[1]]; int ed=0;for(int k=0;k<3;k++)if(a.n[k]==0&&b.n[k]==0)ed=k; int s=(a.n[(ed+1)%3]+a.n[(ed+2)%3])*0; int cr=a.n[(ed+1)%3]*b.n[(ed+2)%3]-a.n[(ed+2)%3]*b.n[(ed+1)%3]; int side=F[g[0]].p[ed]==1?-1:1; if(cr*side<0)swap(g[0],g[1]); (void)s;} else if(g.size()==3){ auto a=F[g[0]],b=F[g[1]],c=F[g[2]]; int det=a.n[0]*(b.n[1]*c.n[2]-b.n[2]*c.n[1])-a.n[1]*(b.n[0]*c.n[2]-b.n[2]*c.n[0])+a.n[2]*(b.n[0]*c.n[1]-b.n[1]*c.n[0]); if(det<0)swap(g[1],g[2]);} }; for(int s=1;s<4;s++)for(auto&g:PC[s])chir(g);
 #pragma omp parallel reduction(+:uA,uA0)
 { mt19937_64 e(seed*7777+omp_get_thread_num()); vector<D> a1(60,0); for(long it=0;it<mu;it++){ uint8_t x[96]; int p[24]; for(int s=1;s<=2;s++){int z=PC[s].size();iota(p,p+z,0);for(int i=z-1;i>0;i--)swap(p[i],p[e()%(i+1)]);for(int i=0;i<z;i++)for(int f=0;f<s;f++)x[PC[s][i][f]]=PC[s][p[i]][f];} int z=8;iota(p,p+z,0);for(int i=z-1;i>0;i--)swap(p[i],p[e()%(i+1)]);int tw=0;for(int i=0;i<8;i++){int o=i<7?e()%3:(30-tw)%3;tw+=i<7?o:0;for(int f=0;f<3;f++)x[PC[3][i][f]]=PC[3][p[i]][(f+o)%3];} int A;contacts(x,A);uA+=A;if(!A)uA0++;a1[min(A,59)]++;}
  #pragma omp critical
  for(int i=0;i<60;i++)hAu[i]+=a1[i]; }
 D MU=mu*NT; printf("E[A]: words %.4f, words with everything cut %.4f, uniform %.4f\n",sA/M,sAU0/pU0,uA/MU); D r=(pA0/M)/(uA0/MU); printf("P(A=0): words %.3e, uniform %.3e ; ratio %.4f +- %.4f ; given everything cut %.3e, ratio to uniform %.4f\n",pA0/M,uA0/MU,r,r*sqrt(1/max(1.,pA0)+1/max(1.,uA0)),pA0U0/pU0,(pA0U0/pU0)/(uA0/MU)); 
 printf(" a   words/uniform for A<=a   (words with everything cut)/uniform for A<=a\n"); D x1=0,x2=0,x3=0; for(int a=0;a<=12;a++){x1+=hA[a]/M;x2+=hA0[a]/pU0;x3+=hAu[a]/MU; printf("%2d  %.4f  %.4f  (uniform mass %.2e)\n",a,x1/x3,x2/x3,x3);} }
