# exact (float64) OBTM<=35 canonical word DP on k-subsets of 24 slots; independent of the MC code. P_w vs P_u for level sets of a pair energy
import numpy as np, itertools, sys, time
from math import comb
from model import *
kind=sys.argv[1]; setname=sys.argv[2]; D=35
pm=perms(kind); slots={'W':W,'C':C}[kind]
if setname=='opp': A0=[i for i,p in enumerate(C) if p[0] in (0,3)]          # x- and x+ centres
elif setname=='chir': 
    A0=[]
    for i,p in enumerate(W):
        d=[q for q in range(3) if p[q] in(1,2)][0]; b,c=(d+1)%3,(d+2)%3
        if (p[d]-1+(p[b]==3)+(p[c]==3))%2==0: A0.append(i)
k=len(A0); N=comb(24,k); B=np.array([[comb(n,r) for r in range(k+2)] for n in range(25)])
masks=np.array([sum(1<<i for i in c) for c in itertools.combinations(range(24),k)],dtype=np.int64) if N<3e6 else None
order=np.argsort(masks); masks=masks[order]
def permmask(P):
    out=np.zeros(N,dtype=np.int64)
    for i in range(24): out|=((masks>>i)&1)<<int(P[i])
    return np.searchsorted(masks,out).astype(np.int32)
def comp(a,ls):
    P=np.arange(24)
    for l in ls: P=pm[a,l][P]
    return P
t=time.time()
Bl={}
for a in range(3):
    for b,ls in enumerate(((3,),(2,3),(1,2,3))):
        P=comp(a,ls); inv=np.argsort(P); q=permmask(inv); Bl[a,b]=(q,q[q],q[q][q])   # pull-back indices
def blk(a,b,v): q1,q2,q3=Bl[a,b]; return v[q1]+v[q2]+v[q3]
z=np.zeros(N); f0=z.copy(); f0[np.searchsorted(masks,sum(1<<i for i in A0))]=1
g=[[f0,f0,f0]]; F=f0.copy()
# h_j^a = e1 g_{j-1} + e2 g_{j-2} + e3 g_{j-3},  e_i elementary symmetric in the three commuting block sums
E1=[];E2=[];E3=[]
def syl(a,v):
    b1=blk(a,0,v); b2=blk(a,1,v); b3=blk(a,2,v); b12=blk(a,0,b2); return b1+b2+b3, b12+blk(a,2,b1)+blk(a,2,b2), blk(a,2,b12)
S={}
for j in range(1,D+1):
    S[j-1]=[syl(a,g[j-1][a]) for a in range(3)]; h=[]
    for a in range(3):
        v=S[j-1][a][0].copy()
        if j>=2: v+=S[j-2][a][1]
        if j>=3: v+=S[j-3][a][2]
        h.append(v)
    g.append([h[1]+h[2],h[0]+h[2],h[0]+h[1]]); F+=h[0]+h[1]+h[2]; g[j-1]=None; S.pop(j-3,None)
R=F/F.sum()*N; print(kind,setname,'classes',N,'|L| %.10e'%F.sum(),'min R %.6f max R %.4f  time %.0fs'%(R.min(),R.max(),time.time()-t))
np.save('R_%s_%s.npy'%(kind,setname),R); np.save('masks_%s_%s.npy'%(kind,setname),masks)
