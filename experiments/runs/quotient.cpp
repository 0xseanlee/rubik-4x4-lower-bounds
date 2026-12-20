// Equitable partition of (corner position, forbidden axis).
// Symmetries only propose a partition. Every transition is checked.
#define CENSUS_LIBRARY
#include "../census.cpp"
#include <numeric>

struct Sets {
    vector<int> parent;
    Sets(int n): parent(n,-1) {}
    int find(int x) {
        return parent[x]<0 ? x : parent[x]=find(parent[x]);
    }
    void join(int x,int y) {
        x=find(x); y=find(y);
        if(x==y) return;
        if(parent[x]>parent[y]) swap(x,y);
        parent[x]+=parent[y];
        parent[y]=x;
    }
};

Perm compose(const Perm& a, const Perm& b) {
    Perm out;
    for (int i=0;i<24;++i) out[i]=a[b[i]];
    return out;
}

// For each possible anchor pose, find the proper spatial map from
// the reference pose to it. Permutations here map indices to indices.
array<Perm,24> frames() {
    array<Perm,24> table{};
    Perm e{};
    iota(e.begin(),e.end(),0);
    vector<Perm> group{e};
    for(size_t j=0;j<group.size();++j) for(int a=0;a<3;++a) {
        Perm g=move_on_corners(a);
        int mask=4>>a;
        for(int i=0;i<24;++i) if(!(i/3 & mask)) {
            int src=g[i+3*mask];
            g[i]=src-3*mask;
        }
        auto h=compose(g,group[j]);
        if(find(group.begin(),group.end(),h)==group.end()) group.push_back(h);
    }
    assert(group.size()==24);
    for(auto r:group) table[r[0]]=r;
    for(int j=0;j<24;++j) assert(table[j][0]==j && table[j][1]!=j);
    return table;
}

int main() {
    corners();
    vector<array<int,3>> next(N);
    for(int a=0;a<3;++a) for(auto c:cycles[a])
        for(int j=0;j<4;++j) next[c[j]][a]=c[(j+1)%4];

    // Generate the two adjacent coordinate swaps and reflection in x.
    Perm sym[3];
    for(int i=0;i<24;++i) {
        int j=i/3, a=i%3, x=j/4,y=j/2%2,z=j%2;
        sym[0][i]=3*(4*y+2*x+z)+(a==2 ? a : 1-a);
        sym[1][i]=3*(4*x+2*z+y)+(a==0 ? a : 3-a);
        sym[2][i]=3*(j^4)+a;
    }
    auto frame=frames();
    Sets sets(3*N);
    vector<Perm> all(N);
    iota(all[0].begin(),all[0].end(),0);
    vector<int> queue{0};
    Perm face[3];
    for(int a=0;a<3;++a) face[a]=move_on_corners(a);
    for(size_t j=0;j<queue.size();++j) {
        int v=queue[j];
        for(int a=0;a<3;++a) {
            int w=next[v][a];
            if(!all[w][1]) {
                all[w]=compose(all[v],face[a]);
                queue.push_back(w);
            }
        }
    }
    assert(queue.size()==N);
    for(int v=0;v<N;++v) for(auto s:sym) {
        Perm p=compose(s,compose(all[v],s)); // s is involutive
        int k=find(p.begin(),p.end(),0)-p.begin();
        assert(k<24);
        auto r=frame[k];
        auto q=compose(p,r);
        int w=index_of(q);
        assert(all[w]==q);
        for(int a=0;a<3;++a) sets.join(3*v+s[r[a]]%3,3*w+a);
    }
    vector<int> label(3*N,-1);
    int n=0;
    for(int v=0;v<3*N;++v) {
        int root=sets.find(v);
        if(label[root]<0) label[root]=n++;
        label[v]=label[root];
    }
    // The following is the proof obligation for *any* proposed partition.
    // Compare the start bit, unordered pair of quarter steps, half step
    // and unordered pair of other axes in every class, without sampling.
    using Row=array<int,6>;
    vector<Row> graph(n);
    vector<int> size(n);
    for(int v=0;v<N;++v) for(int a=0;a<3;++a) {
        int u=next[v][a], w=next[u][a], t=next[w][a];
        int i=label[3*v+a];
        Row r{v==0,label[3*u+a],label[3*t+a],label[3*w+a],
              label[3*v+(a+1)%3],label[3*v+(a+2)%3]};
        if(r[1]>r[2]) swap(r[1],r[2]);
        if(r[4]>r[5]) swap(r[4],r[5]);
        if(!size[i]++) graph[i]=r;
        assert(graph[i]==r);
    }
    cerr << n << " verified classes of " << 3*N << " flags\n";
    // Include one rank per class so selected endpoints can be read directly.
    vector<int> sample(n,-1);
    for(int v=N-1;v>=0;--v) for(int a=0;a<3;++a) sample[label[3*v+a]]=v;
    for(int v:{123080,310237}) for(int a=0;a<3;++a) sample[label[3*v+a]]=v;
    for(int i=0;i<n;++i) {
        cout << sample[i] << ' ' << size[i];
        for(int x:graph[i]) cout << ' ' << x;
        cout << '\n';
    }
}
