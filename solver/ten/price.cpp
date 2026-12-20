// Reverse search directly over the raw first-stage centers and wing sign.
// For each published six-move prefix minimize Q price over four-move tails.
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#ifdef NDEBUG
#error Assertions required
#endif
using namespace std;
using U=uint32_t;
using T=uint64_t;
constexpr U M=0xffffff;
using State=array<U,4>;
T code(State s){
    return (T(s[0])<<25)|(T(s[1]|s[2])<<1)|s[3];
}
struct Turn{
    U tab[3][256]{},bit;
    void read(){
        cin>>bit;assert(bit<2);
        U seen=0;
        for(int j=0;j<24;j++){
            U k;cin>>k;assert(cin&&k<24);
            seen|=1<<k;tab[j/8][1<<(j%8)]=1<<k;
        }
        assert(seen==M);
        for(auto& row:tab)for(int i=1;i<256;i++)row[i]=row[i&(i-1)]|row[i&-i];
    }
    U image(U x)const{return tab[0][x&255]|tab[1][x>>8&255]|tab[2][x>>16];}
    State operator()(State s)const{
        U r=image(s[0]),b=image(s[1]),c=image(s[2]);
        return {r,min(b,b^r^M),min(c,c^r),bit^s[3]};
    }
} g[54];
constexpr U N=1<<22;
struct Cell{T key;U cost,d,path;};
Cell table[N];
U sizeN=0;
Cell& locate(State s){
    T k=code(s);assert(k);
    U i=(k*0x9e3779b97f4a7c15ULL)>>(64-22);
    while(table[i].key&&table[i].key!=k)i=(i+1)&(N-1);
    return table[i];
}
int inv(int m){return m+2-2*(m%3);}
void ball(){
    vector<State> layer;
    for(U i=0;i<3;i++)for(U j:{15,51,60,90,102,105}){
        State s{255u<<(8*i),i?255u:65280u,j<<(8*i),0};
        layer.push_back(s);
        locate(s)={code(s),0,0,0};sizeN++;
    }
    for(U d=1;d<=4;d++){
        vector<State> next;
        U n=0;
        for(auto s:layer){
            Cell base=locate(s);
            for(int m=0;m<54;m++){
                auto t=g[m](s);
                auto& hit=locate(t);
                U price=base.cost+1+(m%3==1);
                if(!hit.key){
                    if(d<4)next.push_back(t);
                    n++;++sizeN;assert(sizeN<N/2);
                }else if(hit.d<d||hit.cost<=price)continue;
                hit={code(t),price,d,(base.path<<6)|U(inv(m)+1)};
            }
        }
        layer.swap(next);
        cout<<"depth "<<d<<" raw "<<n<<endl;
    }
}
template<class V>V readN(istream& f){V x;f.read((char*)&x,sizeof(x));assert(f);return x;}
int main(int argc,char**argv){
    assert(argc==5);
    string line;
    for(int j=0;j<48;j++)getline(cin,line);
    for(auto& m:g)m.read();
    for(int i=0;i<54;i++){
        for(U k=1;k<=M;k<<=1){
            assert(g[inv(i)].image(g[i].image(k))==k);
            assert((g[i].image(g[i].image(k))==k)||(i%3!=1));
        }
        assert(g[i].bit==g[inv(i)].bit);
    }
    ball();
    ifstream ids(argv[1],ios::binary),reps(argv[2],ios::binary),f(argv[3],ios::binary);
    ofstream out(argv[4],ios::binary);
    const U n=2113678;
    vector<T> names(n);
    vector<State> states(n);
    vector<T> words(n);
    ids.read((char*)names.data(),n*8);
    reps.read((char*)states.data(),n*sizeof(State));
    assert(ids&&reps&&is_sorted(names.begin(),names.end()));
    assert(ids.peek()==EOF&&reps.peek()==EOF);
    char sig[8];f.read(sig,8);assert(string(sig,8)=="G4BT10C1"&&readN<T>(f)==n);
    T hist[21]{},prefix[21]{},total=0;
    for(U j=0;j<n;j++){
        T id=readN<T>(f);
        auto p=lower_bound(names.begin(),names.end(),id)-names.begin();
        assert(p<n&&names[p]==id&&!words[p]);
        auto tag=readN<uint8_t>(f),h=readN<uint8_t>(f);
        U left=readN<U>(f);assert(tag==1&&h>=1&&h<=32&&left<1024);
        U best=21;
        for(int e=0;e<h;e++){
            auto s=states[p];
            U price=0;
            T word=0;
            for(int k=0;k<6;k++){
                int m=f.get();assert(0<=m&&m<54);
                s=g[m](s);price+=1+(m%3==1);
                word|=T(m+1)<<(6*k);
            }
            auto t=locate(s);
            assert(t.key&&t.d==4);
            price+=t.cost;
            word|=T(t.path)<<36;
            if(price<best){best=price;words[p]=word;}
            total++;prefix[price]++;
        }
        hist[best]++;
    }
    assert(f.peek()==EOF&&total==31483144);
    for(T path:words)assert(path);
    out.write((char*)words.data(),n*8);out.close();assert(out);
    cout<<"prefixes "<<total<<endl;
    for(U j=10;j<=20;j++)cout<<j<<" "<<prefix[j]<<" "<<hist[j]<<endl;
}
