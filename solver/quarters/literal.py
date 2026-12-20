"""Remove the wing cut from the one-quarter entrance projection."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'bt49'))
from geometry import C,W,cube,perm,parity,image,orbit

if not __debug__:
    raise RuntimeError('Keep assertions enabled')
r,u,f=[sum(1<<i for i,x in enumerate(C) if x[a] in (0,3)) for a in range(3)]
rl=sum(1<<i for i,x in enumerate(C) if x[0]==3)

def advance(state,m):
    r,u,x,b=state
    p,sign=m
    a,s,t=image(r,p),image(u,p),image(x,p)
    return a,min(s,s^a^0xffffff),min(t,t^a),b^sign

for i,name in enumerate(('block','wide','slice')):
    q=set(cube.moves(name,True))
    h=set(cube.moves(name))-q
    half=[(perm(g,C),parity(perm(g,W))) for g in h]
    quarter=[(perm(g,C),parity(perm(g,W))) for g in q]
    assert all(not b for _,b in half)
    masks=orbit(rl,[p for p,b in half])
    roots={(r,min(u,f),min(x,r^x),0) for x in masks}
    assert len(masks)==12 and len(roots)==6
    assert all(advance(x,m) in roots for x in roots for m in half)
    seen=set(roots)
    layer={advance(x,m) for x in roots for m in quarter}-seen
    depth=0
    while layer:
        depth+=1
        seen.update(layer)
        print(i,depth,len(layer),'total',len(seen))
        layer={advance(x,m) for x in layer for m in half}-seen
