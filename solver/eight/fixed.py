"""Standalone geometry in the published P2 order, cross-checked by ../bt49/geometry.py."""
from itertools import product
if not __debug__:
    raise RuntimeError("Assertions required")
def read(s):
    return [tuple(map(int,t)) for t in s.split()]
c=read('131 231 232 132 102 202 201 101 123 223 213 113 220 120 110 210 322 321 311 312 021 022 012 011')
w=read('133 031 230 332 100 002 203 301 013 020 310 323 233 032 130 331 200 001 103 302 023 010 320 313')
for n,L in enumerate([c,w],1):
    assert len(L)==24 and set(L)=={x for x in product(range(4),repeat=3) if sum(v in (0,3) for v in x)==n}
for a,f in enumerate([0xff0000,255,0xff00]):
    assert f==sum(1<<i for i,x in enumerate(c) if x[a] in (0,3))
def turn(L,a,l,t):
    p=[]
    for x in L:
        y=list(x)
        if x[a] in l:
            i,j=(a+1)%3,(a+2)%3
            for _ in range(t):
                y[i],y[j]=3-y[j],y[i]
        p.append(L.index(tuple(y)))
    assert sorted(p)==list(range(24))
    return p
def odd(p):
    return sum(x>y for i,x in enumerate(p) for y in p[i+1:])%2
def orbit(L,s):
    q=[s]
    for x in q:
        for a in range(3):
            for i in range(4):
                for j in range(i,min(i+3,4)):
                    for t in ((1,2,3) if a!=0 and i==j and i in (0,3) else (2,)):
                        p=turn(L,a,range(i,j+1),t)
                        y=sum(1<<k for i,k in enumerate(p) if x>>i&1)
                        if y not in q:q.append(y)
    return set(q)
assert sum(orbit(w,1))==4095
splits=orbit(c,sum(1<<i for i,x in enumerate(c) if x[0]==3))
masks=sorted({min(v,0xff0000^v)>>16 for v in splits})
assert len(splits)==12 and masks==[15,51,60,90,102,105]
print(*masks)
for a in range(3):
    p=turn(w,a,range(4),1)
    assert not odd(p)
    print(*turn(c,a,range(4),1),*p)
for a in range(3):
    for l in ((0,),(1,),(2,),(3,),(2,3),(1,2)):
        for t in (1,2,3):
            p=turn(w,a,l,t)
            print(0,odd(p),*turn(c,a,l,t),*p)
