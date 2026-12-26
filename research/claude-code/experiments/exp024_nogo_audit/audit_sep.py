# Audit of Gemini's BARRIER_004(1): "separable phi = sum_i phi_i(pi_i(g)), Lipschitz <= 1  =>  max phi <= max_i diam(pi_i(G))"  (BTM, DBL anchored)
import numpy as np, itertools
from model import *
PM={k:perms(k) for k in 'WCK'}
def comp(kind,a,ls,e):
    P=np.arange(24)
    for l in ls:
        for _ in range(e): P=PM[kind][a,l][P]
    return P
moves=[]   # (outer?, axis, layers, power): all contiguous blocks of layers 1..3 (layer 0 anchored)
for a in range(3):
    for lo in (1,2,3):
        for hi in range(lo,4):
            for e in (1,2,3): moves.append((hi==3,a,tuple(range(lo,hi+1)),e))
def dist(kind,start,wo,wi,colour=False):
    """weighted distances of the orbit of a tuple (labelled) or a set (colour=True); wo/wi = integer weights of outer-type / inner-slice moves"""
    P=[(wo if m[0] else wi,comp(kind,*m[1:])) for m in moves]; canon=(lambda t:tuple(sorted(t))) if colour else (lambda t:t)
    d={canon(tuple(start)):0}; buckets={0:[canon(tuple(start))]}; c=0
    while buckets:
        c=min(buckets); L=buckets.pop(c)
        for x in L:
            if d[x]<c: continue
            for w,p in P:
                y=canon(tuple(int(p[i]) for i in x))
                if d.get(y,1<<30)>c+w: d[y]=c+w; buckets.setdefault(c+w,[]).append(y)
    v=np.array(list(d.values())); return len(d),int(v.max())
kx=[i for i,s in enumerate(Kst) if s[1][0]==0 and s[0]!=(0,0,0)]
corn={k:dist('K',kx[-k:],1,1) for k in (1,2,3)}; print('corner cubies k: (states, BTM diam)',corn)
def comb_rows(name,kind,start,colour):
    n,b=dist(kind,start,1,1,colour); _,o2=dist(kind,start,1,2,colour); print('%-28s states %6d  diam(outer1,inner1)=%d  diam(outer1,inner2)=%d'%(name,n,b,o2),flush=True); return name,b,o2
faceC=[i for i,p in enumerate(C) if p[0]==3]; rows=[]
rows.append(comb_rows('1 wing','W',[W.index((3,3,1))],False)); rows.append(comb_rows('2 wings (dedge)','W',[W.index((3,3,1)),W.index((3,3,2))],False)); rows.append(comb_rows('2 wings (far)','W',[W.index((3,3,1)),W.index((0,0,2))],False)); 
rows.append(comb_rows('2 centres labelled','C',faceC[:2],False)); rows.append(comb_rows('4 centres of one face (set)','C',faceC,True))
rows.append(comb_rows('3 wings','W',[W.index((3,3,1)),W.index((3,3,2)),W.index((0,3,1))],False))
for name,b,o2 in rows:
    for k,(n,dk) in corn.items():
        v=(dk+o2)/2; 
        if v>max(b,dk): print('COUNTEREXAMPLE: phi = (d_K + d_2)/2 with K = %d corner cubies (diam %d), pi_2 = %s (BTM diam %d): max phi = %.1f > max diam = %d'%(k,dk,name,b,v,max(b,dk)))
