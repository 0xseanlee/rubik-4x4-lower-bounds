import numpy as np, itertools
R={m:{k:np.loadtxt('r_%s.%s'%(m,k)) for k in ('K','c4','w2','w3')} for m in ('OBTM','BTM')}
def cap(m,ks):
    L=[R[m][k] for k in ks]
    return min((float(np.max([l[t] for l,t in zip(L,ts)],0).sum()),ts) for ts in itertools.product(*[range(len(l)) for l in L]))
for m in R:
    for ks in (('w2','w3'),('w2','w3','c4'),('K','w2','w3','c4')): v,t=cap(m,ks); print(m,ks,'cap %.3f'%v,'t =',t)
print('BTM potentials: the 27 OBTM block moves are BTM moves of cost 1, so the OBTM caps are also valid caps for BTM.')
