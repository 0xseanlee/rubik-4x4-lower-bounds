import numpy as np, itertools
def rot(a,p):
    b,c=(a+1)%3,(a+2)%3
    q=list(p); q[b]=3-p[c]; q[c]=p[b]; return tuple(q)
cub=[p for p in itertools.product(range(4),repeat=3)]
def nex(p): return sum(x in(0,3) for x in p)
W=[p for p in cub if nex(p)==2]; C=[p for p in cub if nex(p)==1]; K=[p for p in cub if nex(p)==3]
# corners with orientation: (cubie, facelet axis) 24 stickers; track sticker 'normal axis' as position+dir
def dirrot(a,d): # d = (axis,sign)
    ax,s=d
    b,c=(a+1)%3,(a+2)%3
    if ax==a: return d
    if ax==b: return (c,s)
    return (b,-s)
# position of piece moves p[b]->new[c], p[c]->3- -> new[b]; consistent with dirrot
Kst=[(p,(ax,1 if p[ax]==3 else -1)) for p in K for ax in range(3)]
iW={p:i for i,p in enumerate(W)}; iC={p:i for i,p in enumerate(C)}; iK={s:i for i,s in enumerate(Kst)}
def perms(kind):
    n=24; out={}
    for a in range(3):
        for l in range(4):
            P=np.arange(n)
            if kind=='W':
                for p in W:
                    if p[a]==l: P[iW[p]]=iW[rot(a,p)]
            elif kind=='C':
                for p in C:
                    if p[a]==l: P[iC[p]]=iC[rot(a,p)]
            else:
                for s in Kst:
                    if s[0][a]==l: P[iK[s]]=iK[(rot(a,s[0]),dirrot(a,s[1]))]
            out[a,l]=P
    return out
def pw(P,k):
    Q=np.arange(len(P))
    for _ in range(k): Q=P[Q]
    return Q
def _bfs():
    c={(0,0,0):0}; q=[(0,0,0)]
    for s in q:
        for lo in range(3):
            for hi in range(lo,3):
                for e in (1,2,3):
                    t=list(s)
                    for l in range(lo,hi+1): t[l]=(t[l]+e)%4
                    t=tuple(t)
                    if t not in c: c[t]=c[s]+1; q.append(t)
    return c
_c=_bfs()
def cost(t): return _c[tuple(t)]
Ts=[t for t in itertools.product(range(4),repeat=3) if t!=(0,0,0)]
def sylperm(pm,a):
    """list of (cost, perm slot->slot) for t=(t1,t2,t3) layers 1,2,3"""
    r=[]
    for t in Ts:
        P=np.arange(24)
        for l in (1,2,3): P=pw(pm[a,l],t[l-1])[P]
        r.append((cost(t),P))
    return r
def lang(D):
    s=[0]*(D+1); 
    return s
