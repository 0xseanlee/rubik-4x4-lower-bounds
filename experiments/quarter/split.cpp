// Full-space q-s parity check. Reuse the local-frame corner graph and integer arithmetic.
#define CORNER_CHECKER_LIBRARY
#include "../independent/meet.cpp"

struct Quarter {
    int w[5][4]{};
    Quarter() {
        // Subtract any common exponent, then use the cyclic distance per layer.
        int len[4]{0,1,2,1};
        for(int i=1;i<64;++i) {
            int a=i%4,b=i/4%4,c=i/16,d=8;
            for(int t=0;t<4;t++)
                d=min(d,len[t]+len[(a+t)%4]+len[(b+t)%4]+len[(c+t)%4]);
            assert(1<=d && d<=4 && d%2==(a+b+c)%2);
            w[d][a]++;
        }
        for(int i=1;i<=4;++i) assert(w[i][1]==w[i][3]);
    }
    Word step(const Table& tab,int a,const Cycle& orb,int i,int k) const {
        Word z=0;
        for(int j=0;j<4;j++) z+=w[k][j]*tab[orb[(i+j)%4]][a];
        return z;
    }
};
using Four=array<Table,4>;

Four layers(int start,int depth,const Quarter& q,bool tail) {
    Four row;
    for(auto& t:row) t.resize(N);
    row[0][start]={1,1,1};
    Table out(N);
    for(int d=1;d<=depth;d++) {
        for(int a=0;a<3;a++) for(const Cycle& orb:cycles[a]) for(int i=0;i<4;i++) {
            Word x=0;
            for(int k=1;k<=min(d,4);k++) x+=q.step(row[(d-k)%4],a,orb,i,k);
            out[orb[i]][a]=x;
        }
        for(auto& r:out) {
            auto [x,y,z]=r;
            r={y+z,z+x,x+y};
        }
        if(tail && d%2==0) for(auto& x:out[start]) ++x;
        out.swap(row[d%4]);
    }
    return row;
}

int main() {
    for(int a=0;a<3;a++) makeCycles(a);
    Quarter q;
    Layout p{0,1,3,5,2,4,6,7}, t{0,2,2,2,1,1,1,0};
    assert(decode(orientation(t))==t);
    int target=permutation(p)*twists+orientation(t);
    auto l=layers(0,17,q,false), r=layers(target,18,q,true);
    Total z;
    auto small=r[16%4][0];
    z.add((small[0]+small[1]+small[2])/2,1);
    for(int k=1;k<=4;k++) for(int d=18-k;d<=17;d++) {
        auto& v=l[d%4];
        auto& u=r[(36-d-k)%4];
        for(int a=0;a<3;a++) for(const Cycle& orb:cycles[a]) for(int i=0;i<4;i++)
            z.add(v[orb[i]][a],q.step(u,a,orb,i,k));
    }
    cout<<"q-s 36 even 123080 "<<z.str()<<'\n';
}
