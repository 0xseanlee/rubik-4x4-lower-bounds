"""A small induced subgraph of the legal reduction problem, built from stickers."""
from collections import namedtuple
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'bt49'))
from geometry import cube,C,W,pieces,perm,parity,orbit
from cube import apply,inverse

Move=namedtuple('Move','c w winv bit cost allowed')
def axis(x):
    return next(i for i,y in enumerate(x) if y in (0,3))
def edge(x):
    return tuple(i if i in (0,3) else 1 for i in x)
def gen(a):
    return [cube.turn(a,[x],t) for x in (0,3) for t in (1,3)]
q=gen(1)
h=sorted(set(cube.moves('block'))-set(cube.moves('block',True)))
assert len(h)==27
L={x.bit_length()-1 for x in orbit(1,[perm(g,W) for g in h+q+gen(2)])}
assert len(L)==12 and len(set(edge(W[i]) for i in L))==12
origin=bytes(next(j for j,y in enumerate(W) if i!=j and edge(x)==edge(y)) for i,x in enumerate(W))
assert all((i in L)!=(origin[i] in L) for i in range(24))
def move(g):
    w=bytes(perm(g,W))
    assert {w[i] for i in L}==L
    b=parity(perm(g,pieces(3)))^parity([w[i] for i in sorted(L)])
    c=inverse(bytes(perm(g,C)))
    assert all(axis(C[i])==axis(C[c[i]]) for i in range(24))
    return Move(c,w,inverse(w),b,1 if g in q else 2,
                tuple(int(g in cube.moves(s)) for s in ('block','slice','wide')))
G=list(map(move,h+q))
def pairs(p,m):
    return apply(m.w,apply(p,m.winv))

# Even changes of center polarities represent the four proper diagonal frames.
frames=[bytes((f>>axis(x))&1 for x in C) for f in (0,3,5,6)]
def norm(u):
    # The first two zeroable coordinates belong to different axes.
    choices=[0,next(j for j,x in enumerate(C) if axis(x)!=axis(C[0]))]
    for f in frames:
        if all(u[i]==f[i] for i in choices):
            return bytes(x^y for x,y in zip(u,f))
    raise AssertionError
def centers(s,m):
    v,b=s
    return norm(apply(v,m.c)), b^m.bit

def close(q,gens,step):
    seen=set(q)
    assert len(seen)==len(q)
    for p in q:
        for m in gens:
            x=step(p,m)
            if x not in seen:
                q.append(x)
                seen.add(x)
    return q
def index(q,step):
    ids={x:i for i,x in enumerate(q)}
    for x in q:
        print(*(ids.get(step(x,m),-1) for m in G))

base=(norm(bytes(int(x[axis(x)]==3) for x in C)),0)
if __name__=='__main__':
    # The whole stage-3 center and parity projection saturates the count
    # 12 * 70 * 70 * 2 / 4. Its membership does not restrict the bit.
    full=close([base],G+list(map(move,gen(2))),centers)
    assert len(full)==29400
    Z=close([base],G,centers)
    E=close([origin],G[:-4],pairs)
    assert len(E)==64
    E=close(list(dict.fromkeys(E+[pairs(x,m) for x in E for m in G[-4:]])),G[:-4],pairs)
    assert (len(Z),len(E))==(5040,5632)
    print(len(Z),len(E),len(G))
    for m in G:
        print(m.cost,*m.allowed)
    index(Z,centers)
    index(E,pairs)
