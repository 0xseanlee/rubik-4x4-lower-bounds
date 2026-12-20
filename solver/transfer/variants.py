"""Reconstruct the fixed-price variants of the eight-quarter verifier.

Use a fresh directory named by argv[2]. Sources are read only. Use the solver/eight files in this checkout.
"""
import sys
from pathlib import Path

if not __debug__:
    raise RuntimeError('Enable assertions')
base=Path(__file__).resolve().parents[1]
source=base/'eight'
limit=int(sys.argv[1])
out=Path(sys.argv[2])
out.mkdir(exist_ok=False)
assert limit in (9,10)
size=24 if limit==9 else 18
family='slice' if limit==9 else 'wide'
def change(s,old,new,n=1):
    assert s.count(old)==n, (old,s.count(old))
    return s.replace(old,new)

s=(source/'paths.cpp').read_text()
keep='(j%18)/3<4' if limit==9 else '((j%18)/3==0||(j%18)/3==3||(j%18)/3==4)'
s=change(s,'if(j%3!=1)',f'if(j%3!=1&&{keep})')
s=change(s,'36',str(size),4)
s=change(s,'d<=4','d<=5')
if limit==10:
    s=change(s,'undo[4]','undo[5]')
    s=change(s,'if(d<4)','if(d<5)')
s=change(s,'<<48','<<'+str(6*limit))
(out/'paths.cpp').write_text(s)

s=(source/'replay.cpp').read_text()
s=change(s,'moves[36]',f'moves[{size}]')
s=change(s,'i<36&&d<8',f'i<{size}&&d<{limit}')
s=change(s,'d<=8',f'd<={limit}')
(out/'replay.cpp').write_text(s)

s=(source/'peel.cpp').read_text()
(out/'peel.cpp').write_text(change(s,'data[i]>8',f'data[i]>{limit}'))
s=(source/'external.cpp').read_text()
(out/'external.cpp').write_text(change(s,'v[j]>8',f'v[j]>{limit}'))

s=(source/'sticker.py').read_text()
s=change(s,"str(Path(__file__).resolve().parents[1]/'bt49')",repr(str(base/'bt49')))
layers='(0,),(1,),(2,),(3,)' if limit==9 else '(0,),(3,),(2,3)'
s=change(s,'(0,),(1,),(2,),(3,),(2,3),(1,2)',layers)
s=change(s,'==36',f'=={size}')
s=change(s,"set(moves)<=set(cube.moves('block',True))",f"set(moves)<=set(cube.moves('{family}',True))")
(out/'sticker.py').write_text(s)
