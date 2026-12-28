// Thermodynamic integration for BTM words of cost <= 30: R(beta) = E_words[exp(-beta L)] / E_uniform[exp(-beta L)], L = pair energy (six colours).
// Word side: Metropolis on canonical words; proposal = uniform refill of a cost window whose ends are syllable boundaries (symmetric).
// Position side: Metropolis on uniform six-colour positions.  usage: ti energy.bin beta_max nbeta sweeps seed [pieces]
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef double D; static const int DD=30;
int face[24],K7[7],st[24][2]; static D w[24][24],c1[6][24],k1[7][24],ww[24][24][24][24],wc[24][6][24][24],cc[6][6][24][24],wk[24][7][24][24],ck[6][7][24][24],kk[7][7][24][24];
static float WW[24][24][24][24],CC[24][24][24][24],WC[24][24][24][24],WK[24][7][24][24],CK[24][7][24][24];
int stick[8][3],cubslot[7]; int onW=1,onC=1,onK=1;
struct Syl{int a,c;uint8_t p[72];}; vector<Syl> S; vector<int> byc[3][4];
struct Pos{uint8_t x[72];}; // x[i] = slot of piece/sticker i (0..23 wings, 24..47 centres, 48..71 corner stickers)
static void fromuint(){}
D energy(const Pos&p){ D e=0; const uint8_t*W=p.x,*C=p.x+24,*K=p.x+48; int s7[7]; if(onK)for(int q=0;q<7;q++)s7[q]=K[K7[q]];
 if(onW)for(int i=0;i<24;i++){ e+=w[i][W[i]]; for(int j=0;j<i;j++)e+=WW[i][j][W[i]][W[j]]; if(onC)for(int j=0;j<24;j++)e+=WC[i][j][W[i]][C[j]]; if(onK)for(int q=0;q<7;q++)e+=WK[i][q][W[i]][s7[q]]; }
 if(onC)for(int i=0;i<24;i++){ e+=c1[face[i]][C[i]]; for(int j=0;j<i;j++)e+=CC[i][j][C[i]][C[j]]; if(onK)for(int q=0;q<7;q++)e+=CK[i][q][C[i]][s7[q]]; }
 if(onK)for(int q=0;q<7;q++){ e+=k1[q][s7[q]]; for(int r=0;r<q;r++)e+=kk[q][r][s7[q]][s7[r]]; } return e; }
D cntE[4][4][40]; // fill[aL][aR][c]: number of syllable sequences of exact cost c, first axis != aL, last axis != aR (3 = none); recursion on first syllable
D cntT[4][40];    // tail fillings of cost <= c, first axis != aL (includes empty)
void counts(){ for(int aR=0;aR<4;aR++){ for(int aL=0;aL<4;aL++)cntE[aL][aR][0]=(aL==3||aR==3||aL!=aR); for(int c=1;c<40;c++)for(int aL=0;aL<4;aL++){D t=0;for(int a=0;a<3;a++)if(a!=aL)for(int k=1;k<=min(3,c);k++)t+=byc[a][k].size()*cntE[a][aR][c-k];cntE[aL][aR][c]=t;} }
 for(int c=0;c<40;c++)for(int aL=0;aL<4;aL++){D t=1;for(int a=0;a<3;a++)if(a!=aL)for(int k=1;k<=min(3,c);k++)t+=byc[a][k].size()*cntT[a][c-k];cntT[aL][c]=t;} }
