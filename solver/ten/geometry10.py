from pathlib import Path
import sys,itertools
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'bt49'))
from geometry import C,W,perm,parity,named
if not __debug__:
    raise RuntimeError('Enable assertions')
c=[tuple(map(int,x)) for x in '131 231 232 132 102 202 201 101 123 223 213 113 220 120 110 210 322 321 311 312 021 022 012 011'.split()]
assert sorted(c)==C
for axes in itertools.permutations(range(3)):
    for signs in itertools.product([0,1],repeat=3):
        print(*(c.index(tuple(3-x[j] if b else x[j] for j,b in zip(axes,signs))) for x in c))
for a in 'URF':
    for layers in ('1','2','3','4','12','23'):
        for t in (1,2,3):
            g=named(f'{a}[{layers}]{t}')
            print(parity(perm(g,W)),*perm(g,c))
