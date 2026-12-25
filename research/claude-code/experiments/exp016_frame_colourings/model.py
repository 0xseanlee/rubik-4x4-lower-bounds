# geometric model: atoms = 24 corner stickers, 24 wings, 24 centres; layer turns as place permutations
import itertools, numpy as np
from collections import Counter
C=[-3,-1,1,3]
def rot(a,p):  # right-handed quarter turn about axis a
    b,c=(a+1)%3,(a+2)%3; q=list(p); q[b],q[c]=-p[c],p[b]; return tuple(q)
corn=[(p,n) for p in itertools.product((-3,3),repeat=3) for n in [tuple(int(i==a)*(1 if p[a]>0 else -1) for i in range(3)) for a in range(3)]]
wing=[p for p in itertools.product(C,repeat=3) if sum(abs(x)==3 for x in p)==2]
cent=[p for p in itertools.product(C,repeat=3) if sum(abs(x)==3 for x in p)==1]
atoms=[('c',)+x for x in corn]+[('w',p) for p in wing]+[('z',p) for p in cent]
idx={a:i for i,a in enumerate(atoms)}
def movea(at,a): return ('c',rot(a,at[1]),rot(a,at[2])) if at[0]=='c' else (at[0],rot(a,at[1]))
A=len(atoms); assert A==72
T=np.zeros((3,4,A),int)   # T[a,l][x]=place where atom at x goes
for a in range(3):
    for l in range(4):
        for x,at in enumerate(atoms): T[a,l,x]=idx[movea(at,a)] if at[1][a]==C[l] else x
W=np.stack([T[a,0][T[a,1][T[a,2][T[a,3]]]] for a in range(3)])
def pw(p,k):
    r=np.arange(A)
    for _ in range(k%4): r=p[r]
    return r
rots={tuple(range(A))}; fr=list(rots)
while fr:
    n=[]
    for r in fr:
        for a in range(3):
            s=tuple(W[a][list(r)])
            if s not in rots: rots.add(s); n.append(s)
    fr=n
rots=np.array(sorted(rots)); assert len(rots)==24
blocks={'BTM':[(i,j) for i in range(4) for j in range(i,4) if (i,j)!=(0,3)]}
blocks['SSTM']=[(i,i) for i in range(4)]; blocks['OBTM']=[(i,j) for (i,j) in blocks['BTM'] if i==0 or j==3]
def cost(metric):
    qs=(1,3) if metric=='SSQTM' else (1,2,3); bl=blocks['SSTM' if metric=='SSQTM' else metric]
    red=lambda v:tuple((x-v[0])%4 for x in v[1:])
    d={(0,0,0,0):0}; f=[(0,0,0,0)]
    while f:
        n=[]
        for v in f:
            for i,j in bl:
                for q in qs:
                    w=tuple((x+q)%4 if i<=l<=j else x for l,x in enumerate(v))
                    if w not in d: d[w]=d[v]+1; n.append(w)
        f=n
    out={}
    for v,c in d.items(): out[red(v)]=min(out.get(red(v),99),c)
    return out
# anchored axis elements: perm on atoms fixing corner 0 (layer 0)
def elems(metric):
    c=cost(metric); res=[]
    for a in range(3):
        L=[]
        for u,k in c.items():
            if k: L.append((k,pw(T[a,1],u[0])[pw(T[a,2],u[1])[pw(T[a,3],u[2])]]))
        res.append(L)
    return res
