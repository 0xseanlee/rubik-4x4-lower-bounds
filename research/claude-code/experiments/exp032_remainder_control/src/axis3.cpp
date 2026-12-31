// OBTM D=35 (unpruned canonical words). Test: do the cold densities of the three centre families {U,D}, {L,R}, {F,B} multiply?
// 1. exact DP (double) of the set of slots holding the 8 centres of one axis pair (735,471 sets)  2. minimum over all 9,465,511,770 joint patterns of the product of the three densities
// 3. sampling of words and of uniform positions: joint density of cold sets against the product.
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef double D; typedef uint32_t u32;
struct P3{int p[3];}; vector<P3> C; int idx[4][4][4]; array<uint8_t,24> tw[3][4][4]; // tw[axis][layer][turns]
int main(int n,char**v){ long NS=(long)(atof(v[1])*1e6); D t0=omp_get_wtime(); for(int x=0;x<4;x++)for(int y=0;y<4;y++)for(int z=0;z<4;z++){int e=(x%3==0)+(y%3==0)+(z%3==0);idx[x][y][z]=-1;if(e==1){idx[x][y][z]=C.size();C.push_back({{x,y,z}});}}
 auto rot=[&](int a,P3 p){int b=(a+1)%3,c=(a+2)%3;P3 q=p;q.p[b]=3-p.p[c];q.p[c]=p.p[b];return q;}; for(int a=0;a<3;a++)for(int l=0;l<4;l++)for(int k=0;k<4;k++)for(int i=0;i<24;i++){P3 p=C[i];if(p.p[a]==l)for(int j=0;j<k;j++)p=rot(a,p);tw[a][l][k][i]=idx[p.p[0]][p.p[1]][p.p[2]];}
 struct Sy{int a,c;array<uint8_t,24> q;u32 L[3][256];}; vector<Sy> S; for(int a=0;a<3;a++)for(int d1=0;d1<4;d1++)for(int d2=0;d2<4;d2++)for(int d3=0;d3<4;d3++)if(d1||d2||d3){Sy s;s.a=a;s.c=(d1>0)+(d2>0)+(d3>0);int t[4]={0,d1,(d1+d2)&3,(d1+d2+d3)&3};for(int i=0;i<24;i++){int l=C[i].p[a];s.q[i]=tw[a][l][t[l]][i];}for(int b=0;b<3;b++)for(int x=0;x<256;x++){u32 m=0;for(int j=0;j<8;j++)if(x>>j&1)m|=1u<<s.q[8*b+j];s.L[b][x]=m;}S.push_back(s);}
 // masks
 vector<u32> M; vector<int> id(1<<24,-1); for(u32 m=0;m<(1u<<24);m++)if(__builtin_popcount(m)==8){id[m]=M.size();M.push_back(m);} int Q=M.size(); auto ax=[&](int a){u32 m=0;for(int i=0;i<24;i++)if(C[i].p[a]%3==0)m|=1u<<i;return m;}; int s0=id[ax(2)];
 int DD=35; vector<vector<D>> g(4*3,vector<D>(Q,0)); vector<D> tot(Q,0); for(int a=0;a<3;a++)g[a][s0]=1; tot[s0]=1; D W=1; for(int c=1;c<=DD;c++){ vector<vector<D>> f(3,vector<D>(Q,0)); 
   #pragma omp parallel for schedule(dynamic,1) collapse(2)
   for(int a=0;a<3;a++)for(int blk=0;blk<64;blk++){ int lo=(long)Q*blk/64,hi=(long)Q*(blk+1)/64; for(auto&s:S)if(s.a==a&&s.c<=c){ const D*G=g[((c-s.c)&3)*3+a].data(); D*F=f[a].data(); /* s is a permutation: gather with inverse = pull */ for(int i=lo;i<hi;i++){u32 m=M[i]; F[i]+=G[id[s.L[0][m&255]|s.L[1][m>>8&255]|s.L[2][m>>16]]];} } }
   D w=0; for(int i=0;i<Q;i++){D t=f[0][i]+f[1][i]+f[2][i];tot[i]+=t;w+=t;for(int a=0;a<3;a++)g[(c&3)*3+a][i]=t-f[a][i];} W+=w; }
 // note: pulling with s sums over inverse syllables, a bijection of the syllable set of each axis and cost
 vector<float> r(1<<24,0); D mn=1e9,mx=0; for(int i=0;i<Q;i++){D x=tot[i]/W*Q;r[M[i]]=x;mn=min(mn,x);mx=max(mx,x);} printf("W=%.12e  min %.8f max %.4f  (%.0fs)\n",W,mn,mx,omp_get_wtime()-t0);
 // rotation about the main diagonal (fixes the anchor): x->y->z ; slot permutations taking axis-0 and axis-1 families to axis 2
 array<int,24> R1,R2; for(int i=0;i<24;i++){auto&p=C[i].p;R1[i]=idx[p[2]][p[0]][p[1]];/* new = (z,x,y): old axis1 value goes to axis 2 */R2[i]=idx[p[1]][p[2]][p[0]];/* old axis0 value goes to axis2 */} auto mp=[&](u32 m,array<int,24>&R){u32 q=0;while(m){int j=__builtin_ctz(m);m&=m-1;q|=1u<<R[j];}return q;}; vector<float> r1(1<<24,0),r0(1<<24,0); for(int i=0;i<Q;i++){r1[M[i]]=r[mp(M[i],R1)];r0[M[i]]=r[mp(M[i],R2)];}
 if(mp(ax(1),R1)!=ax(2)||mp(ax(0),R2)!=ax(2)){puts("rot");return 1;}
 // minimum of the product over all joint patterns
 vector<uint16_t> sub; for(int x=0;x<65536;x++)if(__builtin_popcount(x)==8)sub.push_back(x); D best=1e9; vector<long> hist(60,0); D sumw=0;
 #pragma omp parallel for schedule(dynamic,256) reduction(min:best)
 for(int i=0;i<Q;i+=1){ u32 m=M[i]; float a=r[m]; if(a>0.97)continue; u32 rest=0xffffff&~m; for(uint16_t x:sub){u32 m1=__builtin_ia32_pdep_si(x,rest); float y=a*r1[m1]*r0[rest&~m1]; if(y<best)best=y;} }
 printf("minimum over joint patterns of the product of the three exact densities: %.5f ; cube of the single minimum %.5f (%.0fs)\n",best,mn*mn*mn,omp_get_wtime()-t0); fflush(stdout);
 // sampling
 vector<D> cn(DD+1,0); cn[0]=1.5; int nc[4]={0,9,27,27}; for(int c=1;c<=DD;c++)for(int k=1;k<=min(3,c);k++)cn[c]+=2*nc[k]*(c==k?1.5:cn[c-k]); // cn[c] ~ words of cost c with 2 axis choices
 vector<int> by[3][4]; for(size_t i=0;i<S.size();i++)by[S[i].a][S[i].c].push_back(i); static const int NT=6; D th[NT]={0.99,0.96,0.94,0.92,0.90,0.88}; vector<array<D,8>> cw(NT),cu(NT); for(auto&x:cw)x.fill(0);for(auto&x:cu)x.fill(0); D prod_w=0;
 #pragma omp parallel
 { mt19937_64 e(77+omp_get_thread_num()); auto U=[&](){return (e()>>11)*0x1.0p-53;}; vector<array<D,8>> a(NT),b(NT); for(auto&x:a)x.fill(0);for(auto&x:b)x.fill(0); long m=NS/omp_get_num_threads(); for(long it=0;it<m;it++){ for(int side=0;side<2;side++){ u32 ms[3]; if(side==0){ int c=DD; { D tt=0;for(int k=0;k<=DD;k++)tt+=cn[k]; D x=U()*tt; c=DD; while(c>0&&x>=cn[c]){x-=cn[c];c--;} } int la=-1; ms[0]=ax(0);ms[1]=ax(1);ms[2]=ax(2); while(c>0){ int k; if(la<0){ D w1[4],t=0;for(k=1;k<=min(3,c);k++){w1[k]=nc[k]*(c==k?1.5:cn[c-k]);t+=w1[k];} D x=U()*t;for(k=1;k<min(3,c)&&x>=w1[k];k++)x-=w1[k]; la=e()%3; } else { D w1[4],t=0;for(k=1;k<=min(3,c);k++){w1[k]=nc[k]*(c==k?1.5:cn[c-k]);t+=w1[k];} D x=U()*t;for(k=1;k<min(3,c)&&x>=w1[k];k++)x-=w1[k]; la=(la+1+(e()&1))%3; } auto&V=by[la][k]; auto&s=S[V[e()%V.size()]]; for(int q=0;q<3;q++)ms[q]=s.L[0][ms[q]&255]|s.L[1][ms[q]>>8&255]|s.L[2][ms[q]>>16]; c-=k; } } else { int p[24];iota(p,p+24,0);for(int i=0;i<16;i++)swap(p[i],p[i+e()%(24-i)]); ms[0]=ms[1]=0;for(int i=0;i<8;i++){ms[0]|=1u<<p[i];ms[1]|=1u<<p[8+i];} ms[2]=0xffffff&~ms[0]&~ms[1]; }
      float y[3]={r0[ms[0]],r1[ms[1]],r[ms[2]]}; auto&A=side?b:a; for(int t=0;t<NT;t++){int z=(y[0]<=th[t])|(y[1]<=th[t])<<1|(y[2]<=th[t])<<2;A[t][z]++;} } }
   #pragma omp critical
   for(int t=0;t<NT;t++)for(int z=0;z<8;z++){cw[t][z]+=a[t][z];cu[t][z]+=b[t][z];} }
 for(int t=0;t<NT;t++){ D N0=0;for(int z=0;z<8;z++)N0+=cu[t][z]; D s1w=0,s1u=0,s3w=cw[t][7],s3u=cu[t][7],s2w=0,s2u=0; for(int q=0;q<3;q++)for(int z=0;z<8;z++)if(z>>q&1){s1w+=cw[t][z];s1u+=cu[t][z];} for(int z:{3,5,6,7}){int w=z==7?3:1;s2w+=w*cw[t][z];s2u+=w*cu[t][z];} D R1_=s1w/s1u,R2_=s2w/s2u,R3=s3u?s3w/s3u:0; printf("threshold %.2f: one family mass %.4f ratio %.4f | two ratio %.4f (product %.4f) | three mass %.2e ratio %.4f +- %.4f (product %.4f)\n",th[t],s1u/3/N0,R1_,R2_,R1_*R1_,s3u/N0,R3,R3*sqrt(1/max(1.0,s3w)+1/max(1.0,s3u)),R1_*R1_*R1_); } printf("%.0fs\n",omp_get_wtime()-t0); }
