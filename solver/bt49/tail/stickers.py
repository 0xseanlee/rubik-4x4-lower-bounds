"""Physical 96-sticker cross-check for the supplied keys and words."""
from pathlib import Path
import sys,json
from collections import Counter
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]))
from cube import Cube,apply
if not __debug__:
    raise RuntimeError('Assertions required')
cube=Cube(4)
slots={}
for i,(x,n) in enumerate(cube.stickers):
    slots.setdefault(x,[]).append(i)
C,W,K=([x for x in sorted(slots) if len(slots[x])==n] for n in (1,2,3))
def edge(x):
    return tuple(v if v in (0,3) else 1 for v in x)
edges=sorted(set(map(edge,W)))
def parity(p):
    used=set()
    t=0
    assert sorted(p)==list(range(len(p)))
    for i in range(len(p)):
        if i in used:
            continue
        t^=1
        while i not in used:
            used.add(i)
            t^=1
            i=p[i]
    return t
def source(g,x):
    return cube.stickers[g[slots[x][0]]][0]

# Use the opposite LOW convention if necessary to recover the paper's
# lexicographically first wing in LOW.
allowed=[g for g in cube.moves('block') if apply(g,g)==cube.identity]
allowed.extend(cube.turn(a,[j]) for a in (1,2) for j in (0,3))
L=[W[0]]
for x in L:
    for g in allowed:
        y=source(g,x)
        if y not in L:
            L.append(y)
assert len(L)==12
L.sort(key=edge)
H=sorted(set(W)-set(L),key=edge)
assert list(map(edge,L))==list(map(edge,H))==edges
colors={}
for g in cube.rotations:
    for x in W:
        v=source(g,x)
        assert (x,v) not in colors
        colors[x,v]=[cube.solved[g[j]] for j in slots[x]]
assert len(colors)==576

def make(k,flip):
    u,f,r,b=k[12:]
    result=bytearray(apply(cube.solved,cube.turn(2,[3],b)))
    for a,t in enumerate((r,u,f)):
        for i,x in enumerate(x for x in C if x[a] in (0,3)):
            result[slots[x][0]]=2*a+((t>>i&1)^(flip>>a&1))
    for i in range(12):
        for x,v in ((L[i],L[i]),(H[i],H[k[i]])):
            for j,z in zip(slots[x],colors[x,v]):
                result[j]=z
    assert sorted(Counter(result).values())==[16]*6
    return bytes(result)

def read(s,x):
    return [s[i] for i in slots[x]]
def identity(s,x):
    return tuple(sorted(read(s,x)))
# A fixed ordering of edge normals at both source and destination.
edge_names={identity(cube.solved,x):i for i,x in enumerate(L)}
corner_names={identity(cube.solved,x):i for i,x in enumerate(K)}
def collapse(s):
    s,=[a for a in (apply(s,g) for g in cube.rotations)
        if all(a[slots[x][0]]==cube.solved[slots[x][0]] for x in C)]
    assert all(read(s,x)==read(s,y) for x,y in zip(L,H))
    cp=[corner_names[identity(s,x)] for x in K]
    ep=[edge_names[identity(s,x)] for x in L]
    assert parity(cp)==parity(ep)
    assert sum(read(s,x)!=read(cube.solved,L[i]) for x,i in zip(L,ep))%2==0
    # Corners start at solved or after one face move. Every subsequent
    # whole rotation or block turn preserves the twist sum.

keys=json.loads((here/'junction_keys56.json').read_bytes())['keys56']
total=0
for line in (here/'words.txt').read_text().splitlines():
    i,*word=line.split()
    assert len(word)<=14
    action=cube.identity
    for code in word:
        a,l,h,t=map(int,code)
        assert 0<=l<=h<=3 and h-l<3 and 1<=t<=3
        action=apply(action,cube.turn(a,range(l,h+1),t))
    for f in (0,3,5,6):
        collapse(apply(make(keys[int(i)],f),action))
        total+=1
assert total==224
print(total,'colored sticker replays with legal collapse')
