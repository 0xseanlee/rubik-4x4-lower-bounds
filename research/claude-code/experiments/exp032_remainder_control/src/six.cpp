// Six disjoint five-piece clusters (4 wings + 1 corner each, 30 of 31 wings and corners): product tilt h = prod r_j^{-beta} under the word law (sampled canonical words, D<=35)
// and under the uniform law on admissible placements (sampled random permutations). Also the product of the exact single-cluster values.
// usage (start in p7/): six words(millions) seed
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef double D; int pm[3][3][3][24]; int face[24],K7[7];
int CL[6][5]={{1,3,9,0,0},{4,6,10,2,1},{5,7,11,15,2},{12,16,18,8,3},{13,17,19,21,4},{14,20,22,23,5}};
int main(int c,char**a){ const int Dm=35; long n=atof(a[1])*1e6; int seed=atoi(a[2]); FILE*f=fopen("perms.bin","rb"); if(!fread(pm,sizeof pm,1,f))return 1; fclose(f); f=fopen("energy_D35.bin","rb"); if(!fread(face,sizeof face,1,f)||!fread(K7,sizeof K7,1,f))return 1; fclose(f);
 size_t N=24*24*24*24*24; vector<vector<float>> R(6,vector<float>(N)); for(int j=0;j<6;j++){ FILE*g=fopen(("../cp24/c"+to_string(j)+".bin").c_str(),"rb"); if(fread(R[j].data(),4,N,g)!=N)return 2; fclose(g); for(auto&x:R[j])x=x>0?log(x):NAN; }
 // exact single-cluster values
 vector<D> bs={1,2,4,8,16,24,32,48,64,96}; int nb=bs.size(); vector<vector<D>> Ew(6,vector<D>(nb)),Eu=Ew; for(int j=0;j<6;j++)for(int b=0;b<nb;b++){D u=0,w=0;long m=0;for(float x:R[j])if(x==x){D h=exp(-bs[b]*x);u+=h;w+=h*exp((D)x);m++;}Eu[j][b]=u/m;Ew[j][b]=w/m;}
 vector<array<int,3>> T[4]; static uint8_t W[3][64][24],KK[3][64][24]; for(int i=0;i<4;i++)for(int j=0;j<4;j++)for(int k=0;k<4;k++){int co=(i!=0)+(j!=i)+(k!=j); if(co)T[co].push_back({i,j,k}); for(int ax=0;ax<3;ax++)for(int s=0;s<24;s++){int x=s,y=s;int t[3]={i,j,k};for(int l=0;l<3;l++)for(int q=0;q<t[l];q++){x=pm[0][ax][l][x];y=pm[2][ax][l][y];}W[ax][i+4*j+16*k][s]=x;KK[ax][i+4*j+16*k][s]=y;}}
 vector<D> G(Dm+1); for(int r=0;r<=Dm;r++){G[r]=1; for(int co=1;co<=3&&co<=r;co++) G[r]+=2*T[co].size()*G[r-co];}
 // corner states: 24 = 8 slots x 3 orientations; slot-equivalence via K orbit: two states share a slot iff same class
 int corn=0; vector<int> cls(24,-1); { // find slot classes: states reachable as orientation variants; use the list of states of distinct pieces at the start plus turning: x,y in same slot iff no word separates -> use letters: build from geometry: states that always map together
   for(int s=0;s<24;s++)if(cls[s]<0){ cls[s]=corn; for(int t=s+1;t<24;t++){ // same slot iff for every layer move: both moved or both fixed, for all images under all words (check by closure)
        set<pair<int,int>> seen; vector<pair<int,int>> st={{s,t}}; seen.insert({s,t}); bool ok=true; while(ok&&!st.empty()){auto [x,y]=st.back();st.pop_back(); for(int ax=0;ax<3&&ok;ax++)for(int l=0;l<3;l++){int X=pm[2][ax][l][x],Y=pm[2][ax][l][y]; if((X!=x)!=(Y!=y)){ok=false;break;} if(seen.insert({X,Y}).second)st.push_back({X,Y});}} if(ok)cls[t]=corn; } corn++; } }
 printf("corner slot classes %d\n",corn); vector<vector<int>> slot(corn); for(int s=0;s<24;s++)slot[cls[s]].push_back(s); int s8=-1; { set<int> used; for(int j=0;j<7;j++)used.insert(cls[K7[j]]); for(int s=0;s<corn;s++)if(!used.count(s))s8=s; } vector<int> fs; for(int s=0;s<corn;s++)if(s!=s8)fs.push_back(s);
 vector<vector<D>> Sw(4,vector<D>(nb,0)); D rw[2]={0,0}; vector<D> sw(nb,0),sw2(nb,0),su(nb,0),su2(nb,0); vector<D> thr; for(D t=-0.2;t>-1.6;t-=0.1)thr.push_back(t); vector<long> cw(thr.size(),0),cu(thr.size(),0);
 #pragma omp parallel
 { seed_seq sq{seed,omp_get_thread_num()}; mt19937_64 g(sq); auto U=[&]{return (g()>>11)*0x1.0p-53;}; vector<D> a1(nb,0),a2(nb,0),b1(nb,0),b2(nb,0); vector<long> tw(thr.size(),0),tu(thr.size(),0);
 auto ev=[&](int*w,int*k){ D L=0; for(int j=0;j<6;j++){ size_t i=0; for(int t=0;t<4;t++)i=i*24+w[CL[j][t]]; i=i*24+k[CL[j][4]]; L+=R[j][i]; } return L; };
 #pragma omp for schedule(static)
 for(long i=0;i<n;i++){ int w[24],k[7]; for(int j=0;j<24;j++)w[j]=j; for(int j=0;j<7;j++)k[j]=K7[j]; int r=Dm,last=-1;
  while(1){ int na=last<0?3:2; D tot=1; for(int co=1;co<=3&&co<=r;co++) tot+=na*T[co].size()*G[r-co]; D x=U()*tot-1; if(x<0)break; int co=1; while(co<3&&co<r&& x>=na*T[co].size()*G[r-co]){x-=na*T[co].size()*G[r-co];co++;}
    int ax; do ax=g()%3; while(ax==last); last=ax; auto&t=T[co][g()%T[co].size()]; int id=t[0]+4*t[1]+16*t[2]; const uint8_t*q=W[ax][id],*v=KK[ax][id]; for(int j=0;j<24;j++)w[j]=q[w[j]]; for(int j=0;j<7;j++)k[j]=v[k[j]]; r-=co; }
  D L=ev(w,k); for(int b=0;b<nb;b++){D h=exp(-bs[b]*L);a1[b]+=h;a2[b]+=h*h;} for(size_t t=0;t<thr.size();t++)tw[t]+=L<=thr[t];
  // uniform admissible placement
  int p[24]; for(int j=0;j<24;j++)p[j]=j; for(int j=23;j>0;j--)swap(p[j],p[g()%(j+1)]); int s7[7]; for(int j=0;j<7;j++)s7[j]=fs[j]; for(int j=6;j>0;j--)swap(s7[j],s7[g()%(j+1)]); int kk[7]; for(int j=0;j<7;j++)kk[j]=slot[s7[j]][g()%3];
  L=ev(p,kk); for(int b=0;b<nb;b++){D h=exp(-bs[b]*L);b1[b]+=h;b2[b]+=h*h;} for(size_t t=0;t<thr.size();t++)tu[t]+=L<=thr[t]; }
 #pragma omp critical
 { for(int b=0;b<nb;b++){sw[b]+=a1[b];sw2[b]+=a2[b];su[b]+=b1[b];su2[b]+=b2[b];} for(size_t t=0;t<thr.size();t++){cw[t]+=tw[t];cu[t]+=tu[t];} } }
 printf("words %ld, placements %ld\n beta | product of exact single-cluster ratios E_w h/E_u h | sampled E_w prod h / E_u prod h (physical uniform law) +- | E_w prod/prod E_w | E_u prod/prod E_u | eff. share of uniform weight\n",n,n);
 for(int b=0;b<nb;b++){ D pw=1,pu=1;for(int j=0;j<6;j++){pw*=Ew[j][b];pu*=Eu[j][b];} D w=sw[b]/n,u=su[b]/n,ew=sqrt((sw2[b]/n-w*w)/n)/w,eu=sqrt((su2[b]/n-u*u)/n)/u; printf(" %4.0f | %.4f | %.4f +- %.4f | %.4f | %.4f | %.3g\n",bs[b],pw/pu,w/u,w/u*hypot(ew,eu),w/pw,u/pu,u*u/(su2[b]/n)); }
 puts(" threshold on L=sum ln r_j: share uniform, share words, ratio +-"); for(size_t t=0;t<thr.size();t++)if(cw[t]>50)printf("  L<=%.1f  %.3e %.3e  %.4f +- %.4f\n",thr[t],(D)cu[t]/n,(D)cw[t]/n,(D)cw[t]/cu[t],(D)cw[t]/cu[t]*sqrt(1.0/cw[t]+1.0/cu[t])); }
