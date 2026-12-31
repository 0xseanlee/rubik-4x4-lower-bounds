import sys, numpy as np, itertools
from anchor import dist1
metric=sys.argv[1]; d=int(sys.argv[2])
P,cw=dist1(metric,d,(0,0,0),list(range(24,48)))
D=24*P[:,24:48]-1
np.save(f'D_{metric}_{d}.npy',D)
u,s,vt=np.linalg.svd(D); print('singular values',np.round(s[:8],4))
# first-order optimum of s^T D t /12 over balanced +-1 vectors (exhaustive over A, t optimal given s)
best=(9,None,None)
idx=np.arange(24)
for A in itertools.combinations(range(24),12):
    sv=-np.ones(24); sv[list(A)]=1
    col=sv@D/12          # contribution of target place j if j in B: col[j]; t_j=+1 for j in B
    o=np.sort(col); val=o[:12].sum()-o[12:].sum()
    if val<best[0]: best=(val,A,np.argsort(col)[:12])
print('first-order min log density (12+12):',round(best[0],4),'A',best[1],'B',sorted(best[2].tolist()))
