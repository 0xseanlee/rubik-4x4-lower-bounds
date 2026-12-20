// Enumerate quarter paths in the signed cut coordinate and emit witnesses.
// Smallest base-64 digit first. Nonzero digits encode move index + 1.
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <set>
#include <unordered_map>
#include <vector>
#ifdef NDEBUG
#error Keep assertions enabled
#endif
using namespace std;
using U=uint32_t;
using Word=uint64_t;
constexpr U M=0xffffff;
U canon(U x){return min(x,x^M);}
struct Transform {
    U a[3][256]{};
    void read(){
        U seen=0;
        for(int i=0;i<24;i++){
            U j;cin>>j;assert(cin&&j<24);
            seen|=1<<j;
            a[i/8][1<<(i%8)]=1<<j;
        }
        assert(seen==M);
        for(auto& row:a)for(int i=1;i<256;i++)row[i]=row[i&(i-1)]|row[i&-i];
    }
    U operator()(U x)const{return a[0][x&255]|a[1][x>>8&255]|a[2][x>>16];}
};
struct State{
    U r,u,x;
    bool operator==(const State&)const=default;
};
struct Hash{
    size_t operator()(State v)const{
        return ((Word(v.r)*16777259+v.u)*16777259+v.x)*0xa0761d6478bd642full;
    }
};
struct Step{
    Transform c,w;
    U flip;
    State operator()(State v)const{
        U r=c(v.r),u=c(v.u),x=c(v.x&M);
        return {r,min(u,u^r^M),min(x,x^r)^((v.x&~M)^flip)};
    }
    void read(bool rot=false){
        U tag=0,f=0;
        if(!rot)cin>>tag>>f;
        c.read();w.read();
        assert(f<2);
        flip=f<<24;
    }
};
using Cut=pair<U,U>;
using Ball=unordered_map<State,vector<Cut>,Hash>;
int main(int argc,char**argv){
    assert(argc==2);
    vector<State> root;
    for(int i=0;i<6;i++){U s;cin>>s;root.push_back({0xff0000,255,s<<16});}
    Step rot[3];
    for(auto& r:rot)r.read(true);
    vector<Step> steps;
    for(int j=0;j<54;j++){
        Step m;m.read();
        if(j%3!=1)steps.push_back(m);
    }
    assert(steps.size()==36);
    for(int i=0;i<36;i++){
        assert(steps[i].flip==steps[i^1].flip);
        for(U t=1;t<=M;t<<=1){
            assert(steps[i].c(steps[i^1].c(t))==t);
            assert(steps[i].w(steps[i^1].w(t))==t);
        }
    }
    Ball z;
    vector<pair<State,U>> seeds;
    for(auto s:root)seeds.push_back({s,4095});
    for(size_t i=0;i<seeds.size();i++)for(auto& r:rot){
        auto [s,w]=seeds[i];
        auto y=pair{r(s),canon(r.w(w))};
        if(find(seeds.begin(),seeds.end(),y)==seeds.end())seeds.push_back(y);
    }
    assert(seeds.size()==18);
    for(auto [s,w]:seeds)z[s].push_back({w,0});
    for(int d=1;d<=4;d++){
        Ball next=z;
        for(auto& [s,v]:z)for(U i=0;i<36;i++){
            auto& m=steps[i];auto& a=next[m(s)];
            for(auto [w,path]:v)a.push_back({canon(m.w(w)),(path<<6)+((i^1)+1)});
        }
        size_t n=0;
        for(auto& [s,v]:next){
            sort(v.begin(),v.end());
            v.erase(unique(v.begin(),v.end(),[](Cut a,Cut b){return a.first==b.first;}),v.end());
            n+=v.size();
        }
        z.swap(next);
        cout<<"back "<<d<<" "<<z.size()<<" "<<n<<endl;
    }
    int id=0;
    for(auto s:root){
        vector<Word> best(1<<23,~Word(0));
        int undo[4];
        auto forward=[&](auto&& go,State k,int d,Word p)->void{
            auto it=z.find(k);
            if(it!=z.end())for(auto [cut,word]:it->second){
                U j=cut;
                for(int i=d;i>0;i--)j=steps[undo[i-1]].w(j);
                auto& slot=best[canon(j)];
                slot=min(slot,p+(Word(word)<<(6*d)));
            }
            if(d<4)for(int j=0;j<36;j++){
                undo[d]=j^1;
                go(go,steps[j](k),d+1,p+(Word(j+1)<<(6*d)));
            }
        };
        forward(forward,s,0,0);
        ofstream f(string(argv[1])+to_string(id),ios::binary);
        size_t total=0;
        for(U i=0;i<best.size();i++)if(best[i]!=~Word(0)){
            assert(popcount(i)==12&&best[i]<(Word(1)<<48));
            f.write((char*)&i,sizeof(i));f.write((char*)&best[i],sizeof(Word));++total;
        }
        f.close();assert(f);
        cout<<"paths "<<id++<<" "<<total<<endl;
    }
}
