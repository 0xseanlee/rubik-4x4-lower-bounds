// Remove a cut if no bijection from it to its complement can survive
// even the simultaneous exchanges of two pairs. No parity filtering.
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
using U=unsigned;
constexpr U N=1<<23;
U canon(U x){return x<N?x:x^0xffffff;}
using Domain=array<unsigned short,12>;
vector<unsigned char> absent(N);
struct Test {
    U h,x[12],y[12];
    // For fixed source rows i,j and column a, bit b is allowed iff
    // the double exchange (i,a), (j,b) stays in the residual.
    unsigned short compatible[12][12][12];
    bool extend(U todo,const Domain& d)const{
        U i=12;
        int n=13;
        for(U m=todo;m;m&=m-1){
            auto k=countr_zero(m);
            int v=popcount(d[k]);
            if(v<n)n=v,i=k;
        }
        assert(i<12&&n);
        todo^=1u<<i;
        if(!todo)return true;
        for(U m=d[i];m;m&=m-1){
            U a=countr_zero(m);
            Domain next=d;
            U r=todo;
            for(;r;r&=r-1){
                U j=countr_zero(r);
                if(!(next[j]&=compatible[i][j][a]))break;
            }
            if(!r&&extend(todo,next))return true;
        }
        return false;
    }
    bool possible(U s){
        h=s;
        int a=0,b=0;
        for(U t=1;t<1<<24;t<<=1){
            if(s&t)x[a++]=t;
            else y[b++]=t;
        }
        assert(a==12&&b==12);
        Domain d;d.fill(4095);
        for(int i=0;i<12;i++)for(int j=0;j<i;j++){
            U r=h^x[i]^x[j];
            auto& c=compatible[i][j];
            fill(c,c+12,0);
            U mask=0;
            for(int k=0;k<12;k++)for(int l=0;l<k;l++)
                if(absent[canon(r^y[k]^y[l])]){
                    c[k]|=1<<l;
                    c[l]|=1<<k;
                    mask|=(1<<k)|(1<<l);
                }
            if(!(d[i]&=mask)||!(d[j]&=mask))return false;
            copy(c,c+12,compatible[j][i]);
        }
        return extend(4095,d);
    }
};
int main(int argc,char** argv){
    assert(argc>=2);
    for(int t=1;t<argc;t++){
        ifstream f(argv[t],ios::binary);
        vector<unsigned char> data(N);
        f.read((char*)data.data(),N);assert(f&&f.peek()==EOF);
        vector<U> live;
        for(U i=0;i<N;i++){
            absent[i]=popcount(i)==12&&data[i]>8;
            if(absent[i])live.push_back(i);
        }
        cout<<"residual "<<live.size()<<flush;
        Test test;
        while(live.size()>=1024){
            vector<U> next;
            for(U h:live){
                if(test.possible(h))next.push_back(h);
                else absent[h]=0;
            }
            cout<<" "<<next.size()<<flush;
            if(next.size()==live.size())break;
            live.swap(next);
        }
        cout<<endl;assert(live.size()<1024);
    }
}
