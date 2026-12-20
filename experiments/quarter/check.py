"""Test visible parity on generators and compare the two exact q-s counts."""
from itertools import permutations, product
from math import factorial
from pathlib import Path
import sys

if not __debug__:
    raise RuntimeError('Keep assertions enabled')
sys.path.insert(0,str(Path(__file__).resolve().parents[2]/'solver'))
from cube import Cube, apply

c=Cube(4)
slots={}
for i,(xyz,f) in enumerate(c.stickers):
    slots.setdefault(xyz,[]).append(i)
wings=[x for x in slots if len(slots[x])==2]
corners=[x for x in slots if len(slots[x])==3]
assert (len(wings),len(corners))==(24,8)


def parity(p,locations):
    arr=[]
    for x in locations:
        y,={c.stickers[p[i]][0] for i in slots[x]}
        arr.append(locations.index(y))
    assert sorted(arr)==list(range(len(arr)))
    return sum(u>v for i,u in enumerate(arr) for v in arr[i+1:])%2


def sign(p):
    return parity(p,corners)^parity(p,wings)


# At a fixed wing slot its observed sticker pair determines which wing
# occupies it, as well as the orientation. Every local motion is a rotation.
for x in wings:
    possibilities={tuple(c.solved[r[i]] for i in slots[x]) for r in c.rotations}
    assert len(possibilities)==24
assert len(c.rotations)==24 and all(sign(r)==0 for r in c.rotations)
moves=c.moves('slice',quarter_only=True)
assert len(moves)==24 and all(sign(m)==1 for m in moves)
assert all(sign(apply(m,r))==1 for m in moves for r in c.rotations)
print("24 visible wing identities at each slot, 24 even rotations, 24 odd slice quarter turns")

P=(1,3,5,2,4,6,7)
T=(2,2,2,1,1,1,0)
rank=list(permutations(range(1,8))).index(P)
assert sum(T)%3==0
for x,t in zip(P[:6],T):
    rank=rank*3+(t if x.bit_count()%2 else -t%3)
assert rank==123080
root=Path(sys.argv[1]) if len(sys.argv)>1 else Path(__file__).parents[1]/'results'
lines=(root/'even.txt').read_text().splitlines()
rows=[[0]*4 for _ in range(5)]
for x in product(range(4),repeat=3):
    w=min(sum(min((v+t)%4,(-v-t)%4) for v in (0,*x)) for t in range(4))
    assert w%2==sum(x)%2
    rows[w][x[-1]]+=1
assert [list(map(int,line.split())) for line in lines[:4]]==[[i,*rows[i]] for i in range(1,5)]
a=[1]
for d in range(1,37):
    a.append(sum((3 if i==d else 2)*a[d-i]*sum(rows[i]) for i in range(1,min(d,4)+1)))
H=factorial(24)**2//(2*factorial(4)**6)
assert lines[4]==f'half fiber {H} all even words {sum(a[::2])}'
m,d,par,t,count=(root/'split-quarter.txt').read_text().split()
assert (m,d,par,t)==('q-s','36','even',str(rank))
v=int(count)
assert lines[6]==f'rank {rank} words {v} shortfall {H-v}'
assert 0<v<H and H-v==490637463647309448104787745765769084928
print("Verified rank",rank,"even through 36",v,"half fiber",H,"shortfall",H-v)
missing=int(lines[8].split()[-1])
assert missing*10000>269*2*3674160*H
print("At least",missing,"destinations at q-s distance at least 38 from each source")
