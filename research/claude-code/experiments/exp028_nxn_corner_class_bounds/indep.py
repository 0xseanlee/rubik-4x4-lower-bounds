"""Second, independent computation of the corner-class word counts (no code shared with cls.cpp / exact.cpp / gens.py).
* Per-axis tables come from a breadth-first search over the actual layer turns of the n-cube, modulo turning all layers together.
* Corner states are tuples (piece at each slot, twist) built from 3x3 rotation matrices; the state list comes from closure under the three far-face quarter turns.
* Counting: A_a(j,s) = words of exact cost j whose last syllable is on axis a, propagated forwards (push), modulo one 31-bit prime.
Prints the count for the class of a target given as a word in far-face quarter turns, so the class numbering of the other program is not needed.
usage: indep.py n metric D prime"""
import sys, numpy as np, itertools, time
n,metric,D,p=int(sys.argv[1]),sys.argv[2],int(sys.argv[3]),int(sys.argv[4]); t0=time.time()
# --- per-axis syllables by BFS on exponent vectors
gens=[]
for l in range(n):
    for h in range(l,n):
        if h-l+1==n: continue
        if metric.startswith('SS') and h!=l: continue
        for t in ((1,3) if 'Q' in metric else (1,2,3)):
            gens.append([t if l<=i<=h else 0 for i in range(n)])
norm=lambda e: tuple((x-e[0])%4 for x in e)
dist={tuple([0]*n):0}; fr=list(dist)
while fr:
    nf=[]
    for u in fr:
        for g in gens:
            v=norm([a+b for a,b in zip(u,g)])
            if v not in dist: dist[v]=dist[u]+1; nf.append(v)
    fr=nf
assert len(dist)==4**(n-1); L=max(dist.values()); K=np.zeros((L+1,4),dtype=np.int64)
for v,c in dist.items():
    if c: K[c,v[-1]]+=1
# --- corner states: slot coordinates in {0,1}^3; piece i has home slot i; orientation = image of its x-axis sticker direction (axis index)
slots=list(itertools.product((0,1),repeat=3)); si={s:i for i,s in enumerate(slots)}
def turn(a):                         # quarter turn of the face x_a=1 : slot map and axis map
    b,c=(a+1)%3,(a+2)%3; sm=list(range(8))
    for s in slots:
        if s[a]==1: r=list(s); r[b],r[c]=1-s[c],s[b]; sm[si[s]]=si[tuple(r)]
    ax=[0,1,2]; ax[b],ax[c]=c,b
    return sm,ax,[s[a]==1 for s in slots]
T=[turn(a) for a in range(3)]
# state row: loc[piece], ori[piece] (axis carrying the piece's x-axis sticker). Encode as base-24 digits loc*3+ori
start=np.array([[3*i for i in range(8)]],dtype=np.int64)
maps=[]
for sm,ax,mv in T:
    m=np.empty(24,dtype=np.int64)
    for s in range(8):
        for o in range(3): m[3*s+o]=(3*sm[s]+ax[o]) if mv[s] else 3*s+o
    maps.append(m)
pw=24**np.arange(8,dtype=np.int64); key=lambda X:(X*pw).sum(1)
allk=key(start); fr=start; states=[start]
while len(fr):
    Y=np.concatenate([m[fr] for m in maps]); k=key(Y); k,i=np.unique(k,return_index=True); Y=Y[i]
    new=~np.isin(k,allk,assume_unique=True); fr=Y[new]; allk=np.union1d(allk,k[new]); 
    if len(fr): states.append(fr)
X=np.concatenate(states); k=key(X); o=np.argsort(k); X=X[o]; k=k[o]; assert len(k)==3674160
nx=[np.searchsorted(k,key(m[X])).astype(np.int32) for m in maps]
s0=int(np.searchsorted(k,key(start)[0])); print('states',len(k),'syllable table',K.tolist(),'%.0fs'%(time.time()-t0),flush=True)
inv=[]                               # s = pre[a][r][t]: the state from which a turn by r leads to t
for a in range(3):
    e=np.arange(len(k),dtype=np.int32); i1=np.empty_like(e); i1[nx[a]]=e; inv.append([e,i1,i1[i1],i1[i1[i1]]])
del X
V=len(k); A=[np.zeros((3,V),dtype=np.int64) for _ in range(L+1)]; Tm=np.zeros(V,dtype=np.int64); Tm[s0]=1; hist={0:[None]*3}
O=[[None]*3 for _ in range(D+1)]
first=np.zeros(V,dtype=np.int64); first[s0]=1
for a in range(3): O[0][a]=first
for j in range(1,D+1):
    E=[]
    for a in range(3):
        acc=np.zeros(V,dtype=np.int64)
        for r in range(4):
            w=np.zeros(V,dtype=np.int64)
            for c in range(1,min(j,L)+1):
                if K[c,r]: w+=K[c,r]*O[j-c][a]
            acc+=(w%p)[inv[a][r]]
        E.append(acc%p)
    S=(E[0]+E[1]+E[2])%p; Tm=(Tm+S)%p
    for a in range(3): O[j][a]=(S-E[a])%p
    if j>=L: O[j-L]=[None]*3
print('total mod p',int(Tm.sum()%p)); np.save(f'indep_{metric}{n}_{D}_{p}.npy',Tm)
u,c=np.unique(Tm,return_counts=True); print('prime',p,'done %.0fs'%(time.time()-t0),'distinct residues',len(u),flush=True)
