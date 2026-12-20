"""Build geometric slots in the published stage-two numbering by propagation."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from cube import Cube,inverse

if not __debug__:
    raise RuntimeError("assertions required")
cube=Cube(4)
def pieces(k):
    return sorted({x for x,_ in cube.stickers if sum(i in (0,3) for i in x)==k})
C,W=pieces(1),pieces(2)
slot={x:i for i,(x,n) in enumerate(cube.stickers)}
def perm(g,L):
    return [L.index(cube.stickers[inverse(g)[slot[x]]][0]) for x in L]
def parity(p):
    return sum(x>y for i,x in enumerate(p) for y in p[i+1:])%2
def named(s):
    a='RUF'.index(s[0]) if s[0] in 'RUF' else 'LDB'.index(s[0])
    if '[' in s:
        return cube.turn(a,[4-int(c) for c in s[2:-2]],-int(s[-1]))
    layers=[3,2] if 'w' in s else [3 if s[0] in 'RUF' else 0]
    power=2 if '2' in s else -1 if "'" in s else 1
    return cube.turn(a,layers,power if s[0] in 'LDB' else -power)

def aligned(L,rows):
    # Assign one point, then follow forced images under all generators.
    def extend(mapping):
        if len(mapping)==24:
            yield [L[mapping[i]] for i in range(24)]
            return
        a=min(set(range(24))-mapping.keys())
        for v in sorted(set(range(24))-set(mapping.values())):
            d=mapping.copy()
            d[a]=v
            q=[a]
            ok=True
            for b in q:
                for x,y in rows:
                    if x[b] not in d:
                        d[x[b]]=y[d[b]]
                        q.append(x[b])
                    elif d[x[b]]!=y[d[b]]:
                        ok=False
                        break
                if not ok:
                    break
            if ok and len(set(d.values()))==len(d):
                yield from extend(d)
    return list(extend({}))

def image(x,p):
    return sum(1<<k for i,k in enumerate(p) if x>>i&1)
def orbit(x,gens):
    q=[x]
    for t in q:
        for a in gens:
            y=image(t,a)
            if y not in q:
                q.append(y)
    return set(q)
def group(path):
    inputs=[]
    seeds=[]
    for l in path.read_text().splitlines():
        f=l.split()
        if f[0]=='M':
            g=named(f[2])
            assert int(f[3])==parity(perm(g,W))
            inputs.append((g,list(map(int,f[4:28])),list(map(int,f[28:]))))
        else:
            assert f[0]=='S'
            code,ct,rl,b,low=map(int,f[1:])
            assert (ct,b,low)==(255,0,4095)
            seeds.append((code,rl))
    assert len(set(t[0] for t in inputs))==38 and len(seeds)==6
    centers=aligned(C,[(p,perm(g,C)) for g,p,q in inputs])
    wings=aligned(W,[(q,perm(g,W)) for g,p,q in inputs])
    halves=[cube.turn(a,range(i,j),2) for a in range(3) for i in range(4) for j in range(i+1,5) if j-i<4]
    h3=halves+[cube.turn(a,[b],t) for a in (1,2) for b in (0,3) for t in (1,3)]
    def check(L):
        R=sum(1<<i for i,x in enumerate(L) if x[0]==3)
        if any(x[0] not in (0,3) for x in L[16:]) or any(x[1] not in (0,3) for x in L[:8]):
            return False
        a=orbit(R,[perm(g,L) for g in h3])
        return len(a)==12 and all((v<<16) in a for _,v in seeds)
    centers=[L for L in centers if check(L)]
    wings=[L for L in wings if sum(orbit(1,[perm(g,L) for g in h3])) in (4095,4095<<12)]
    assert centers and wings
    c,w=centers[0],wings[0]
    for g,p,q in inputs:
        assert perm(g,c)==p and perm(g,w)==q
    return c,w,seeds,{g for g,p,q in inputs}

if __name__=='__main__':
    c,w,seeds,local=group(Path(sys.argv[1])/'artifacts/E017/cube3d_tables/p2bt_cube3d.txt')
    print(*(v for k,v in seeds))
    for a in range(3):
        g=cube.turn(a,range(4),1)
        print(*perm(g,c),*perm(g,w))
    blocks=[(0,),(1,),(2,),(3,),(2,3),(1,2)]
    full={cube.turn(a,l,t) for a in range(3) for l in blocks for t in (1,2,3)}
    assert len(full)==54 and local<=full
    for g in sorted(full):
        print(int(g in local),parity(perm(g,w)),*perm(g,c),*perm(g,w))
