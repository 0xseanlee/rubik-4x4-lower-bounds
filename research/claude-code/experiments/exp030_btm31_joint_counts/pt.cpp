// Replica-exchange estimate of R(beta)=E_w[exp(-beta E)|q*]/E_u[exp(-beta E)|q*] for words of cost 30 with corner state q*.
// E = sum of singles (conditional on q*, from ct file) + exact unconditional pair log densities ww,wc,cc.   usage: pt ct.bin bmax nlev sweeps seed terms(WXC: X=wing-wing)
#include "c31.h"
int face[24],K7[7],st_[24][2]; static D w0[24][24],c0[6][24],k0[7][24],ww[24][24][24][24],wc[24][6][24][24],cc[6][6][24][24];
static float eW[24][24],eC[24][24],WW[24][24][24][24],CC[24][24][24][24],WC[24][24][24][24];
static inline D energy(const Pos&p){ float e=0; for(int i=0;i<24;i++){ int s=p.W[i],t=p.C[i]; e+=eW[i][s]+eC[i][t]; for(int j=0;j<i;j++)e+=WW[i][j][s][p.W[j]]+CC[i][j][t][p.C[j]]; for(int j=0;j<24;j++)e+=WC[i][j][s][p.C[j]]; } return e; }
int main(int n,char**v){ FILE*f=fopen("energyBTM_D30.bin","rb"); auto R=[&](void*p,size_t b){ if(fread(p,1,b,f)!=b) exit(1);}; R(face,sizeof face);R(K7,sizeof K7);R(st_,sizeof st_);R(w0,sizeof w0);R(c0,sizeof c0);R(k0,sizeof k0);R(ww,sizeof ww);R(wc,sizeof wc);R(cc,sizeof cc); fclose(f);
 const char*terms=n>6?v[6]:"WXCY"; bool tW=strchr(terms,'W'),tX=strchr(terms,'X'),tC=strchr(terms,'C'),tY=strchr(terms,'Y');
 vector<int64_t> W1(576),C1(144); int64_t hd[2]; f=fopen(v[1],"rb"); R(hd,16);R(W1.data(),576*8);R(C1.data(),144*8);fclose(f); int st=hd[0]; D N=hd[1];
 for(int i=0;i<24;i++)for(int s=0;s<24;s++){eW[i][s]=tW?log(W1[i*24+s]/N*24):0;eC[i][s]=tC?log(C1[face[i]*24+s]/N*6):0;} for(int i=0;i<24;i++)for(int j=0;j<24;j++)for(int s=0;s<24;s++)for(int t=0;t<24;t++){WW[i][j][s][t]=tX?ww[i][j][s][t]:0;CC[i][j][s][t]=tC?cc[face[i]][face[j]][s][t]:0;WC[i][j][s][t]=tY?wc[i][face[j]][s][t]:0;}
 D bmax=atof(v[2]);int nl=atoi(v[3]);long sw=atol(v[4]);int seed=atoi(v[5]); loadsyl();corners();dp(30,true);u32 e0=E0(); D lam=TOT[st]/2014391545704297545527166474649600000000.0; printf("state %d: %.5f words/position, terms %s\n",st,lam,terms);
 vector<D> B(nl); for(int i=0;i<nl;i++)B[i]=bmax*pow((D)i/(nl-1),1.6); int T=omp_get_max_threads(); vector<vector<D>> mw(nl,vector<D>(T,0)),mu=mw,mw2=mw; vector<vector<D>> sa(nl,vector<D>(T,0)),ac=sa; vector<D> mnW(nl,1e9),mnU(nl,1e9);
 #pragma omp parallel
 { int id=omp_get_thread_num(); RNG r(seed*1000003ULL+id*7717ULL+11); vector<vector<uint8_t>> w(nl); vector<D> E(nl),U(nl); vector<Pos> P(nl); for(int l=0;l<nl;l++){sampw(r,st,30,3,w[l],e0);Pos p;evalw(w[l].data(),w[l].size(),p);E[l]=energy(p);ident(P[l]);for(int i=23;i>0;i--){swap(P[l].W[i],P[l].W[r.n(i+1)]);swap(P[l].C[i],P[l].C[r.n(i+1)]);}U[l]=energy(P[l]);}
   vector<D> s1(nl,0),s2(nl,0),su(nl,0),acc(nl,0),sacc(nl,0),mn(nl,1e9),mnu(nl,1e9); long cnt=0; vector<uint8_t> x,y; long burn=sw/4;
   for(long it=-burn;it<sw;it++){ for(int l=0;l<nl;l++){ for(int rep=0;rep<4;rep++){ // window move
        auto&z=w[l]; int L; int q=r.n(20); L=q==0?30:(q<3?9+r.n(12):1+r.n(8)); int p0=r.n(30-L+1); int a=0;size_t i=0; while(i<z.size()&&a<p0){a+=S[z[i]].c;i++;} if(a!=p0)continue; size_t j=i;a=0; u32 h=e0; while(j<z.size()&&a<L){a+=S[z[j]].c;h=RT[S[z[j]].a][S[z[j]].r][h];j++;} if(a!=L)continue;
        x.assign(z.begin(),z.begin()+i); if(!sampw(r,h,L,j<z.size()?S[z[j]].a:3,x,e0))continue; if(i&&S[x[i]].a==S[x[i-1]].a)continue; x.insert(x.end(),z.begin()+j,z.end()); Pos p;evalw(x.data(),x.size(),p);D e=energy(p); if(e<=E[l]||r.u()<exp(-B[l]*(e-E[l]))){z.swap(x);E[l]=e;if(it>=0)acc[l]++;} }
        // uniform side: 12 swaps
        for(int rep=0;rep<6;rep++){ Pos q=P[l]; int a=r.n(24),b=r.n(24); if(rep&1)swap(q.W[a],q.W[b]);else swap(q.C[a],q.C[b]); D e=energy(q); if(e<=U[l]||r.u()<exp(-B[l]*(e-U[l]))){P[l]=q;U[l]=e;} } mn[l]=min(mn[l],E[l]);mnu[l]=min(mnu[l],U[l]); }
      for(int l=(it&1);l+1<nl;l+=2){ D d=(B[l+1]-B[l])*(E[l+1]-E[l]); if(d>=0||r.u()<exp(d)){swap(E[l],E[l+1]);w[l].swap(w[l+1]);if(it>=0)sacc[l]++;} d=(B[l+1]-B[l])*(U[l+1]-U[l]); if(d>=0||r.u()<exp(d)){swap(U[l],U[l+1]);swap(P[l],P[l+1]);} }
      if(it>=0){cnt++;for(int l=0;l<nl;l++){s1[l]+=E[l];s2[l]+=E[l]*E[l];su[l]+=U[l];}} }
   #pragma omp critical
   for(int l=0;l<nl;l++){mw[l][id]=s1[l]/cnt;mu[l][id]=su[l]/cnt;mw2[l][id]=s2[l]/cnt;ac[l][id]=acc[l]/cnt/4;sa[l][id]=2*sacc[l]/cnt;mnW[l]=min(mnW[l],mn[l]);mnU[l]=min(mnU[l],mnu[l]);} }
 auto av=[&](vector<D>&a){D s=0;for(D x:a)s+=x;return s/a.size();}; auto sd=[&](vector<D>&a){D m=av(a),s=0;for(D x:a)s+=(x-m)*(x-m);return sqrt(s/(a.size()*max<size_t>(1,a.size()-1)));}; D lr=0,le=0,lu=0; for(int b=0;b<nl;b++){ if(b){D h=B[b]-B[b-1];lr+=h*(av(mu[b])-av(mw[b])+av(mu[b-1])-av(mw[b-1]))/2;le+=h*h*(pow(sd(mu[b]),2)+pow(sd(mw[b]),2));lu-=h*(av(mu[b])+av(mu[b-1]))/2;} D ent=B[b]*av(mu[b])+lu; // ln Z_u + beta<E>_u = -KL(tilt||uniform)
   printf("beta %6.2f  <E>_w %.4f(%.4f) <E>_u %.4f(%.4f)  KL_u %.2f nats  logR %.4f+-%.3f  R %.4f  words/pos %.3f  acc %.2f swap %.2f  minE w %.3f u %.3f\n",B[b],av(mw[b]),sd(mw[b]),av(mu[b]),sd(mu[b]),-ent,lr,sqrt(le),exp(lr),lam*exp(lr),av(ac[b]),av(sa[b]),mnW[b],mnU[b]); } }
