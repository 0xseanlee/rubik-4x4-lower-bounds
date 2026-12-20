// Independent distance computation by sweeping the product by distance.
// A relaxation to d+2 remains tentative until the d+1 sweep completes.
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#ifdef NDEBUG
#error Assertions required
#endif
using namespace std;
constexpr int C=5040,E=5632,M=31;
using Row=array<int,M>;
Row centers[C],edges[E];
int main(){
    int c,e,m;
    cin>>c>>e>>m;
    assert(c==C&&e==E&&m==M);
    int price[M],use[M][3];
    for(int i=0;i<M;i++){
        cin>>price[i]>>use[i][0]>>use[i][1]>>use[i][2];
        assert(price[i]==1+(i<27));
    }
    for(auto& row:centers)for(int& v:row){cin>>v;assert(0<=v&&v<C);}
    for(auto& row:edges)for(int& v:row){cin>>v;assert(-1<=v&&v<E);}
    assert(cin);
    for(int k=0;k<3;k++){
        vector<int> moves;
        for(int i=0;i<M;i++)if(use[i][k])moves.push_back(i);
        vector<uint8_t> dist(C*E,255);
        dist[0]=0;
        int seen=0;
        for(int d=0;d<32&&seen<C*E;d++){
            int n=0;
            for(int a=0;a<E;a++){
                int base[M];
                for(int j:moves)base[j]=C*edges[a][j];
                for(int b=0;b<C;b++)if(dist[C*a+b]==d){
                    ++n;
                    for(int j:moves)if(base[j]>=0){
                        auto& v=dist[base[j]+centers[b][j]];
                        if(v>d+price[j])v=d+price[j];
                    }
                }
            }
            cout<<"bsw"[k]<<' '<<d<<' '<<n<<endl;
            seen+=n;
        }
        assert(seen==C*E);
        cout<<"bsw"[k]<<" total "<<seen<<endl;
    }
}
