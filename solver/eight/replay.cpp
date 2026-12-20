// Replay every word from its actual cut. Do not normalize until the end.
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>
#ifdef NDEBUG
#error Keep assertions enabled
#endif
using namespace std;
using U=uint32_t;
using Quad=array<U,4>;
struct Move {
    int src[2][24];
    U sign=0;
    void read(){
        for(int k=0;k<2;k++)for(int i=0;i<24;i++){
            auto& v=src[k][i];
            cin>>v;assert(cin&&0<=v&&v<24);
            for(int j=0;j<i;j++){
                assert(v!=src[k][j]);
                if(k&&v<src[k][j])sign^=1;
            }
        }
    }
    U play(U x,int k)const{
        U y=0;
        for(int i=0;i<24;i++)y|=((x>>src[k][i])&1)<<i;
        return y;
    }
} moves[36];
int main(int argc,char**argv){
    assert(argc==3);
    U root[6];
    for(U& x:root)cin>>x;
    Quad goal[18];
    for(auto& g:goal)for(auto& x:g)cin>>x;
    for(auto& m:moves)m.read();
    int id=0;
    for(U x:root){
        vector<uint8_t> price(1<<23,255);
        ifstream f(string(argv[1])+to_string(id++),ios::binary);
        assert(f);
        while(f.peek()!=EOF){
            U w;uint64_t word;
            f.read((char*)&w,4);f.read((char*)&word,8);
            assert(f&&w<price.size()&&popcount(w)==12&&price[w]==255);
            U s=w,r=0xff0000,u=255,z=x,bit=0;
            int d=0;
            while(word){
                int i=int(word&63)-1;
                assert(0<=i&&i<36&&d<8);
                const auto& m=moves[i];
                s=m.play(s,1);r=m.play(r,0);u=m.play(u,0);z=m.play(z,0);
                bit^=m.sign;
                word>>=6;++d;
            }
            Quad endpt{r,min(u,u^r^0xffffff),min(z,z^r),min(s,s^0xffffff)};
            assert(!bit&&find(begin(goal),end(goal),endpt)!=end(goal));
            price[w]=d;
        }
        assert(f.eof());
        U code=(x>>16);
        ofstream out(string(argv[2])+to_string(code),ios::binary);
        out.write((const char*)price.data(),price.size());out.close();assert(out);
        cout<<"split "<<code;
        for(int d=0;d<=8;d++)cout<<" "<<count(price.begin(),price.end(),d);
        cout<<endl;
    }
}
