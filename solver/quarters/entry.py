from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'bt49'))
from geometry import cube,C,W,perm,parity,orbit
def outer(a):
    return [cube.turn(a,[x],t) for x in (0,3) for t in (1,3)]
half=sorted(set(cube.moves('block'))-set(cube.moves('block',True)))
h3=half+outer(1)+outer(2)
low=orbit(1,[perm(g,W) for g in h3])
rl=orbit(sum(1<<i for i,x in enumerate(C) if x[0]==3),[perm(g,C) for g in h3])
assert len(rl)==len(low)==12
masks=[sum(1<<i for i,x in enumerate(C) if x[a] in (0,3)) for a in range(3)]
print(*masks,sum(low),*sorted(rl))
for g in cube.moves('block'):
    w=perm(g,W)
    if g in half:assert not parity(w)
    print(int(g not in half),int(g in cube.moves('wide')),int(g in cube.moves('slice')),parity(w),*perm(g,C),*w)
