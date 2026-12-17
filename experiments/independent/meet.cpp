// Bidirectional verification of a corner fibre count.
// g++ -std=c++17 -O3 meet.cpp -o meet && ./meet
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
#ifdef NDEBUG
#error Arithmetic bounds require enabled assertions
#endif
using namespace std;
using Word = unsigned __int128;
constexpr int twists = 729, permutations = 5040, N = twists * permutations;
using Triplet = array<Word, 3>;
using Table = vector<Triplet>;
using Ring = array<Table, 3>;
using Layout = array<int, 8>;
using Cycle = array<int, 4>;
array<vector<Cycle>, 3> cycles;

// Local frame order xyz at odd Hamming weight, xzy at even.
// An orientation is the source-frame index pulled back to destination x.
int frameIndex(int corner, int axis) {
    return (axis == 0 || __builtin_parity(corner)) ? axis : 3 - axis;
}
int orientation(const Layout& twistsAt) {
    int t = 0;
    for (int i = 1; i <= 6; ++i) t = 3*t + twistsAt[i];
    return t;
}
Layout decode(int t) {
    Layout out{};
    for (int i=6; i>=1; --i, t/=3) {
        out[i] = t%3;
        out[7] = (out[7] + 3 - out[i])%3;
    }
    return out;
}
int permutation(const Layout& p) {
    // Mixed radix, digits count *earlier* larger labels.
    int rank = 0;
    for (int i=1; i<=7; ++i) {
        rank *= i;
        for (int j=1; j<i; ++j) rank += p[j] > p[i];
    }
    return rank;
}
void makeCycles(int a) {
    int b = (a+1)%3, c = (a+2)%3;
    auto mask = [](int d){return 4>>d;};
    Layout dest{}, shift{};
    for (int i=1; i<=7; ++i) {
        dest[i] = i;
        if (i & mask(a)) {
            // A positive turn takes b to c and c to -b.
            dest[i] = mask(a) + ((i & mask(b)) ? mask(c) : 0)
                              + ((i & mask(c)) ? 0 : mask(b));
            int src = a == 0 ? 0 : 3-a;
            shift[i] = frameIndex(i,src);
        }
    }
    int tp[twists], pp[permutations];
    for (int r=0; r<twists; ++r) {
        Layout t=decode(r), u{};
        for (int i=1; i<=7; ++i) u[dest[i]] = (t[i]+shift[i])%3;
        tp[r] = orientation(u);
        assert(decode(tp[r]) == u);
    }
    Layout p{0,1,2,3,4,5,6,7};
    do {
        Layout q{};
        for (int i=1; i<=7; ++i) q[dest[i]]=p[i];
        pp[permutation(p)]=permutation(q);
    } while (next_permutation(p.begin()+1, p.end()));

    vector<bool> seen(N);
    cycles[a].reserve(N / 4);
    for (int i=0; i<N; ++i) if (!seen[i]) {
        int v=i;
        Cycle orbit;
        for (int& w : orbit) {
            w=v;
            assert(!seen[v]);
            seen[v]=true;
            v = pp[v/twists]*twists + tp[v%twists];
        }
        assert(v==i);
        cycles[a].push_back(orbit);
    }
    assert(4 * cycles[a].size()==N);
}

// Validate corner graph against the 2x2 half-turn metric.
void testCorners() {
    vector<int> depth(N,100), prev;
    depth[0]=0;
    int expected[]{1,9,54,321,1847,9992,50136,227536,870072,1887748,623800,2644};
    int d=0;
    for (int m : expected) {
        assert(count(depth.begin(), depth.end(), d)==m);
        prev=depth;
        for (auto& axis : cycles) for (auto& orbit : axis) {
            int low = 100;
            for(int v:orbit) low=min(low,prev[v]);
            for(int v:orbit) depth[v] = min(depth[v],low+1);
        }
        ++d;
    }
    assert(*max_element(depth.begin(), depth.end())==11);
}

struct Kernel {
    // entries c=1,2,3 and q=0,1,2,3
    int w[4][4]{};
    explicit Kernel(bool block) {
        // Difference variables: neighbour layer powers differ by r_0,r_1,r_2.
        // A contiguous turn changes at most two differences, with opposite signs.
        array<int,64> cost;
        cost.fill(100); cost[0]=0;
        auto id=[](Layout d){ return 16*(d[0]&3) + 4*(d[1]&3) + (d[2]&3); };
        for (int c=1; c<=3; ++c) for (int i=0; i<64; ++i) if (cost[i]==c-1) {
            for (int s=0; s<4; ++s) for (int e=s+1; e<=4; ++e) {
                if (s==0 && e==4) continue;
                if (!block && e!=s+1) continue;
                for (int q=1; q<4; ++q) {
                    Layout d{i/16,(i/4)%4,i%4};
                    if(s>0) d[s-1]+=q;
                    if(e<4) d[e-1]+=4-q;
                    cost[id(d)]=min(c,cost[id(d)]);
                }
            }
        }
        for (int i=1; i<64; ++i) {
            assert(1<=cost[i] && cost[i]<=3);
            ++w[cost[i]][(i/16+i/4+i)%4];
        }
        for (int c=1; c<=3; ++c) assert(w[c][1]==w[c][3]);
    }

