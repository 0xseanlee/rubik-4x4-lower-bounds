// Two-sided stage-2 cut enumeration in the geometric frame. All masks use
// the published numbering. Output one byte per canonical 24-bit cut index.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <tuple>
#include <vector>
using namespace std;
#ifdef NDEBUG
#error Keep assertions enabled
#endif
using U=uint32_t;
constexpr U full=(1<<24)-1;
struct Tab {
    U b[3][256]{};
    void read(Tab* reverse=nullptr) {
        array<int,24> perm{};
        for(int i=0;i<24;i++){
            int j;cin>>j;assert(cin && j>=0 && j<24);
            perm[i]=j;
            b[i/8][1<<(i%8)]=1u<<j;
            if(reverse)reverse->b[j/8][1<<(j%8)]=1u<<i;
        }
        assert(set<int>(perm.begin(),perm.end()).size()==24);
        fill();
        if(reverse)reverse->fill();
    }
    void fill(){
        for(auto& t:b) for(U x=1;x<256;x++)t[x]=t[x&(x-1)]|t[x&-x];
    }
    U operator()(U x)const{return b[0][x&255]|b[1][(x>>8)&255]|b[2][x>>16];}
};
struct State {
    U r,u,x,p;
    bool operator<(const State& o)const{
        return tie(r,u,x,p)<tie(o.r,o.u,o.x,o.p);
    }
};
struct Move {
    Tab c,w,back;
    U flip=0;
    State operator()(State s)const{
        U r=c(s.r),u=c(s.u),x=c(s.x);
        return {r,min(u,full^u^r),min(x,x^r),s.p^flip};
    }
};
const int code[]={0,18,28,46,54,56};
using Cut=pair<U,int>;
U canon(U y){return min(y,full^y);}
int main(int argc,char**argv){
    assert(argc==3);
    bool extra=string(argv[1])=="splits";
    bool all=extra||string(argv[1])=="all";
    assert(all||string(argv[1])=="local");
    int maxb=all?3:4;
    vector<State> start;
    for(int i=0;i<6;i++){
        U x;cin>>x;start.push_back({0xff0000,255,x<<16,0});
    }
    Move rot[3];
    for(auto& m:rot){m.c.read();m.w.read(&m.back);}
    vector<Move> moves;
    for(int i=0;i<54;i++){
        int local; Move m;
        cin>>local>>m.flip;
        m.c.read();m.w.read(&m.back);
        if(local||all)moves.push_back(m);
    }
    assert(moves.size()==(all?54:38));
    // Store all shortest suffix costs at fixed center and cut.
    map<State,vector<Cut>> rev;
    vector<pair<State,U>> q;
    for(auto s:start)q.push_back({s,4095});
    set<pair<State,U>> roots(q.begin(),q.end());
    if(all) for(size_t i=0;i<q.size();i++)for(auto& m:rot){
        auto [s,w]=q[i];
        pair<State,U> k={m(s),canon(m.w(w))};
        if(roots.insert(k).second)q.push_back(k);
    }
    assert(q.size()==(all?18:6));
    for(auto [s,w]:q)rev[s].push_back({w,0});
    for(int d=1;d<=maxb;d++){
        map<State,vector<U>> add;
        for(const auto& [s,cuts]:rev)for(const auto& m:moves){
            auto& a=add[m(s)];
            for(auto [w,k]:cuts)if(k==d-1)a.push_back(canon(m.w(w)));
        }
        for(auto& [s,v]:add){
            auto& a=rev[s];
            sort(v.begin(),v.end());
            v.erase(unique(v.begin(),v.end()),v.end());
            size_t i=0,n=a.size();
            for(U w:v){
                while(i<n&&a[i].first<w)++i;
                if(i==n||a[i].first!=w)a.push_back({w,d});
            }
            sort(a.begin(),a.end());
        }
        size_t n=0;
        for(auto& [s,v]:rev)n+=v.size();
        cout<<"backward "<<d<<" rows "<<rev.size()<<" pairs "<<n<<endl;
    }
    if(extra){
        start.clear();
        for(U t=0;t<128;t++)if(__builtin_popcount(t)==4)start.push_back({0xff0000,255,t<<16,0});
        assert(start.size()==35);
    }
    for(size_t i=0;i<start.size();i++){
        int label=extra?int(start[i].x>>16):code[i];
        vector<uint8_t> cost(1<<23,255);
        const Move* path[3];
        auto walk=[&](auto&& self,State s,int d)->void{
            if(auto it=rev.find(s);it!=rev.end()){
                for(auto [w,k]:it->second){
                    for(int j=d;j>0;j--) w=path[j-1]->back(w);
                    auto& a=cost[canon(w)];
                    if(k+d<a)a=k+d;
                }
            }
            if(d<3) for(auto& m:moves){
                path[d]=&m;
                self(self,m(s),d+1);
            }
        };
        walk(walk,start[i],0);
        int hist[8]{};
        for(int k:cost)if(k!=255)hist[k]++;
        cout<<argv[1]<<' '<<label;
        int n=0;
        for(int j=0;j<=3+maxb;j++){n+=hist[j];cout<<" "<<n;}
        cout<<endl;
        ofstream out(string(argv[2])+to_string(label),ios::binary);
        out.write((char*)cost.data(),cost.size());assert(out);
    }
}
