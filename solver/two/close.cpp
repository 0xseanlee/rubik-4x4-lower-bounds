// Two quarter turns interleaved with arbitrary half turns. Generate a
// compact list of orbits, mark the inner set and emit upper labels.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <map>
#include <set>
#include <vector>
#ifdef NDEBUG
#error Assertions required
#endif
using namespace std;
using U=uint32_t;
constexpr U full=(1<<24)-1;
using Key=array<U,4>;
struct Perm{
    U tab[3][256]{},sign=0;
    void read(bool move){
        if(move)cin>>sign;
        U mask=0;
        for(int i=0;i<24;i++){
            U j;cin>>j;assert(cin&&j<24);mask|=1u<<j;
            tab[i/8][1<<(i%8)]=1u<<j;
        }
        assert(mask==full);
        for(auto& row:tab)for(int j=1;j<256;j++)row[j]=row[j&(j-1)]|row[j&-j];
    }
    U image(U x)const{return tab[0][x&255]|tab[1][x>>8&255]|tab[2][x>>16];}
    Key operator()(Key s)const{
        U a=image(s[0]),b=image(s[1]),c=image(s[2]);
        return {a,min(b,b^full^a),min(c,c^a),sign^s[3]};
    }
} sym[48],turn[54];
map<U,vector<int>> toMin;
Key canon(Key s){
    auto& v=toMin[s[0]];
    if(v.empty()){
        U best=full;
        for(int i=0;i<48;i++){
            U a=sym[i].image(s[0]);
            if(a<best){best=a;v.clear();}
            if(a==best)v.push_back(i);
        }
    }
    Key best=s;
    for(int i:v)best=min(best,sym[i](s));
    return best;
}
int main(){
    for(auto& m:sym)m.read(false);
    for(auto& m:turn)m.read(true);
    vector<Key> keys;
    map<Key,unsigned> index;
    auto add=[&](Key s){
        auto k=canon(s);
        if(index.emplace(k,keys.size()).second)keys.push_back(k);
    };
    for(U i:{15,51,60,90,102,105})add({255,65280,i,0});
    unsigned boundary[3];
    for(int d=0;d<=2;d++){
        unsigned n=keys.size();
        if(d)for(unsigned i=0;i<n;i++)for(int j=0;j<54;j++)if(j%3!=1)add(turn[j](keys[i]));
        for(unsigned i=0;i<keys.size();i++)for(int j=1;j<54;j+=3)add(turn[j](keys[i]));
        boundary[d]=keys.size();
    }
    int n=keys.size();
    vector<int> cost(n,100);
    vector<vector<int>> q(32);
    for(unsigned j=0;j<boundary[0];j++){cost[j]=0;q[0].push_back(j);}
    for(int d=0;d<30;d++)for(int v:q[d])if(cost[v]==d){
        for(int j=0;j<54;j++){
            auto it=index.find(canon(turn[j](keys[v])));
            if(it==index.end())continue;
            int u=it->second,c=d+1+(j%3==1);
            if(c<cost[u]){
                cost[u]=c;
                q[c].push_back(u);
            }
        }
    }
    for(auto [k,v]:index){
        for(auto t:k)cout<<t<<' ';
        cout<<(v<boundary[1])<<" "<<cost[v]<<'\n';
        assert(cost[v]<=13);
    }
}
