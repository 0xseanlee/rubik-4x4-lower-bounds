"""Even q-s spellings, through cost 36, at every anchored corner target."""
from collections import Counter
from math import factorial
import sys

if not __debug__:
    raise RuntimeError("Assertions required")
gens=[(i,t) for i in range(4) for t in (-1,1)]
start=(0,0,0,0)
dist={start:0}
q=[start]
for x in q:
    for i,t in gens:
        y=tuple((v+t*((j==i)-(i==0)))%4 for j,v in enumerate(x))
        if y not in dist:
            dist[y]=dist[x]+1
            q.append(y)
assert len(q)==64 and max(dist.values())==4
assert all(sum(x)%2==v%2 for x,v in dist.items())
h=Counter((v,x[3]) for x,v in dist.items() if v)
for k in range(1,5):
    assert h[k,1]==h[k,3]
    print(k,*(h[k,r] for r in range(4)))
G=[tuple(map(int,l.split())) for l in sys.stdin]
rank,mult,E,plus,minus,half,other1,other2=zip(*G)
assert len(G)==232212 and sum(E)==E[0]==1 and sum(mult)==3*3674160
zero=[0]*len(G)
p=[E,zero,zero,zero]
even=list(E)
total=[1]
for d in range(1,37):
    w=zero
    s=0
    for k in range(1,min(d,4)+1):
        t=p[(d-k)%4]
        a,b,c=h[k,0],h[k,1],h[k,2]
        w=[v+a*u+b*(t[i]+t[j])+c*t[m] for v,u,i,j,m in zip(w,t,plus,minus,half)]
        s+=(a+2*b+c)*total[d-k]*(3 if d==k else 2)
    total.append(s)
    side=[w[j]+w[k] for j,k in zip(other1,other2)]
    p[d%4]=side
    if d%2==0:
        even=[x+y+z for x,y,z in zip(even,w,side)]
F=factorial(24)**2//factorial(4)**6//2
assert sum(v*m for v,m in zip(even,mult))==3*sum(total[::2])
print('half fiber',F,'all even words',sum(total[::2]))
mn=min(even)
print('minimum',mn,'rank',rank[even.index(mn)])
for t in (123080,310237):
    v,={x for r,x in zip(rank,even) if r==t}
    print('rank',t,'words',v,'shortfall',F-v)
missing=sum(m*max(F-v,0) for m,v in zip(mult,even))
deficient=sum(m for m,v in zip(mult,even) if v<F)
assert missing%3==deficient%3==0
print('deficient',deficient//3,'missing',missing//3)
