// Exact counts of alternating axis words in every anchored corner fiber.
// Compile with g++ -std=c++17 -O3. No external libraries.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
#ifdef NDEBUG
#error This checker requires assertions
#endif
using namespace std;

constexpr int N = 3674160;  // 7! * 3^6
using Perm = array<uint8_t,24>; // 3*(4*x+2*y+z) + normal axis, pullback
using Counts = array<array<unsigned,4>,3>; // [cost - 1][power]

// On each axis, normalize so the layer at coordinate 0 never turns.
// BFS on (Z/4)^3, encoded as three base-four digits (positive outer least significant).
Counts kernel(bool block) {
    int distance[64];
    fill_n(distance,64,-1);
    distance[0] = 0;
    vector<int> queue{0};
    for (size_t i=0; i<queue.size(); ++i) {
        int x = queue[i];
        for (int l=0; l<4; ++l) for (int h=l; h<4; ++h) {
            if ((!block && h!=l) || (l==0 && h==3)) continue;
            for (int t=1; t<=3; ++t) {
                int y=0;
                for (int j=1; j<=3; ++j) {
                    int delta = t*((l<=j && j<=h) - (l==0));
                    y = 4*y + ((x/(1<<(2*(3-j))) + delta + 4)%4);
                }
                if (distance[y] < 0) {
                    distance[y] = distance[x]+1;
                    queue.push_back(y);
                }
            }
        }
    }
    Counts k{};
    for (int x=1; x<64; ++x) {
        assert(1<=distance[x] && distance[x]<=3);
        ++k[distance[x]-1][x%4];
    }
    for (auto row:k) {
        assert(row[1]==row[3]);
        for (int r=0; r<4; ++r) cout << (r ? " " : "") << row[r];
        cout << '\n';
    }
    return k;
}

// Geometric positive quarter turn. Number the coordinate axes 0,1,2.
Perm move_on_corners(int a) {
    Perm p{};
    int u=(a+1)%3, v=(a+2)%3;
    for (int i=0; i<24; ++i) {
        int j=i/3, b=i%3;
        int x[3]={j/4,j/2%2,j%2};
        if (x[a]) {
            swap(x[u],x[v]);
            x[u]=1-x[u];
            if (b!=a) b=3-a-b;
        }
        p[3*(4*x[0]+2*x[1]+x[2])+b]=i;
    }
    return p;
}

int index_of(const Perm& p) {
    int r=0;
    assert(p[0]==0 && p[1]==1 && p[2]==2);
    for (int i=3; i<24; i+=3) {
        int digit=0;
        for (int j=i+3; j<24; j+=3) digit += p[j]/3 < p[i]/3;
        r=r*(8-i/3)+digit;
    }
    for (int i=3; i<21; i+=3) r=3*r+p[i]%3;
    assert(0<=r && r<N);
    return r;
}

using Cycle = array<int,4>;
vector<Cycle> cycles[3];
void corners() {
    vector<Perm> seen(N);
    vector<int> queue{0};
    for (int i=0; i<24; ++i) seen[0][i]=i;
    for (size_t k=0; k<queue.size(); ++k) {
        int i=queue[k];
        for (int a=0; a<3; ++a) {
            const Perm g=move_on_corners(a);
            Perm p=seen[i];
            Cycle c{};
            for (int j=0; j<4; ++j) {
                int r=index_of(p);
                c[j]=r;
                if (seen[r][1]==0) {
                    seen[r]=p;
                    queue.push_back(r);
                }
                assert(seen[r]==p);
                Perm old=p;
                for (int t=0; t<24; ++t) p[t]=old[g[t]];
            }
            assert(p==seen[i]);
            if (*min_element(c.begin(),c.end())==i) cycles[a].push_back(c);
        }
    }
    assert(queue.size()==N);
    for (auto& list:cycles) {
        vector<int> visits(N);
        for (auto c:list) for (auto r:c) assert(++visits[r]==1);
        assert(list.size()==N/4);
    }
}

