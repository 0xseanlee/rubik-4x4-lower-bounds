"""Replay BTM reduction certificates on the 56 published geometric keys."""
from collections import Counter
import hashlib
from itertools import product
import json
from pathlib import Path
import sys

if not __debug__:
    raise RuntimeError("Keep assertions enabled")
path=Path(__file__).resolve().parent
data=(path/'junction_keys56.json').read_bytes()
assert hashlib.sha256(data).hexdigest()=='5d4cf7522143643e75900e16aa9e7ae542b717b3139b89cf4f0408df37d51196'
keys=json.loads(data)['keys56']
assert len(set(map(tuple,keys)))==len(keys)==56

def sign(p):
    return sum(x>y for i,x in enumerate(p) for y in p[i+1:])%2
def kind(x):
    return sum(a in (0,3) for a in x)
def edge(x):
    return tuple(0 if y==0 else 2 if y==3 else 1 for y in x)
def face(x):
    return next(i for i,y in enumerate(x) if y in (0,3))
C,W,K=([p for p in product(range(4),repeat=3) if kind(p)==i] for i in (1,2,3))
axes=[[x for x in C if face(x)==i] for i in range(3)]
E=sorted(set(map(edge,W)))

def act(x,m):
    a,l,h,t=m
    assert 0<=a<3 and 0<=l<=h<4 and h-l<3 and 1<=t<=3
    y=list(x)
    b,c=(a+1)%3,(a+2)%3
    if l<=y[a]<=h:
        for i in range(t):
            y[b],y[c]=3-y[c],y[b]
    return tuple(y)
def permute(d,m):
    return {act(x,m):v for x,v in d.items()}
H=[(a,l,h,t) for a in range(3) for l in range(4) for h in range(l,4) if h-l<3
   for t in (1,2,3) if t==2 or (a!=0 and l==h and l in (0,3))]
L=[W[0]]
for x in L:
    for m in H:
        y=act(x,m)
        if y not in L:
            L.append(y)
assert sorted(map(edge,L))==E
low=[next(x for x in L if edge(x)==e) for e in E]
high=[next(x for x in W if edge(x)==e and x not in L) for e in E]
def verify(key,word):
    psi,rest=key[:12],key[12:]
    u,f,r,bit=rest
    assert sorted(psi)==list(range(12)) and not sign(psi)
    assert all(x.bit_count()==4 for x in (u,f,r))
    centers={x:(a,(mask>>j)&1) for a,mask in enumerate((r,u,f)) for j,x in enumerate(axes[a])}
    wings=dict(zip(low,range(12)))
    wings.update(zip(high,psi))
    corners={x:x for x in K}
    positions={x:x for x in W}
    for m in word:
        centers=permute(centers,m)
        wings=permute(wings,m)
        corners=permute(corners,m)
        positions=permute(positions,m)
    assert not sign([positions[x] for x in W])
    names=[wings[x] for x in low]
    assert names==[wings[x] for x in high] and sorted(names)==list(range(12))
    # All centers on a face agree. Read the signed frame by ordered positive faces.
    faces=[sorted(group,key=lambda x:x[a]) for a,group in enumerate(axes)]
    for group in faces:
        for j in (0,4):
            assert len({centers[x] for x in group[j:j+4]})==1
    poles=[centers[group[4]] for group in faces]
    assert all(centers[group[0]]==(i,1-s) for group,(i,s) in zip(faces,poles))
    order=[i for i,s in poles]
    assert sorted(order)==[0,1,2] and (sign(order)+sum(1-s for i,s in poles))%2==0
    assert bit^sign(names)^sign([corners[x] for x in K])==sign(order)

words={}
for line in (path/'words.txt').read_text().splitlines():
    i,*v=line.split()
    assert int(i) not in words and all(len(t)==4 for t in v)
    words[int(i)]=[tuple(map(int,m)) for m in v]
assert sorted(words)==list(range(56))
for i,key in enumerate(keys):
    verify(key,words[i])
hist=Counter(map(len,words.values()))
assert max(hist)<=14
print('Verified all 56 keys, physical BTM word lengths',sorted(hist.items()))
