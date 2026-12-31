// EXP_033: sigma-fixed positions reached by structured words, as a test of route R1 of the second Claude session (order-3 symmetric, contact-free targets).
// J = <cuts at depth 2 on the three axes> moves the eight octants rigidly, is a copy of the 2x2x2 group (3,674,160 elements), and has 9*6^(c-1) canonical words of cost c.  sigma = order-3 rotation about the diagonal through the fixed corner.
// J has 162 sigma-fixed elements.  Y = pons asinorum (cuts 1 and 3 by a half turn on every axis): sigma-fixed, cost 6, six orders of three commuting syllables.  Words (J-part)(Y)(J-part) are canonical after merging equal axes at the two joints, at
// unchanged cost, and the decomposition of the word is unique, so the exact numbers of J-words multiply.  The program lists all products that are contact-free (no two neighbouring cubies whose common faces all carry equal colours).
// (For k = 1, 3 the cuts at depth k do NOT generate a copy of the 2x2x2 group; an earlier version assumed that and was stopped by its own check.)      usage: symfam   -> cand.txt
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef unsigned __int128 U; typedef array<uint8_t,96> P; struct Sf{int8_t p[3],n[3];};
int main(int c,char**a){ const int D=35;
 vector<Sf> F; map<array<int,6>,int> id; for(int ax=0;ax<3;ax++)for(int s=0;s<2;s++)for(int i=0;i<4;i++)for(int j=0;j<4;j++){Sf g;int b=(ax+1)%3,d=(ax+2)%3;g.p[ax]=s*3;g.p[b]=i;g.p[d]=j;g.n[0]=g.n[1]=g.n[2]=0;g.n[ax]=s?1:-1;id[{g.p[0],g.p[1],g.p[2],g.n[0],g.n[1],g.n[2]}]=F.size();F.push_back(g);}
 auto ID=[&](const Sf&g){return id.at({g.p[0],g.p[1],g.p[2],g.n[0],g.n[1],g.n[2]});}; auto rot=[&](int ax,Sf g){int b=(ax+1)%3,d=(ax+2)%3;Sf q=g;q.p[b]=3-g.p[d];q.p[d]=g.p[b];q.n[b]=-g.n[d];q.n[d]=g.n[b];return q;};
 int fc[96]; for(int i=0;i<96;i++)for(int x=0;x<3;x++)if(F[i].n[x])fc[i]=2*x+(F[i].n[x]>0);
 static P LT[4][3][4]; for(int k=1;k<4;k++)for(int ax=0;ax<3;ax++)for(int e=0;e<4;e++)for(int i=0;i<96;i++){Sf g=F[i];if(g.p[ax]>=k)for(int t=0;t<e;t++)g=rot(ax,g);LT[k][ax][e][i]=ID(g);}
 P SG; for(int i=0;i<96;i++){Sf g;for(int x=0;x<3;x++){g.p[(x+1)%3]=F[i].p[x];g.n[(x+1)%3]=F[i].n[x];}SG[i]=ID(g);} int sc[6]; for(int f=0;f<6;f++)sc[f]=(f/2+1)%3*2+f%2;
 for(int k=1;k<4;k++)for(int ax=0;ax<3;ax++)for(int e=1;e<4;e++)for(int i=0;i<96;i++)if(SG[LT[k][ax][e][i]]!=LT[k][(ax+1)%3][e][SG[i]]){puts("sigma check failed");return 1;}
 // contacts: neighbouring facelet pairs of neighbouring cubies, grouped by cubie pair
 vector<vector<array<int,2>>> SP; { map<vector<int>,int> kk; for(int i=0;i<96;i++)for(int ax=0;ax<3;ax++)if(F[i].n[ax]==0&&F[i].p[ax]<3){Sf g=F[i];g.p[ax]++;vector<int> key={F[i].p[0],F[i].p[1],F[i].p[2],g.p[0],g.p[1],g.p[2]};if(!kk.count(key)){kk[key]=SP.size();SP.push_back({});}SP[kk[key]].push_back({i,ID(g)});} } printf("contacts %zu\n",SP.size());
 // BFS of the corner action (7 free corners; one facelet each)
 int cf[7],nc=0; { set<vector<int>> used; for(int i=0;i<96;i++){auto&g=F[i];bool co=true;for(int x=0;x<3;x++)co&=g.p[x]==0||g.p[x]==3;if(!co)continue;vector<int> q={g.p[0],g.p[1],g.p[2]};if(q==vector<int>{0,0,0}||!used.insert(q).second)continue;cf[nc++]=i;} } int ci[96];memset(ci,-1,sizeof ci);int nn=0;for(int i=0;i<96;i++){auto&g=F[i];bool co=true;for(int x=0;x<3;x++)co&=g.p[x]==0||g.p[x]==3;if(co)ci[i]=nn++;} int cinv[24];for(int i=0;i<96;i++)if(ci[i]>=0)cinv[ci[i]]=i;
 auto key=[&](const uint8_t*s){uint64_t k=0;for(int j=0;j<7;j++)k=k<<5|s[j];return k;}; vector<array<uint8_t,7>> S; S.reserve(3674160); const int HB=1<<23; vector<int> HT(HB,-1); auto look=[&](const array<uint8_t,7>&s,bool ins){uint64_t k=key(s.data()),h=(k*0x9E3779B97F4A7C15ULL)>>41;while(HT[h]>=0){if(S[HT[h]]==s)return HT[h];h=(h+1)&(HB-1);}if(ins){HT[h]=S.size();S.push_back(s);return -1;}return -2;};
 array<uint8_t,7> s0; for(int j=0;j<7;j++)s0[j]=ci[cf[j]]; look(s0,true); vector<int> par(1,-1); vector<uint8_t> let(1,0),dep(1,0); for(size_t i=0;i<S.size();i++)for(int ax=0;ax<3;ax++)for(int e=1;e<4;e++){array<uint8_t,7> t;for(int j=0;j<7;j++)t[j]=ci[LT[2][ax][e][cinv[S[i][j]]]];if(look(t,true)==-1){par.push_back(i);let.push_back(ax*4+e);dep.push_back(dep[i]+1);}}
 size_t n=S.size(); printf("corner states %zu\n",n); vector<int> tr(n*9); 
 #pragma omp parallel for
 for(size_t i=0;i<n;i++)for(int ax=0;ax<3;ax++)for(int e=1;e<4;e++){array<uint8_t,7> t;for(int j=0;j<7;j++)t[j]=ci[LT[2][ax][e][cinv[S[i][j]]]];tr[i*9+ax*3+e-1]=look(t,false);}
 auto wordof=[&](int i){vector<int> w;while(i){w.push_back(let[i]);i=par[i];}reverse(w.begin(),w.end());return w;};      // first letter applied first
 auto elem=[&](const vector<int>&w,int k){P x;for(int i=0;i<96;i++)x[i]=i;for(int l:w)for(int i=0;i<96;i++)x[i]=LT[k][l/4][l%4][x[i]];return x;};
 vector<int> fix; { // sigma-fixed corner states
   for(size_t i=0;i<n;i++){ if(dep[i]>11)continue; bool ok=true; // image of the corner facelets of the conjugate must agree: use words only for candidates that pass a cheap test
     int cur=0; if(i){auto w=wordof(i);int st=0;for(int l:w)st=tr[(size_t)st*9+(l/4+1)%3*3+l%4-1];cur=st;ok=cur==(int)i;} if(ok)fix.push_back(i);} } printf("sigma-fixed corner states %zu\n",fix.size()); map<int,int> dd;for(int i:fix)dd[dep[i]]++;for(auto&q:dd)printf(" d=%d:%d",q.first,q.second);puts("");
 // exact number of canonical words in J of cost c reaching each fixed state
 int nf=fix.size(); vector<vector<U>> cnt(nf,vector<U>(D+1,0)); { vector<vector<U>> la(3,vector<U>(n,0)),nw=la; for(int i=0;i<nf;i++)cnt[i][0]=fix[i]==0; for(int d=1;d<=D;d++){ for(int ax=0;ax<3;ax++){
    #pragma omp parallel for schedule(static)
    for(size_t i=0;i<n;i++){U s=0;for(int e=1;e<4;e++){size_t j=tr[i*9+ax*3+e-1]; if(d==1)s+=j==0;else s+=la[(ax+1)%3][j]+la[(ax+2)%3][j];}nw[ax][i]=s;} } swap(la,nw); for(int i=0;i<nf;i++)cnt[i][d]=la[0][fix[i]]+la[1][fix[i]]+la[2][fix[i]]; U tot=0;if(d==D){for(int ax=0;ax<3;ax++)for(size_t i=0;i<n;i++)tot+=la[ax][i];U ex=9;for(int i=1;i<d;i++)ex*=6;printf("cost %d: total equals 9*6^(c-1): %s\n",d,tot==ex?"yes":"NO");} } }
 // J = cuts at depth 2 only (octants move rigidly, so an element is fixed by its corner state).  y = pons asinorum: cuts 1 and 3 by a half turn on all three axes (cost 6, six orders of the three commuting syllables).
 vector<P> EL(nf); for(int i=0;i<nf;i++){EL[i]=elem(wordof(fix[i]),2);for(int q=0;q<96;q++)if(SG[EL[i][q]]!=EL[i][SG[q]]){puts("element not sigma-fixed");return 1;}}
 P Y; for(int q=0;q<96;q++)Y[q]=q; for(int ax=0;ax<3;ax++)for(int k=1;k<4;k+=2)for(int q=0;q<96;q++)Y[q]=LT[k][ax][2][Y[q]];
 for(int o1=0;o1<3;o1++)for(int o2=0;o2<3;o2++)if(o2!=o1){int o3=3-o1-o2;P Z;for(int q=0;q<96;q++)Z[q]=q;for(int ax:{o1,o2,o3})for(int k=1;k<4;k+=2)for(int q=0;q<96;q++)Z[q]=LT[k][ax][2][Z[q]];if(Z!=Y){puts("pons order matters");return 1;}} for(int q=0;q<96;q++)if(SG[Y[q]]!=Y[SG[q]]){puts("pons not sigma-fixed");return 1;}
 auto dbl=[](U x){return (double)x;}; auto cum=[&](int i,int m){double s=0;for(int c=0;c<=m;c++)s+=dbl(cnt[i][c]);return s;};
 auto free_=[&](const uint8_t*col){for(auto&v:SP){bool e=true;for(auto&p:v)if(col[p[0]]!=col[p[1]]){e=false;break;}if(e)return false;}return true;};
 auto colour=[&](initializer_list<const P*> seq,uint8_t*col){for(int q=0;q<96;q++){int z=q;for(auto p:seq)z=(*p)[z];col[z]=fc[q];}};   // first element of seq is applied first
 auto fixedc=[&](const uint8_t*col){for(int f=0;f<96;f++)if(col[SG[f]]!=sc[col[f]])return false;return true;};
 { auto show=[&](int i){string r;const char*n[3]={"x","y","z"};for(int l:wordof(fix[i])){r+=n[l/4];r+=char('0'+l%4);r+=' ';}return r.empty()?string("(empty)"):r;}; auto p128=[](U x){string s;if(!x)s="0";while(x){s+=char('0'+int(x%10));x/=10;}reverse(s.begin(),s.end());return s;};
   for(int m:{26,27,28}){U mn=0;for(int i=0;i<nf;i++){U s=0;for(int c=0;c<=m;c++)s+=cnt[i][c];if(!i||s<mn)mn=s;}printf("min over the 162 fixed states of the J-words of cost <= %d: %s\n",m,p128(mn).c_str());}
   for(auto pr:{array<int,2>{41,2},array<int,2>{52,1}}){U t=0;for(int c1=0;c1<=29;c1++)for(int c2=0;c1+c2<=29;c2++)t+=cnt[pr[0]][c1]*cnt[pr[1]][c2];printf("position %d,%d: first J-part %s| second J-part %s| words of cost <= 35 of this shape: 6 * %s = %s\n",pr[0],pr[1],show(pr[0]).c_str(),show(pr[1]).c_str(),p128(t).c_str(),p128(6*t).c_str());} }
 FILE*g=fopen("cand.txt","w"); auto out=[&](const char*nm,int i,int j,double w,const uint8_t*col){fprintf(g,"%s %d %d %.6e ",nm,i,j,w);for(int q=0;q<96;q++)fprintf(g,"%d",col[q]);fputs("\n",g);};
 uint8_t col[96]; int n1=0,n2=0,n3=0; long n4=0; double m1=0,m2=0,m3=0,m4=0;
 for(int i=0;i<nf;i++){ double w=6*cum(i,29); colour({&Y,&EL[i]},col); if(!fixedc(col)){puts("?");return 1;} if(free_(col)){n1++;m1+=w;out("YJ",i,-1,w,col);} colour({&EL[i],&Y},col); if(free_(col)){n2++;m2+=w;out("JY",i,-1,w,col);} colour({&Y,&EL[i],&Y},col); w=36*cum(i,23); if(free_(col)){n3++;m3+=w;out("YJY",i,-1,w,col);} }
 for(int i=0;i<nf;i++)for(int j=0;j<nf;j++){ colour({&EL[i],&Y,&EL[j]},col); if(!free_(col))continue; double s=0;for(int c1=0;c1<=29;c1++)if(cnt[i][c1])s+=dbl(cnt[i][c1])*cum(j,29-c1); n4++;m4+=6*s; if(i&&j)out("JYJ",i,j,6*s,col); }
 fclose(g); printf("contact-free: Y then J: %d of 162 (words %.3e) | J then Y: %d (%.3e) | Y J Y: %d (%.3e) | J Y J: %ld of 26244 (%.3e)\n",n1,m1,n2,m2,n3,m3,n4,m4);
 }
