// Check labels by expanding the symmetry orbits in full. Use all 81
// physical moves on one representative, relying only on conjugation.
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <set>
#include <vector>
#ifdef NDEBUG
#error Assertions required
#endif
using namespace std;
using Point=array<int,3>;
using U=unsigned;
using T=uint64_t;
struct State{
    array<int,24> color;
    U bit;
    T key()const{
        // Break both color ties by first occurrence.
        int first[2]={-1,-1};
        T k=bit;
        for(int j:color){
            int& v=first[j/2];
            if(v<0)v=j%2;
            k=k*4+(v^j);
        }
        return k;
    }
};
struct Action{
    array<int,24> to;
    U sign,cost;
    State operator()(State s)const{
        State x;
        x.bit=s.bit^sign;
        for(int i=0;i<24;i++)x.color[to[i]]=s.color[i];
        return x;
    }
};
vector<Point> centers,wings;
template<class F> Action action(F f,U cost){
    Action a{};a.cost=cost;
    for(int i=0;i<24;i++){
        auto x=find(centers.begin(),centers.end(),f(centers[i]));
        assert(x!=centers.end());
        a.to[i]=x-centers.begin();
        for(int j=0;j<i;j++)a.sign^=f(wings[j])>f(wings[i]);
    }
    return a;
}
vector<Action> moves,group;
void init(){
    for(int n:{131,231,232,132,102,202,201,101,123,223,213,113,220,120,110,210,322,321,311,312,21,22,12,11})
        centers.push_back({n/100,n/10%10,n%10});
    for(int i=0;i<64;i++){
        Point v{i/16,i/4%4,i%4};
        if(count(v.begin(),v.end(),0)+count(v.begin(),v.end(),3)==2)wings.push_back(v);
    }
    Point p{0,1,2};
    do{
        for(int j=0;j<8;j++){
            auto a=action([&](Point v){
                Point w;
                for(int i=0;i<3;i++)w[i]=(j>>i&1)?3-v[p[i]]:v[p[i]];
                return w;
            },0);
            assert(!a.sign);group.push_back(a);
        }
    }while(next_permutation(p.begin(),p.end()));
    for(int a=0;a<3;a++)for(int l=0;l<4;l++)for(int h=l;h<4&&h-l<3;h++)for(int t=1;t<4;t++)
        moves.push_back(action([&](Point v){
            int b=(a+1)%3,c=(a+2)%3;
            if(l<=v[a]&&v[a]<=h)for(int i=0;i<t;i++){
                swap(v[b],v[c]);
                v[b]=3-v[b];
            }
            return v;
        },1+(t==2)));
    assert(group.size()==48&&moves.size()==81);
}
struct Entry{State s;int inner,d;};
vector<Entry> rows;
constexpr U N=1<<24;
int id[N];
T keys[N];
U occupied;
int lookup(T k,int put=-1){
    assert(k);
    U i=((k^(k>>23))*0xd6e8feb86659fd93ULL)>>40;
    while(keys[i]&&keys[i]!=k)i=(i+1)&(N-1);
    if(!keys[i]){
        if(put<0)return -1;
        assert(++occupied<N*9ULL/10);
        keys[i]=k;id[i]=put;
    }
    assert(put<0||id[i]==put);
    return id[i];
}
State make(U a,U b,U c,U bit){
    assert((a|b|c)<(1u<<24)&&popcount(a)==8&&popcount(b)==8&&popcount(c)==4);
    assert((a&b)==0&&(c&~a)==0&&bit<2);
    State v{};v.bit=bit;
    for(int i=0;i<24;i++)v.color[i]=a>>i&1 ? (c>>i&1) : 2+(b>>i&1);
    return v;
}
int main(){
    init();
    U a,b,c,bit;
    int inner,d;
    while(cin>>a>>b>>c>>bit>>inner>>d){
        assert((inner==0||inner==1)&&0<=d&&d<=13);
        auto s=make(a,b,c,bit);
        for(auto& g:group)lookup(g(s).key(),rows.size());
        rows.push_back({s,inner,d});
    }
    assert(cin.eof()&&rows.size()==184217);
    set<T> roots;
    for(U j:{15,51,60,90,102,105})for(auto& g:group){
        auto k=g(make(0xff0000,255,j<<16,0)).key();
        roots.insert(k);
        int m=lookup(k);assert(m>=0&&rows[m].inner&&rows[m].d==0);
    }
    assert(roots.size()==18);
    int hist[14]{},one=0;
    for(auto& v:rows){
        ++hist[v.d];one+=v.inner;
        bool good=roots.count(v.s.key());
        assert(good==(v.d==0));
        for(auto& m:moves){
            int j=lookup(m(v.s).key());
            if(m.cost==2||v.inner)assert(j>=0);
            if(m.cost==2&&v.inner)assert(rows[j].inner);
            if(!v.d)assert(rows[j].inner);
            if(j>=0&&rows[j].d+m.cost<=unsigned(v.d))good=true;
        }
        assert(good);
    }
    cout<<"orbits "<<rows.size()<<" raw "<<occupied<<" inner "<<one<<endl;
    for(int k=0;k<=13;k++)cout<<k<<" "<<hist[k]<<endl;
}