// A linear combination sums at most 3*63 normalized inputs, so the
// pre-carry sum of a limb including carry-in fits in uint64_t.
constexpr uint64_t B=uint64_t(1)<<56;
struct Num {
    uint64_t x[3]{};
    void add(const Num& y, unsigned scale=1) {
        for (int i=0;i<3;++i) x[i]+=scale*y.x[i];
    }
    void carry() {
        for (int i=0;i<2;++i) { x[i+1]+=x[i]/B; x[i]%=B; }
        assert(x[2]<B);
    }
    bool operator<(const Num& y) const {
        for (int i=2;i>=0;--i) if (x[i]!=y.x[i]) return x[i]<y.x[i];
        return false;
    }
    string str() const {
        string s;
        Num v=*this;
        do {
            uint64_t rem=0;
            for (int i=2;i>=0;--i) {
                uint64_t t=rem*B+v.x[i];
                v.x[i]=t/10;
                rem=t%10;
            }
            s.push_back('0'+rem);
        } while (Num{}<v);
        return string(s.rbegin(),s.rend());
    }
};

Num fiber_size() {
    // (24!)^2 / (4!)^6 = product(5..24)^2 / 24^4.
    // Cancel 24^2 in each copy by omitting factors 24, 6 and 8
    // and multiplying by 2 (6*8=2*24).
    Num f{{1}};
    for (int i=0; i<2; ++i) for (int j=5; j<=24; ++j) {
        int m = j==24 || j==6 ? 1 : j==8 ? 2 : j;
        Num t{};
        t.add(f,m);
        t.carry();
        f=t;
    }
    return f;
}

void census(bool block) {
    int depth=block ? 29 : 32;
    cout << (block ? "BTM " : "SSTM ") << depth << endl;
    Counts k=kernel(block);
    Num f=fiber_size();
    cout << "fiber " << f.str() << endl;
    // F[d][a] excludes last axis a. G[a] counts words actually ending on a.
    // Overwrite F[d-3][a] in place per disjoint cycle after reading all inputs.
    vector<Num> F[3][3];
    for (auto& layer:F) for (auto& col:layer) col.resize(N);
    for (auto& col:F[0]) col[0]=Num{{1}};
    for (int d=1; d<=depth; ++d) {
        auto& G=F[d%3];
        for (int a=0; a<3; ++a) for (const auto& c:cycles[a]) {
            Num out[4]{};
            for (int l=1;l<=min(d,3);++l) {
                const auto& prev=F[(d-l)%3][a];
                for (int i=0;i<4;++i) for (int r=0;r<4;++r)
                    out[i].add(prev[c[(i+4-r)%4]],k[l-1][r]);
            }
            for (int i=0;i<4;++i) G[a][c[i]]=out[i];
        }
        Num total{}, deficit{}, least=f;
        int deficient=0, arg=-1;
        for (int i=0; i<N; ++i) {
            Num all{{uint64_t(i==0)}};
            for (int a=0;a<3;++a) all.add(G[a][i]);
            // Unsigned limbwise subtraction before carrying is exact here.
            for (int a=0;a<3;++a) {
                auto& t=G[a][i];
                for (int j=0;j<3;++j) t.x[j]=all.x[j]-t.x[j];
                t.carry();
            }
            all.carry();
            total.add(all);
            total.carry();
            if (i==123080) cout << "d " << d << " target " << all.str();
            if (d==depth && all<f) {
                ++deficient;
                if (all<least) { least=all; arg=i; }
                Num delta{};
                uint64_t borrow=0;
                for (int j=0;j<3;++j) {
                    uint64_t t=B+f.x[j]-all.x[j]-borrow;
                    delta.x[j]=t%B;
                    borrow=1-t/B;
                }
                assert(!borrow);
                deficit.add(delta);
                deficit.carry();
            }
        }
        cout << " total " << total.str() << endl;
        if (d==depth) {
            cout << "minimum " << least.str() << " at " << arg
                 << "\ndeficient " << deficient << "\nmissing " << deficit.str() << endl;
            assert(deficient>0);
        }
    }
}
#ifndef CENSUS_LIBRARY
int main() {
    corners();
    census(false);
    census(true);
}
#endif
