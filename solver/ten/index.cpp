// Enumerate dense class representatives via nested set stabilizers.
// Read the 48 geometric symmetries, and sorted requested depth-ten IDs.
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>
#include <immintrin.h>
#ifdef NDEBUG
#error Assertions required
#endif
using namespace std;
using U=uint32_t;
using T=uint64_t;
constexpr U mask=0xffffff;
struct Sym {
    U tab[3][256]{};
    void read(){
        U seen=0;
        for(int i=0;i<24;i++){
            U j;cin>>j;assert(cin&&j<24);
            tab[i/8][1<<(i%8)]=1u<<j;
            seen|=1<<j;
        }
        assert(seen==mask);
        for(auto& row:tab)for(int i=1;i<256;i++)row[i]=row[i&(i-1)]|row[i&-i];
    }
    U operator()(U x)const{return tab[0][x&255]|tab[1][(x>>8)&255]|tab[2][x>>16];}
} g[48];
int main(int argc,char**argv){
    assert(argc==3);
    for(auto& s:g)s.read();
    ifstream input(argv[1],ios::binary);
    ofstream out(argv[2],ios::binary);
    vector<T> want(2113678);
    input.read((char*)want.data(),want.size()*8);
    assert(input&&input.peek()==EOF);
    for(size_t i=1;i<want.size();i++)assert(want[i]>want[i-1]);
    vector<U> rows,cols;
    for(U i=0;i<32768;i++)if(popcount(i)==8)rows.push_back(i);
    for(U i=0;i<128;i++)if(popcount(i)==4)cols.push_back(i);
    assert(rows.size()==6435&&cols.size()==35);
    size_t pos=0;
    T id=0,weight=0,all=0,blocks=0;
    for(U a=255;a<=mask;a++)if(popcount(a)==8){
        const Sym* A[48];
        int n=0;
        for(auto& s:g){
            U d=s(a);
            if(d<a){n=0;break;}
            if(d==a)A[n++]=&s;
        }
        if(!n)continue;
        blocks++;
        auto emit=[&](U b,U c,int stabilizer){
            assert(stabilizer&&48%stabilizer==0);
            while(pos<want.size()&&want[pos]<id+2){
                assert(want[pos]>=id);
                U record[]={a,b,c,U(want[pos]&1)};
                out.write((char*)record,sizeof(record));
                weight+=48/stabilizer;
                pos++;
            }
            id+=2;all+=96/stabilizer;
        };
        if(n==1){
            while(pos<want.size()&&want[pos]<id+450450){
                U k=(want[pos]-id)/2;
                U record[]={a,_pdep_u32(rows[k/35],mask^a),_pdep_u32(cols[k%35],a),U(want[pos]&1)};
                out.write((char*)record,sizeof(record));
                pos++;weight+=48;
            }
            id+=450450;all+=450450ULL*48;
            continue;
        }
        for(U row:rows){
            U b=_pdep_u32(row,mask^a);
            const Sym* B[48];
            int m=0;
            for(int i=0;i<n;i++){
                U d=(*A[i])(b);d=min(d,d^a^mask);
                if(d<b){m=0;break;}
                if(d==b)B[m++]=A[i];
            }
            if(!m)continue;
            for(U col:cols){
                U c=_pdep_u32(col,a);
                int l=0;
                for(int j=0;j<m;j++){
                    U d=(*B[j])(c);d=min(d,d^a);
                    if(d<c){l=0;break;}
                    l+=d==c;
                }
                if(l)emit(b,c,l);
            }
        }
    }
    out.close();assert(out);
    cout<<"blocks "<<blocks<<" orbits "<<id<<" population "<<all<<endl;
    cout<<"listed "<<pos<<" population "<<weight<<endl;
    assert(blocks==15582&&id==6902491710ULL&&all==331292911950ULL);
    assert(pos==want.size()&&weight==101439672);
}