    Word gather(const Table& t, int a, const Cycle& orbit, int i, int c) const {
        return w[c][0]*t[orbit[i]][a] + w[c][2]*t[orbit[i^2]][a]
             + w[c][1]*(t[orbit[i^1]][a]+t[orbit[i^3]][a]);
    }
};

// Each word has a distinct raw move string by choosing one shortest
// representative per block. Hence any partial count is at most
// 82^16 < 2^102 by padding with identities. Even the intermediate sums of
// at most 3 * 63 such counts are far below the maximum unsigned __int128.
Ring partial(int start, const Kernel& k, int depth, bool cumulative) {
    assert(3<=depth && depth<=16);
    Ring rows;
    for (auto& t : rows) t.resize(N);
    rows[0][start]={1,1,1};
    Table next(N);
    for (int d=1; d<=depth; ++d) {
        for (int a=0; a<3; ++a) {
            for (const Cycle& orbit : cycles[a]) {
                for (int i=0; i<4; ++i) {
                    Word s=0;
                    for (int c=1; c<=min(3,d); ++c)
                        s+=k.gather(rows[(d-c)%3],a,orbit,i,c);
                    next[orbit[i]][a]=s;
                }
            }
        }
        // Convert counts by final axis to counts *excluding* that axis.
        for (auto& r:next) {
            auto [x,y,z]=r;
            r={y+z,x+z,x+y};
        }
        if (cumulative) for (Word& x : next[start]) ++x;
        rows[d%3].swap(next);
    }
    return rows;
}

// Accumulate a sum of products. No wrap of the high word is possible:
// there are under 2^27 terms and each factor is below 2^108, so the
// full answer fits 243 bits. The cross term fits 109 bits.
struct Total {
    Word lo=0,hi=0;
    void add(Word x, Word y) {
        Word x0=uint64_t(x), x1=x>>64, y0=uint64_t(y), y1=y>>64;
        Word cross=x0*y1+x1*y0;
        lo+=x0*y0; hi+=lo<x0*y0;
        lo+=cross<<64; hi+=lo<(cross<<64);
        hi+=x1*y1+(cross>>64);
    }
    string str() const {
        if (!hi && !lo) return "0";
        uint64_t limb[]{uint64_t(hi>>64),uint64_t(hi),uint64_t(lo>>64),uint64_t(lo)};
        string s;
        while (limb[0] || limb[1] || limb[2] || limb[3]) {
            Word r=0;
            for (auto& x:limb) {
                r = (r << 64) + x;
                x = r/10;
                r %= 10;
            }
            s += char('0'+r);
        }
        reverse(s.begin(),s.end());
        return s;
    }
};

#ifndef CORNER_CHECKER_LIBRARY
int main(int argc, char** argv) {
    bool extra = argc==2 && string(argv[1])=="--extra";
    assert(argc==1 || extra);
    for (int a=0;a<3;++a) makeCycles(a);
    testCorners();
    for (bool block : {true,false}) {
        Layout p{0,1,3,5,2,4,6,7}, t{0,2,2,2,1,1,1,0};
        if (extra && block) {
            p={0,2,7,5,3,1,4,6};
            t={0,1,0,2,0,1,0,2};
        } else if (extra) {
            p={0,7,1,6,3,4,2,5};
            t={0,0,2,1,0,0,2,1};
        }
        assert(decode(orientation(t))==t);
        int target=permutation(p)*twists+orientation(t);
        int R = block ? 29 : 32;
        int L = (R-1)/2, H=R-L-1;
        Kernel k(block);
        Ring left=partial(0,k,L,false);
        Ring right=partial(target,k,H,true);
        // Words with total cost <=L.
        Total answer;
        Triplet r=right[L%3][0];
        answer.add((r[0]+r[1]+r[2])/2,1);
        // Charge longer words to the block passing L for the first time.
        for (int c=1;c<=3;++c) for (int d=L-c+1;d<=L;++d) {
            const auto& x=left[d%3];
            const auto& y=right[(R-d-c)%3];
            for (int a=0;a<3;++a)
                for (const Cycle& orbit:cycles[a]) for (int i=0;i<4;++i)
                    answer.add(x[orbit[i]][a], k.gather(y,a,orbit,i,c));
        }
        cout << (block?"BTM":"SSTM") << ' ' << R << ' ';
        string result=answer.str();
        cout << result << endl;
        const string fiber="2014391545704297545527166474649600000000";
        assert(result.size()<fiber.size()
               || (result.size()==fiber.size() && result<fiber));
    }
}
#endif
