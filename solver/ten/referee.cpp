// Independently decode the IDs with Kuznetsov's external MIT-licensed index
// and replay the emitted words using integer 3D center coordinates.
#define main unused_full_orbit_index_main
#include "full_orbit_index.cpp"
#undef main
#include <cassert>
#include <fstream>
#include <map>
#ifdef NDEBUG
#error Keep assertions enabled
#endif
using namespace std;
using Point=array<int,3>;
using U=uint32_t;
using T=uint64_t;
using State=array<U,4>;
Point act(Point v,int m){
    int a=array{1,0,2}.at(m/18),b=(a+1)%3,c=(a+2)%3;
    int w=array{8,4,2,1,12,6}.at(m/3%6);
    if(w&(1<<v[a]))for(int j=0;j<1+m%3;j++){
        int y=v[b];v[b]=v[c];v[c]=3-y;
    }
    return v;
}
template<class V>V readOne(istream& f){V x;f.read((char*)&x,sizeof(x));assert(f);return x;}
int main(int argc,char**argv){
    assert(argc==4);
    auto group=enumerate_symmetries();
    vector<ChunkTransform> action;
    for(auto& s:group)action.emplace_back(s);
    AOrbitIndex first(group,action);
    DenseFullOrbitIndex index(action,first);
    assert(index.total_orbits==6902491710ULL);
    vector<Point> C,W;
    for(int n:{131,231,232,132,102,202,201,101,123,223,213,113,220,120,110,210,322,321,311,312,21,22,12,11})
        C.push_back({n/100,n/10%10,n%10});
    for(int i=0;i<64;i++){
        Point v{i/16,i/4%4,i%4};
        if(count(v.begin(),v.end(),0)+count(v.begin(),v.end(),3)==2)W.push_back(v);
    }
    int src[54][24],flip[54]{};
    for(int m=0;m<54;m++){
        for(int i=0;i<24;i++){
            Point out=act(C[i],m);
            int j=find(C.begin(),C.end(),out)-C.begin();
            assert(j<24);src[m][j]=i;
            for(int k=0;k<i;k++)if(act(W[k],m)>act(W[i],m))flip[m]^=1;
        }
    }
    ifstream ids(argv[1],ios::binary),states(argv[2],ios::binary),paths(argv[3],ios::binary);
    map<int,int> hist;
    for(int row=0;row<2113678;row++){
        auto id=readOne<T>(ids);
        auto s=readOne<State>(states);
        auto v=index.representative(id);
        assert((s==State{v.a,v.b,v.c,v.parity}));
        auto word=readOne<T>(paths);
        array<unsigned char,24> colors{};
        for(int j=0;j<24;j++)colors[j]=s[0]>>j&1 ? (s[2]>>j&1) : 2+(s[1]>>j&1);
        int bit=s[3],price=0;
        for(int step=0;step<10;step++){
            int m=int(word&63)-1;assert(m>=0&&m<54);
            word>>=6;
            auto prev=colors;
            for(int i=0;i<24;i++)colors[i]=prev[src[m][i]];
            bit^=flip[m];
            price+=1+(m%3==1);
        }
        assert(!word&&!bit&&price<=16);
        hist[price]++;
        int groups=0;
        for(int i=0;i<24;i+=8){
            if(colors[i]>=2){
                for(int j=i;j<i+8;j++)assert(colors[j]==colors[i]);
            }else{
                U mask=0;
                for(int j=i;j<i+8;j++){
                    assert(colors[j]<2);
                    mask|=colors[j]<<(j-i);
                }
                U a=min(mask,255^mask);
                assert(a==15||a==51||a==60||a==90||a==102||a==105);
                groups++;
            }
        }
        assert(groups==1);
    }
    for(auto f:{&ids,&states,&paths})assert(f->peek()==EOF);
    for(auto [d,n]:hist)cout<<"price "<<d<<" rows "<<n<<endl;
}
