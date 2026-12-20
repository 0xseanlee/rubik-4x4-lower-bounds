"""Direct witnesses for target corners, pure cycles and their rotated supports."""
from collections import Counter
from itertools import combinations
from cube import Cube,apply,inverse

if not __debug__:
    raise RuntimeError("Assertions required")
c=Cube(4)
small=Cube(2)
corner_ids=[c.index[tuple(3*x for x in v),f] for v,f in small.stickers]
outer={(a,t):small.turn(a,[1],t) for a in range(3) for t in (1,3)}


def search(start):
    seen={start:()}
    queue=[start]
    for p in queue:
        if len(seen[p])==7:
            break
        for m,r in outer.items():
            v=apply(p,r)
            if v not in seen:
                seen[v]=seen[p]+(m,)
                queue.append(v)
    return seen


left=search(small.identity)
for rank,labels,twists in [(123080,[0,1,3,5,2,4,6,7],[0,2,2,2,1,1,1,0]),
                           (310237,[0,1,5,4,6,7,3,2],[0,1,1,0,0,2,2,0])]:
    def frame(i,k):
        return k if not k or i.bit_count()%2 else 3-k
    goal=bytes(3*s+frame(s,(frame(i,k)+twists[i])%3)
               for i,s in enumerate(labels) for k in range(3))
    right=search(goal)
    best=min((len(w)+len(right[p]),w+tuple((a,4-t) for a,t in reversed(right[p])))
             for p,w in left.items() if p in right)
    p=c.identity
    for a,t in best[1]:
        p=apply(p,c.turn(a,[3],t))
    assert bytes(corner_ids.index(p[i]) for i in corner_ids)==goal
    number=0
    for i in range(1,8):
        number=number*(8-i)+sum(labels[j]<labels[i] for j in range(i+1,8))
    for i in range(1,7):
        number=3*number+goal[3*i]%3
    assert number==rank
    print('Target',rank,'outer quarters',best[0],best[1])


def compose(*ps):
    out=c.identity
    for p in ps:
        out=apply(out,p)
    return out


def comm(x,y):
    return compose(x,y,inverse(x),inverse(y))


I,J,A,B=(c.turn(i,[k]) for i,k in [(0,2),(0,1),(0,3),(1,3)])
cent=comm(I,compose(B,J,inverse(B)))
wing=comm(I,comm(A,B))
reps={x:i for i,(x,_) in enumerate(c.stickers)}


def image(p,x):
    return c.stickers[p[reps[x]]][0]


for name,p,slots,axes in [
    ('center',cent,[(1,1,0),(2,1,0),(2,3,1)],(2,0)),
    ('wing',wing,[(2,3,0),(2,3,3),(3,3,1)],(0,1))]:
    assert {v for i,(v,_) in enumerate(c.stickers) if p[i]!=i}==set(slots)
    assert compose(p,p,p)==c.identity and all(image(p,x)!=x for x in slots)
    for i,a in enumerate(axes):
        assert image(c.turn(a,range(4),3),slots[i])==slots[i+1]
    print(name,'pullback',[(v,image(p,v)) for v in slots])
    orbit={tuple(sorted(image(r,v) for v in slots)) for r in c.rotations}
    reached={slots[0]}
    while True:
        new=reached.union(*(set(t) for t in orbit if reached.intersection(t)))
        if new==reached:
            break
        reached=new
    assert len(orbit)==len(reached)==24
    print(name,'rotated triples',len(orbit),'connected slots',len(reached))
    # Quantitative variant. Conjugate by actual physical slice moves
    # as well as choosing the orientation of the seed at no cost.
    for powers in ((1,3),(1,2,3)):
        moves=[c.turn(a,[j],t) for a in range(3) for j in range(4) for t in powers]
        action=[{x:image(m,x) for x in reached} for m in moves]
        dist=dict.fromkeys(orbit,0)
        queue=sorted(orbit)
        for u in queue:
            for m in action:
                v=tuple(sorted(m[x] for x in u))
                if v not in dist:
                    dist[v]=dist[u]+1
                    queue.append(v)
        assert set(dist)==set(combinations(sorted(reached),3))
        print(name,'powers',powers,'triple shells',sorted(Counter(dist.values()).items()))
