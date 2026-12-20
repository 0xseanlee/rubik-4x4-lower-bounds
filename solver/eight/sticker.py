"""Produce raw source lists and target tests from the sticker model."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'bt49'))
from geometry import cube,C,W,perm,parity,image,orbit
from cube import inverse
if not __debug__:
    raise RuntimeError("Keep assertions enabled")
def order(points,s):
    result=[tuple(map(int,v)) for v in s.split()]
    assert sorted(result)==points
    return result
c=order(C,'131 231 232 132 102 202 201 101 123 223 213 113 220 120 110 210 322 321 311 312 021 022 012 011')
w=order(W,'133 031 230 332 100 002 203 301 013 020 310 323 233 032 130 331 200 001 103 302 023 010 320 313')
r,u,f=[sum(1<<i for i,x in enumerate(c) if x[a] in (0,3)) for a in range(3)]
assert (r,u,f)==(0xff0000,255,65280)
half=set(cube.moves('block'))-set(cube.moves('block',True))
stage=list(half)+[cube.turn(a,[x],t) for a in (1,2) for x in (0,3) for t in (1,3)]
low=sum(orbit(1,[perm(g,w) for g in stage]))
splits=orbit(sum(1<<i for i,x in enumerate(c) if x[0]==3),[perm(g,c) for g in stage])
assert low==4095 and len(splits)==12
roots=sorted(x for x in splits if x<(x^r))
assert len(roots)==6
print(*roots)
goal=set()
for g in cube.rotations:
    pc,pw=perm(g,c),perm(g,w)
    assert not parity(pw)
    for s in roots:
        a,b,d=[image(x,pc) for x in (r,u,s)]
        y=image(low,pw)
        goal.add((a,min(b,b^0xffffff^a),min(d,d^a),min(y,0xffffff^y)))
assert len(goal)==18
for row in sorted(goal):
    print(*row)
moves=[cube.turn(a,b,t) for a in range(3)
       for b in ((0,),(1,),(2,),(3,),(2,3),(1,2)) for t in (1,3)]
assert len(set(moves))==36 and set(moves)<=set(cube.moves('block',True))
for m in moves:
    print(*perm(inverse(m),c),*perm(inverse(m),w))
