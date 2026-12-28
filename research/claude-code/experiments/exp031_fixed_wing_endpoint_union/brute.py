# brute-force check of the class recursion for small budgets (no corner condition): enumerate canonical words, group them by class
import itertools,sys
from modelB import cost
Ts=[t for t in itertools.product(range(4),repeat=3) if any(t)]
syl=[(a,t,cost(t)) for a in range(3) for t in Ts]
DM=int(sys.argv[1]); best={}
def rec(last,c,cls,ph):
    key=cls+(ph,); b=best.get(key)
    if b is None or c<b: best[key]=c
    for a,t,k in syl:
        if a==last or c+k>DM: continue
        if t[2]==0:
            q=list(ph); q[2*a]=(q[2*a]+t[0])%4; q[2*a+1]=(q[2*a+1]+t[1])%4; rec(a,c+k,cls,tuple(q))
        else: rec(a,c+k,cls+(ph,(a,t)),(0,)*6)
rec(3,0,(),(0,)*6)
from collections import Counter
h=Counter(best.values()); print('brute force, classes by minimal cost:',[h[i] for i in range(DM+1)])
# recursion
G={('d'):[1,9,249,1071,1578,972,216],('s'):[0,18,93,1116,1681,972,216],('e'):[1,18,255,1062,1572,972,216],('w'):None}
n=[0,9,37,2]  # C syllables per axis by cost
# gap spectrum without any restriction (words with no C syllable)
f=[0]*(DM+1); out=[0]*(DM+1)
for c in range(1,DM+1):
    t=0
    for k in range(1,min(3,c)+1):
        for g in range(0,min(6,c-k)+1):
            r=c-k-g
            t+=n[k]*(G['e'][g] if r==0 else G['s'][g]*f[r]/3+G['d'][g]*2*f[r]/3)
    f[c]=3*t
print('recursion, classes with a C syllable:',[round(sum(f[c-g]*G['e'][g] for g in range(0,min(6,c)+1))) for c in range(DM+1)])
nc=Counter(v for k,v in best.items() if len(k)>1); print('brute force, classes with a C syllable:',[nc[i] for i in range(DM+1)])
