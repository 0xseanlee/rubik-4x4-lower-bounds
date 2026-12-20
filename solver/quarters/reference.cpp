#include<bits/stdc++.h>
#ifdef NDEBUG
#error Assertions required
#endif
using namespace std;
uint16_t C[29][29400];
int A[29][12],B[29][12];
using P=array<int,12>;
P edge(P x,int i){
 P y;for(int j=0;j<12;j++)y[j]=A[i][x[B[i][j]]];return y;
}
int main(int argc,char**argv){
 assert(argc==2);
 ifstream s(string(argv[1])+"/s3coord.txt");
 string q;
 getline(s,q);getline(s,q);
 vector<int> h;
 for(int i=0;i<29;i++){
 int x,k;
 s>>x>>q>>q>>k;
 assert(x==i);if(k==i)h.push_back(i);
 for(int& a:A[i])s>>a;
 for(int& a:B[i])s>>a;
 }
 ifstream f(string(argv[1])+"/c3_move.u16");f.read((char*)C,sizeof(C));assert(f);
 while(s>>q && q!="CENTER3"){}
 int n,goal;s>>n>>goal;assert(s && n==29400 && goal==6238);
 for(auto name:{"b","s","w"}){
 auto L=h;
 if(string(name)=="s")erase_if(L,[](int i){return (i>=14&&i<20)||i>25;});
 if(string(name)=="w")erase_if(L,[](int i){return i>=20;});
 map<P,int> m;
 vector<P> z;
 vector<array<int,29>> moves;
 auto add=[&](P a){
 auto [it,b]=m.emplace(a,z.size());
 if(b){z.push_back(a);moves.push_back({});}
 return it->second;
 };
 P id; iota(id.begin(),id.end(),0);add(id);
 for(int j=0;j<2;j++){
 if(j==1){int n=z.size();for(int i=0;i<n;i++)for(int k:{0,2,6,8}) add(edge(z[i],k));}
 for(size_t i=0;i<z.size();i++)for(int a:L)moves[i][a]=add(edge(z[i],a));
 }
 for(int i=0;i<64;i++)for(int a:{0,2,6,8})moves[i][a]=m.at(edge(z[i],a));
 assert(m.size()==5632);
 for(int i=0;i<(int)z.size();i++)for(int a:{0,2,6,8}){
 auto it=m.find(edge(z[i],a));
 moves[i][a]=(it==m.end() ? -1 : it->second);
 }
 vector<unsigned char> d(z.size()*29400,255);
 vector<vector<int>> Q(100);
 auto put=[&](int u,int x){
 if(d[u]>x){d[u]=x;Q[x].push_back(u);}
 };
 put(goal,0);
 int total=0;
 for(int i=0;i<45;i++){
 int num=0;
 for(int v:Q[i]){
 if(d[v]!=i)continue;
 ++num;
 int a=v/29400,c=v%29400;
 for(int l:{0,2,6,8}) if(moves[a][l]>=0) put(moves[a][l]*29400+C[l][c],i+1);
 for(int l:L)put(moves[a][l]*29400+C[l][c],i+2);
 }
 total+=num;if(num||i==1)cout<<name<<" "<<i<<" "<<num<<endl;
 }
 assert(total==28385280); cout<<name<<" total "<<total<<endl;
 }
}