struct RNG{mt19937_64 g;D u(){return uniform_real_distribution<D>()(g);} int n(int m){return g()%m;}};
void fillE(RNG&r,int aL,int aR,int c,vector<int>&out){ while(c>0){ D x=r.u()*cntE[aL][aR][c]; bool ok=false; for(int a=0;a<3&&!ok;a++)if(a!=aL)for(int k=1;k<=min(3,c);k++){D z=byc[a][k].size()*cntE[a][aR][c-k]; if(x<z){out.push_back(byc[a][k][r.n(byc[a][k].size())]);aL=a;c-=k;ok=true;break;}x-=z;} if(!ok){/*rounding*/ continue;} } }
void fillT(RNG&r,int aL,int c,vector<int>&out){ while(true){ D x=r.u()*cntT[aL][c]; if(x<1)return; x-=1; bool ok=false; for(int a=0;a<3&&!ok;a++)if(a!=aL)for(int k=1;k<=min(3,c);k++){D z=byc[a][k].size()*cntT[a][c-k]; if(x<z){out.push_back(byc[a][k][r.n(byc[a][k].size())]);aL=a;c-=k;ok=true;break;}x-=z;} if(!ok)return; } }
void eval(const vector<int>&v,Pos&p){ for(int i=0;i<72;i++)p.x[i]=i%24; for(int s:v){const uint8_t*q=S[s].p; for(int i=0;i<24;i++)p.x[i]=q[p.x[i]]; for(int i=24;i<48;i++)p.x[i]=q[24+p.x[i]]; for(int i=48;i<72;i++)p.x[i]=q[48+p.x[i]];} }
int main(int n,char**v){ FILE*f=fopen(v[1],"rb"); auto R=[&](void*p,size_t b){ if(fread(p,1,b,f)!=b) exit(1);};
 R(face,sizeof face);R(K7,sizeof K7);R(st,sizeof st);R(w,sizeof w);R(c1,sizeof c1);R(k1,sizeof k1);R(ww,sizeof ww);R(wc,sizeof wc);R(cc,sizeof cc);R(wk,sizeof wk);R(ck,sizeof ck);R(kk,sizeof kk);
 D bmax=atof(v[2]);int nb=atoi(v[3]);long sw=atol(v[4]);int seed=atoi(v[5]); if(n>6){onW=strchr(v[6],'W')!=0;onC=strchr(v[6],'C')!=0;onK=strchr(v[6],'K')!=0;}
 for(int i=0;i<24;i++)for(int j=0;j<24;j++)for(int s=0;s<24;s++)for(int t=0;t<24;t++){WW[i][j][s][t]=ww[i][j][s][t];CC[i][j][s][t]=cc[face[i]][face[j]][s][t];WC[i][j][s][t]=wc[i][face[j]][s][t];if(j<7){WK[i][j][s][t]=wk[i][j][s][t];CK[i][j][s][t]=ck[face[i]][j][s][t];}}
 {ifstream g("syl.bin",ios::binary); vector<int> a(189*74); g.read((char*)a.data(),a.size()*4); for(int i=0;i<189;i++){Syl s;s.a=a[i*74];s.c=a[i*74+1];for(int j=0;j<72;j++)s.p[j]=a[i*74+2+j];S.push_back(s);byc[s.a][s.c].push_back(i);}}
 counts(); printf("words <=30: %.6e\n",cntT[3][DD]);
 vector<D> beta(nb+1); for(int i=0;i<=nb;i++)beta[i]=bmax*pow((D)i/nb,1.5);
 int T=omp_get_max_threads(); vector<vector<D>> mw(nb+1,vector<D>(T,0)),mu=mw,acw=mw,mnw=mw,mnu=mw; vector<D> gmin(T,1e9),gminu(T,1e9);
 // check: stickers of a cubie move rigidly, K7 = reference stickers
 #pragma omp parallel
 { int id=omp_get_thread_num(); RNG r; r.g.seed(seed*1000003ULL+id); vector<int> v1; fillT(r,3,DD,v1); Pos p; eval(v1,p); D e=energy(p);
   // uniform position as arrays
   Pos q; {vector<int> a(24);iota(a.begin(),a.end(),0);shuffle(a.begin(),a.end(),r.g);for(int i=0;i<24;i++)q.x[i]=a[i];shuffle(a.begin(),a.end(),r.g);for(int i=0;i<24;i++)q.x[24+i]=a[i];}
   // corner state: use random long word for a uniform reachable corner state
   auto rndK=[&](Pos&z){Pos t;vector<int> u;for(int i=0;i<60;i++)u.push_back(r.n(189));eval(u,t);memcpy(z.x+48,t.x+48,24);}; rndK(q); D eu=energy(q);
   for(int b=0;b<=nb;b++){ D B=beta[b]; long N=sw; D s=0,su=0;long ac=0,cn=0,cu=0; D mn=1e9,mnuu=1e9;
     for(long it=-(N/4);it<N;it++){ // word step
       vector<int> v2; int cst=0; for(int x:v1)cst+=S[x].c; int L=1+r.n(3); bool tail=r.n(5)==0;
       if(tail){ int c0=DD-L; int acc=0;size_t i=0; while(i<v1.size()&&acc+S[v1[i]].c<=c0){acc+=S[v1[i]].c;i++;} if(!((i==v1.size())||acc==c0)){goto done;} v2.assign(v1.begin(),v1.begin()+i); {vector<int> t; if(i==v1.size()&&acc<c0) goto done; fillT(r,i?S[v1[i-1]].a:3,L,t); v2.insert(v2.end(),t.begin(),t.end());} }
       else { int p0=r.n(DD-L+1); int acc=0;size_t i=0; while(i<v1.size()&&acc<p0){acc+=S[v1[i]].c;i++;} if(acc!=p0)goto done; size_t j=i;int a2=0; while(j<v1.size()&&a2<L){a2+=S[v1[j]].c;j++;} if(a2!=L)goto done; vector<int> t; fillE(r,i?S[v1[i-1]].a:3,j<v1.size()?S[v1[j]].a:3,L,t); v2.assign(v1.begin(),v1.begin()+i); v2.insert(v2.end(),t.begin(),t.end()); v2.insert(v2.end(),v1.begin()+j,v1.end()); }
       { Pos p2; eval(v2,p2); D e2=energy(p2); if(e2<=e||r.u()<exp(-B*(e2-e))){v1.swap(v2);e=e2;p=p2;ac++;} }
       done: if(it>=0){s+=e;cn++;} mn=min(mn,e);
       // uniform step (several cheap swaps)
       for(int z=0;z<2;z++){ Pos q2=q; int ty=r.n(8); if(ty<3){int a=r.n(24),b=r.n(24);swap(q2.x[a],q2.x[b]);} else if(ty<6){int a=24+r.n(24),b=24+r.n(24);swap(q2.x[a],q2.x[b]);} else { const uint8_t*g=S[r.n(189)].p; if(ty==6)for(int i=48;i<72;i++)q2.x[i]=g[48+q2.x[i]]; else rndK(q2);} D e2=energy(q2); if(e2<=eu||r.u()<exp(-B*(e2-eu))){q=q2;eu=e2;} if(it>=0){su+=eu;cu++;} mnuu=min(mnuu,eu); }
     }
     mw[b][id]=s/cn;mu[b][id]=su/cu;acw[b][id]=(D)ac/(1.25*N);mnw[b][id]=mn;mnu[b][id]=mnuu; }
 }
 D lr=0,le=0; auto av=[&](vector<D>&a){D s=0;for(D x:a)s+=x;return s/a.size();}; auto sd=[&](vector<D>&a){D m=av(a),s=0;for(D x:a)s+=(x-m)*(x-m);return sqrt(s/(a.size()*max<size_t>(1,a.size()-1)));};
 for(int b=0;b<=nb;b++){ if(b){D d=(av(mu[b])-av(mw[b])+av(mu[b-1])-av(mw[b-1]))/2; lr+=d*(beta[b]-beta[b-1]); le+=pow((beta[b]-beta[b-1]),2)*(pow(sd(mu[b]),2)+pow(sd(mw[b]),2));}
  printf("beta %.3f  <L>_w %.4f(%.4f) <L>_u %.4f(%.4f)  log R %.4f +- %.3f  R %.5f  words/position %.3f  acc %.3f  min L words %.3f uniform %.3f\n",beta[b],av(mw[b]),sd(mw[b]),av(mu[b]),sd(mu[b]),lr,sqrt(le),exp(lr),59.25538*exp(lr),av(acw[b]),*min_element(mnw[b].begin(),mnw[b].end()),*min_element(mnu[b].begin(),mnu[b].end())); } }
