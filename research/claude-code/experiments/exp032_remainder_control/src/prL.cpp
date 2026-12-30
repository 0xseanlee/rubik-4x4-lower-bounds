// OBTM cost <= 35, uniform alternating words. For each word: pair potential L of the end position (tables of EXP_022), flag "contains no forbidden factor" (152,703-word dictionary, cost <= 6),
// and for cold words the number of solved-cube contacts never cut, by cost elapsed (tau = cost after which the last contact was cut).
// usage: prL words(millions) seed
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef double D; int pm[3][3][3][24]; int face[24],K7[7],st[24][2];
static D w[24][24],c_[6][24],k_[7][24],ww[24][24][24][24],wc[24][6][24][24],cc[6][6][24][24],wk[24][7][24][24],ck[6][7][24][24],kk[7][7][24][24];
static float fWW[24][24][24][24],fWC[24][24][24][24],fCC[24][24][24][24],fWK[24][7][24][24],fKK[7][7][24][24],fCK[24][7][24][24];
struct Sf{int8_t p[3],n[3];};
int main(int c,char**a){ long n=atof(a[1])*1e6; int seed=atoi(a[2]); const int Dm=35; FILE*f=fopen("perms.bin","rb"); if(!fread(pm,sizeof pm,1,f))return 1; fclose(f);
 f=fopen("energy_D35.bin","rb"); auto R=[&](void*p,size_t b){ if(fread(p,1,b,f)!=b) exit(1);}; R(face,sizeof face);R(K7,sizeof K7);R(st,sizeof st);R(w,sizeof w);R(c_,sizeof c_);R(k_,sizeof k_);R(ww,sizeof ww);R(wc,sizeof wc);R(cc,sizeof cc);R(wk,sizeof wk);R(ck,sizeof ck);R(kk,sizeof kk); fclose(f);
 for(int i=0;i<24;i++)for(int j=0;j<24;j++)for(int s=0;s<24;s++)for(int t=0;t<24;t++){fWW[i][j][s][t]=ww[i][j][s][t];fWC[i][j][s][t]=wc[i][face[j]][s][t];fCC[i][j][s][t]=cc[face[i]][face[j]][s][t]; if(j<7){fWK[i][j][s][t]=wk[i][j][s][t];fCK[i][j][s][t]=ck[face[i]][j][s][t]; if(i<7)fKK[i][j][s][t]=kk[i][j][s][t];}}
 vector<uint64_t> FB; { ifstream g("/tmp/claude-0/s/801774154586/scratchpad/dc/ob/pat_full.txt"); string l; while(getline(g,l)){stringstream ss(l);uint64_t q=0;int x;while(ss>>x)q=q<<8|(x+1);FB.push_back(q);} } const int HB=1<<21; vector<uint64_t> HT(HB,0); auto hs=[&](uint64_t q){return (q*0x9E3779B97F4A7C15ULL)>>43;}; for(auto q:FB){uint64_t h=hs(q);while(HT[h])h=(h+1)&(HB-1);HT[h]=q;} auto inF=[&](uint64_t q){uint64_t h=hs(q);while(HT[h]){if(HT[h]==q)return true;h=(h+1)&(HB-1);}return false;};
 // facelets and contacts
 vector<Sf> F; map<array<int,6>,int> id; for(int ax=0;ax<3;ax++)for(int s=0;s<2;s++)for(int i=0;i<4;i++)for(int j=0;j<4;j++){Sf g;int b=(ax+1)%3,d=(ax+2)%3;g.p[ax]=s*3;g.p[b]=i;g.p[d]=j;g.n[0]=g.n[1]=g.n[2]=0;g.n[ax]=s?1:-1;id[{g.p[0],g.p[1],g.p[2],g.n[0],g.n[1],g.n[2]}]=F.size();F.push_back(g);}
 auto rot=[&](int ax,Sf g){int b=(ax+1)%3,d=(ax+2)%3;Sf q=g;q.p[b]=3-g.p[d];q.p[d]=g.p[b];q.n[b]=-g.n[d];q.n[d]=g.n[b];return q;}; auto ID=[&](const Sf&g){return id[{g.p[0],g.p[1],g.p[2],g.n[0],g.n[1],g.n[2]}];};
 static uint8_t LT[3][4][4][96]; for(int ax=0;ax<3;ax++)for(int l=0;l<4;l++)for(int e=0;e<4;e++)for(int i=0;i<96;i++){Sf g=F[i];if(g.p[ax]==l)for(int k=0;k<e;k++)g=rot(ax,g);LT[ax][l][e][i]=ID(g);}
 vector<array<int,2>> CN; { set<vector<int>> seen; for(int i=0;i<96;i++)for(int ax=0;ax<3;ax++)if(F[i].n[ax]==0&&F[i].p[ax]<3){Sf g=F[i];g.p[ax]++;vector<int> key={F[i].p[0],F[i].p[1],F[i].p[2],g.p[0],g.p[1],g.p[2]};if(seen.insert(key).second)CN.push_back({i,ID(g)});} } int NC=CN.size();
 vector<array<int,3>> T[4]; for(int i=0;i<4;i++)for(int j=0;j<4;j++)for(int k=0;k<4;k++){int co=(i!=0)+(j!=i)+(k!=j); if(co)T[co].push_back({i,j,k});}
 vector<D> G(Dm+1); for(int r=0;r<=Dm;r++){G[r]=1; for(int co=1;co<=3&&co<=r;co++) G[r]+=2*T[co].size()*G[r-co];}
 const int NT=10; D th[NT]={9,0,-.2,-.4,-.6,-.8,-.9,-1.0,-1.1,-1.2}; vector<D> N(NT,0),Np(NT,0),N0(NT,0),Np0(NT,0); vector<vector<D>> tau(NT,vector<D>(40,0)),taup(NT,vector<D>(40,0)); D ntot=0,Uc=0;
 #pragma omp parallel
 { seed_seq sq{seed,omp_get_thread_num(),4711}; mt19937_64 g(sq); auto U=[&]{return (g()>>11)*0x1.0p-53;}; vector<D> n1(NT,0),n2(NT,0),n3(NT,0),n4(NT,0); vector<vector<D>> t1(NT,vector<D>(40,0)),t2(NT,vector<D>(40,0));
 #pragma omp for schedule(static)
 for(long i=0;i<n;i++){ int S[3][24]; for(int k=0;k<3;k++)for(int j=0;j<24;j++)S[k][j]=j; int r=Dm,last=-1; int ids[40],cs[40],nid=0;
  while(1){ int na=last<0?3:2; D tot=1; for(int co=1;co<=3&&co<=r;co++) tot+=na*T[co].size()*G[r-co]; D x=U()*tot-1; if(x<0)break; int co=1; while(co<3&&co<r&& x>=na*T[co].size()*G[r-co]){x-=na*T[co].size()*G[r-co];co++;}
    int ax; do ax=g()%3; while(ax==last); last=ax; auto&t=T[co][g()%T[co].size()]; for(int l=0;l<3;l++)for(int q=0;q<t[l];q++)for(int k=0;k<3;k++)for(int j=0;j<24;j++)S[k][j]=pm[k][ax][l][S[k][j]]; ids[nid]=63*ax+t[0]+4*t[1]+16*t[2]; cs[nid++]=co; r-=co; }
  const int*W=S[0],*C=S[1]; int Kp[7]; for(int q=0;q<7;q++)Kp[q]=S[2][K7[q]]; D e=0;
  for(int p=0;p<24;p++){ e+=w[p][W[p]]+c_[face[p]][C[p]]; for(int q=0;q<p;q++) e+=fWW[p][q][W[p]][W[q]]+fCC[p][q][C[p]][C[q]]; for(int q=0;q<24;q++) e+=fWC[p][q][W[p]][C[q]]; for(int q=0;q<7;q++) e+=fWK[p][q][W[p]][Kp[q]]+fCK[p][q][C[p]][Kp[q]]; }
  for(int p=0;p<7;p++){e+=k_[p][Kp[p]]; for(int q=0;q<p;q++)e+=fKK[p][q][Kp[p]][Kp[q]];}
  bool pr=true; for(int z=2;z<nid&&pr;z++){int A=ids[z-2]-1,B=ids[z-1]-1,Cc=ids[z]-1; auto wd=[](int s){int r=s%63+1;return (((r>>2)&3)-(r&3))&3;}; if(A/63==Cc/63&&B/63<A/63&&wd(A)==2&&wd(Cc)==2&&B%63+1==40)pr=false;} for(int z=1;z<nid&&pr;z++){uint64_t code=0;int sh=0;for(int L=0;L<6&&z-L>=0;L++){code|=(uint64_t)ids[z-L]<<sh;sh+=8;if(L&&inF(code)){pr=false;break;}}}
  // cutting time: cost elapsed when the last contact is cut (cut order inside a syllable: whole syllable counted); 99 -> never
  int tc=39; { uint8_t x[96];for(int q=0;q<96;q++)x[q]=q; bool al[108];fill(al,al+108,true);int na=NC,el=0; for(int z=0;z<nid&&na;z++){ int s=ids[z],ax=(s-1)/63,v=(s-1)%63+1; int L4[4]={0,v&3,(v>>2)&3,v>>4}; el+=cs[z]; for(int j=0;j<NC;j++)if(al[j]){int l1=F[x[CN[j][0]]].p[ax],l2=F[x[CN[j][1]]].p[ax]; if(L4[l1]!=L4[l2]){al[j]=false;na--;}} for(int q=0;q<96;q++){int l=F[x[q]].p[ax]; x[q]=LT[ax][l][L4[l]][x[q]];} } if(!na)tc=el; }
  for(int t=0;t<NT;t++)if(e<=th[t]){n1[t]++;if(pr)n2[t]++;if(tc<39){n3[t]++;if(pr)n4[t]++;}t1[t][tc]++;if(pr)t2[t][tc]++;} }
 #pragma omp critical
 for(int t=0;t<NT;t++){N[t]+=n1[t];Np[t]+=n2[t];N0[t]+=n3[t];Np0[t]+=n4[t];for(int z=0;z<40;z++){tau[t][z]+=t1[t][z];taup[t][z]+=t2[t][z];}} }
 printf("words %ld contacts %d\n",n,NC); for(int t=0;t<NT;t++){ printf("L<=%5.2f  words %.4e  pruned share %.5f +- %.5f  all-cut share %.5f  all-cut share of the pruned %.5f | mean cutting cost %.2f\n",th[t],N[t]/n,Np[t]/N[t],sqrt(Np[t]*(1-Np[t]/N[t]))/N[t],N0[t]/N[t],Np0[t]/Np[t],[&]{D s=0,m=0;for(int z=0;z<39;z++){s+=z*tau[t][z];m+=tau[t][z];}return s/m;}()); }
 for(int t:{0,5,7}){printf("cumulative P(all cut by cost c), L<=%.1f: ",th[t]);D s=0;for(int z=0;z<36;z++){s+=tau[t][z];if(z>=20)printf("%d:%.4f ",z,s/N[t]);}puts("");} }
