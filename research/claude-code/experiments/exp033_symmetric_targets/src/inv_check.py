# Checks of pairdens.py and selfsym.py: corner chirality on random words, membership of self-symmetric words in T, brute-force count, parities.
# usage: python3 inv_check.py energy_D35.bin
import numpy as np, sys
from inv_pairdens import *
from model import perms, sylperm, Ts
S1={'W':perms('W'),'C':perms('C'),'K':perms('K')}
SY=[(a,t,c1,Pw,Pc,Pk) for a in range(3) for t,(c1,Pw),(c2,Pc),(c3,Pk) in zip(Ts,sylperm(S1['W'],a),sylperm(S1['C'],a),sylperm(S1['K'],a))]
def par(p):
    p=list(p); s=0; seen=[0]*len(p)
    for i in range(len(p)):
        if not seen[i]:
            j=i;l=0
            while not seen[j]: seen[j]=1;j=p[j];l+=1
            s+=l-1
    return s%2
def cpar(q): return par([cid[Kst[q[stick[a][0]]][0]] for a in range(8)])
def inT(w,cs,q):          # cs: slot of each centre piece; colour at slot
    col=np.empty(24,int); col[cs]=face
    return [n for n,(tw,tc,tk) in M.items() if (w[Iw]==tw[w]).all() and (q[Ik]==tk[q]).all() and (col[tc]==opp[col]).all()]
# 1. chirality on random words
r=np.random.default_rng(5); ok=0
for _ in range(300):
    w=np.arange(24); c=np.arange(24); q=np.arange(24); la=-1
    for _ in range(12):
        while True:
            x=SY[r.integers(len(SY))]
            if x[0]!=la: break
        la=x[0]; w=x[3][w]; c=x[4][c]; q=x[5][q]
    for a in range(8):
        im=[q[s] for s in CY[a]]; b=[b for b in range(8) if im[0] in CY[b]][0]; i=CY[b].index(im[0]); assert im==[CY[b][(i+j)%3] for j in range(3)]
    assert list(q[stick[o]])==stick[o]; ok+=1
print('chirality and fixed corner: ok on',ok,'random words')
# 2. brute force: all words of cost <= 4 that end in T, by cost and parity class, against the self-symmetric count 3,27,117,654
cnt={}; ss=0
def rec(w,c,q,la,cst):
    if cst>0:
        t=inT(w,c,q)
        if t: k=(cst,cpar(q),par(w)); cnt[k]=cnt.get(k,0)+1
    for a,t,c1,Pw,Pc,Pk in SY:
        if a!=la and cst+c1<=4: rec(Pw[w],Pc[c],Pk[q],a,cst+c1)
rec(np.arange(24),np.arange(24),np.arange(24),-1,0)
print('words that end in T: (cost, corner parity, wing parity): number'); print(cnt)
# 3. sampled members really are in T, parity classes, density by class
v={}
for name in STR:
    for _ in range(3000):
        w,c,q=sampleT(name); tw,tc,tk=M[name]
        assert (w[Iw]==tw[w]).all() and (q[Ik]==tk[q]).all() and (c[tc]==opp[c]).all() and sorted(c)==sorted(np.repeat(range(6),4))
        v.setdefault((cpar(q),par(w)),[]).append(L(w,c,q))
for k in sorted(v): e=np.exp(v[k]); print('parities',k,'n',len(e),'pair-level density %.3f +- %.3f'%(e.mean(),e.std()/len(e)**.5))
