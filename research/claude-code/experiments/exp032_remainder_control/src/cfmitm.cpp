// EXP_032: how dense are the words of cost <= 35 on contact-free positions (no two neighbouring pieces whose common faces all have equal colours) with pair potential L <= t?
// Meet in the middle: M uniform canonical words are cut at the first syllable boundary with cost >= 17; inside each of the strata every first part is joined to every second part.
// Reference: the same with parts that are random walks of 90 syllables (uniform positions).   usage: cfmitm M batches seed [ref]
// usage: cfcold words(millions) positions(millions) seed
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
 vector<vector<array<int,2>>> SP; { map<vector<int>,int> kk; for(int i=0;i<96;i++)for(int ax=0;ax<3;ax++)if(F[i].n[ax]==0&&F[i].p[ax]<3){Sf g=F[i];g.p[ax]++;vector<int> key={F[i].p[0],F[i].p[1],F[i].p[2],g.p[0],g.p[1],g.p[2]};if(!kk.count(key)){kk[key]=SP.size();SP.push_back({});}SP[kk[key]].push_back({i,ID(g)});} }
 int fc[96]; for(int i=0;i<96;i++)for(int a=0;a<3;a++)if(F[i].n[a])fc[i]=2*a+(F[i].n[a]>0);
 const int NT=14; D th[NT]={9,-.8,-.9,-.95,-1.0,-1.05,-1.1,-1.15,-1.2,-1.25,-1.3,-1.35,-1.4,-1.5}; int M=atoi(a[1]),nb=atoi(a[2]); seed=atoi(a[3]); bool ref=c>4;
 struct Half{ uint8_t col[128]; uint8_t ia[144],ib[144]; uint8_t S[3][24]; vector<int> id; };
 vector<array<int,3>> PT; { map<vector<int>,int> kk; vector<vector<array<int,2>>> SP; for(int i=0;i<96;i++)for(int ax=0;ax<3;ax++)if(F[i].n[ax]==0&&F[i].p[ax]<3){Sf g=F[i];g.p[ax]++;vector<int> key={F[i].p[0],F[i].p[1],F[i].p[2],g.p[0],g.p[1],g.p[2]};if(!kk.count(key)){kk[key]=SP.size();SP.push_back({});}SP[kk[key]].push_back({i,ID(g)});}
  for(auto&v:SP)if(v.size()==1)PT.push_back({v[0][0],v[0][1],1}); for(auto&v:SP)if(v.size()==2){PT.push_back({v[0][0],v[0][1],2});PT.push_back({v[1][0],v[1][1],0});} }
 int n1f=0; for(auto&p:PT)n1f+=p[2]==1; int NP=PT.size(); 
 vector<vector<D>> RA(nb,vector<D>(NT,0)),RP(nb,vector<D>(NT,0)); D comb=0,hits=0;
 #pragma omp parallel for schedule(dynamic,1) reduction(+:comb,hits)
 for(int bt=0;bt<nb;bt++){ seed_seq sq{seed,bt,ref?777:333}; mt19937_64 g(sq); auto U=[&]{return (g()>>11)*0x1.0p-53;};
  vector<Half> H1[9],H2[9];
  auto fin=[&](vector<int>&id,vector<Half>&V,bool first){ Half h; h.id=id; uint8_t x[96]; for(int q=0;q<96;q++)x[q]=q; for(int k=0;k<3;k++)for(int j=0;j<24;j++)h.S[k][j]=j;
    for(int s:id){ int ax=(s-1)/63,v=(s-1)%63+1; int L4[4]={0,v&3,(v>>2)&3,v>>4}; for(int q=0;q<96;q++){int l=F[x[q]].p[ax]; x[q]=LT[ax][l][L4[l]][x[q]];} for(int l=0;l<3;l++)for(int q=0;q<L4[l+1];q++)for(int k=0;k<3;k++)for(int j=0;j<24;j++)h.S[k][j]=pm[k][ax][l][h.S[k][j]]; }
    if(first){memset(h.col,0,128);for(int q=0;q<96;q++)h.col[x[q]]=fc[q];} else { uint8_t inv[96]; for(int q=0;q<96;q++)inv[x[q]]=q; for(int k=0;k<NP;k++){h.ia[k]=inv[PT[k][0]];h.ib[k]=inv[PT[k][1]];} } V.push_back(h); };
  for(int i=0;i<M;i++){ vector<int> i1,i2; int r=Dm,last=-1,el=0,st_=0; 
   if(ref){ for(int h=0;h<2;h++){ vector<int> v; int la=-1; for(int z=0;z<90;z++){int co=1+g()%3,ax; do ax=g()%3; while(ax==la); la=ax; auto&t=T[co][g()%T[co].size()]; v.push_back(63*ax+t[0]+4*t[1]+16*t[2]);} fin(v,h?H2[0]:H1[0],!h);} continue; }
   while(1){ int na=last<0?3:2; D tot=1; for(int c2=1;c2<=3&&c2<=r;c2++) tot+=na*T[c2].size()*G[r-c2]; D x=U()*tot-1; if(x<0)break; int co=1; while(co<3&&co<r&& x>=na*T[co].size()*G[r-co]){x-=na*T[co].size()*G[r-co];co++;}
    int ax; do ax=g()%3; while(ax==last); last=ax; auto&t=T[co][g()%T[co].size()]; int s=63*ax+t[0]+4*t[1]+16*t[2]; if(el<17){i1.push_back(s);el+=co;if(el>=17)st_=3*ax+el-17;} else i2.push_back(s); r-=co; }
   if(el<17)continue; fin(i1,H1[st_],true); fin(i2,H2[st_],false); }
  for(int s=0;s<9;s++){ int n1=H1[s].size(),n2=H2[s].size(); if(!n1)continue; D w8=ref?1.0/n1/n2:1.0/M/n1; comb+=(D)n1*n2;
   for(auto&B:H2[s])for(auto&A:H1[s]){ const uint8_t*cl=A.col; bool ok=true; for(int k=0;k<n1f;k++)if(cl[B.ia[k]]==cl[B.ib[k]]){ok=false;break;} if(!ok)continue; for(int k=n1f;k<NP;k+=2)if(cl[B.ia[k]]==cl[B.ib[k]]&&cl[B.ia[k+1]]==cl[B.ib[k+1]]){ok=false;break;} if(!ok)continue;
     hits++; int W[24],C[24],Kp[7]; for(int j=0;j<24;j++){W[j]=B.S[0][A.S[0][j]];C[j]=B.S[1][A.S[1][j]];} for(int q=0;q<7;q++)Kp[q]=B.S[2][A.S[2][K7[q]]]; D e=0;
     for(int p=0;p<24;p++){ e+=w[p][W[p]]+c_[face[p]][C[p]]; for(int q=0;q<p;q++) e+=fWW[p][q][W[p]][W[q]]+fCC[p][q][C[p]][C[q]]; for(int q=0;q<24;q++) e+=fWC[p][q][W[p]][C[q]]; for(int q=0;q<7;q++) e+=fWK[p][q][W[p]][Kp[q]]+fCK[p][q][C[p]][Kp[q]]; }
     for(int p=0;p<7;p++){e+=k_[p][Kp[p]]; for(int q=0;q<p;q++)e+=fKK[p][q][Kp[p]][Kp[q]];}
     bool pr=true; if(!ref){ vector<int> ids=A.id; ids.insert(ids.end(),B.id.begin(),B.id.end()); int nid=ids.size();
      for(int z=2;z<nid&&pr;z++){int A=ids[z-2]-1,B=ids[z-1]-1,Cc=ids[z]-1; auto wd=[](int s){int r=s%63+1;return (((r>>2)&3)-(r&3))&3;}; if(A/63==Cc/63&&B/63<A/63&&wd(A)==2&&wd(Cc)==2&&B%63+1==40)pr=false;} for(int z=1;z<nid&&pr;z++){uint64_t code=0;int sh=0;for(int L=0;L<6&&z-L>=0;L++){code|=(uint64_t)ids[z-L]<<sh;sh+=8;if(L&&inF(code)){pr=false;break;}}} }
     for(int t=0;t<NT;t++)if(e<=th[t]){RA[bt][t]+=w8;if(pr)RP[bt][t]+=w8;} } } }
 printf("%s M %d batches %d joined pairs %.3e contact-free %.0f\n",ref?"REFERENCE":"WORDS",M,nb,comb,hits);
 for(int t=0;t<NT;t++){ auto ms=[&](vector<vector<D>>&R,D&m,D&e){m=0;e=0;for(auto&r:R)m+=r[t]/nb;for(auto&r:R)e+=(r[t]-m)*(r[t]-m);e=sqrt(e/nb/max(1,nb-1));}; D m1,e1,m2,e2; ms(RA,m1,e1); ms(RP,m2,e2); printf("%6.2f %.6e %.2e %.6e %.2e\n",th[t],m1,e1,m2,e2); } }
