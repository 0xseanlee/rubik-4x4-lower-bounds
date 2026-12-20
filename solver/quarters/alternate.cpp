// Verify the one-quarter entrance layers with packed colored positions.
// Build all cubie permutations directly, without reading any table.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <map>
#include <set>
#include <unordered_set>
#include <vector>
#ifdef NDEBUG
#error Assertions required
#endif
using namespace std;
using Point=array<int,3>;
using Coord=array<int,24>;
using U=uint64_t;
struct Key {U c; unsigned w; bool operator==(const Key&)const=default;};
struct Hash {size_t operator()(Key x)const{
    return (x.c*0x4bf2655932345971ull)^(x.w*0x83b56d12ae9f3465ull);
}};
struct Step {
    Coord c,w;
    unsigned bit;
    Key operator()(Key x)const{
        U colors=0;
        unsigned mask=(x.w&(1<<24))^bit;
        // Read the first distinguished color and the first undistinguished
        // pair as colors 0 and 2, respectively.
        int sign[]={-1,-1};
        for(int j=0;j<24;j++){
            int f=(x.c>>(2*c[j]))&3;
            int& first=sign[f/2];
            if(first<0)first=f&1;
            colors|=U(f^first)<<(2*j);
            mask|=((x.w>>w[j])&1)<<j;
        }
        if(mask&1)mask^=0xffffff;
        return {colors,mask};
    }
};
int main(){
    vector<Point> L[4];
    for(int j=0;j<64;j++){
        Point v{};
        int n=0;
        for(int a=0;a<3;a++){
            v[a]=2*((j>>(2*a))&3)-3;
            n+=abs(v[a])==3;
        }
        L[n].push_back(v);
    }
    auto action=[&](int layer,int a,int l,int r,int t){
        Coord p;
        for(int i=0;i<24;i++){
            Point v=L[layer][i];
            if(l<=v[a] && v[a]<=r){
                int b=(a+1)%3,c=(a+2)%3;
                for(int u=0;u<t;u++){
                    swap(v[b],v[c]);
                    v[c]=-v[c];
                }
            }
            p[i]=find(L[layer].begin(),L[layer].end(),v)-L[layer].begin();
            assert(p[i]<24);
        }
        return p;
    };
    vector<Step> half[3],quarter[3],stage;
    for(int a=0;a<3;a++)for(int l=-3;l<=3;l+=2)for(int r=l;r<=3;r+=2)
    for(int t:{1,2,3})if(r-l<6){
        Step z={action(1,a,l,r,t),action(2,a,l,r,t),0};
        for(int i=0;i<24;i++)for(int j=0;j<i;j++)
            if(z.w[i]<z.w[j])z.bit^=1<<24;
        bool face=l==r && abs(l)==3;
        if(t==2 || (face && a))stage.push_back(z);
        for(int k:{0,1,2})if(k==0 || (k==1&&(face||(r-l==2 && (l==-3||r==3)))) || (k==2&&l==r))
            (t==2?half[k]:quarter[k]).push_back(z);
    }
    set<int> low{0};
    vector<int> todo{0};
    for(size_t i=0;i<todo.size();i++)for(auto& m:stage){
        int y=m.w[todo[i]];
        if(low.insert(y).second)todo.push_back(y);
    }
    assert(low.size()==12);
    Key solved{};
    for(int j=0;j<24;j++){
        auto [x,y,z]=L[1][j];
        solved.c|=U(abs(x)==3 ? x>0 : 2+(abs(y)==3))<<(2*j);
        if(!low.count(j))solved.w|=1<<j;
    }
    vector<Key> seeds{solved};
    for(size_t i=0;i<seeds.size();i++)for(auto& m:stage){
        Key x=m(seeds[i]);
        assert(x.w==solved.w);
        if(find(seeds.begin(),seeds.end(),x)==seeds.end())seeds.push_back(x);
    }
    assert(seeds.size()==6);
    for(int k:{0,1,2}){
        vector<Key> states;
        unordered_set<Key,Hash> used;
        auto visit=[&](Key y){if(used.insert(y).second)states.push_back(y);};
#ifdef LITERAL
        // Track the wing sign only. A zero cut field stays zero.
        for(auto& x:seeds){x.w=0;used.insert(x);}
#endif
        for(auto& m:quarter[k])for(auto x:seeds)visit(m(x));
        size_t a=0;
        for(int d=1;a<states.size();d++){
            size_t b=states.size();
            cout<<k<<" "<<d<<" "<<b-a<<" total "<<used.size()<<endl;
            for(;a<b;a++)for(auto& h:half[k])visit(h(states[a]));
        }
    }
}
