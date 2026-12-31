import numpy as np, time, sys
from modelB import *
D=int(sys.argv[1]) if len(sys.argv)>1 else 35
kinds='WCK'; pms={k:perms(k) for k in kinds}
def pairdist(k1,k2):
    N=576; P=np.zeros((3,4,N,N),dtype=np.float64)
    for a in range(3):
        for (c,p),(c2,q) in zip(sylperm(pms[k1],a),sylperm(pms[k2],a)):
            j=(p[:,None]*24+q[None,:]).ravel(); np.add.at(P[a,c],(np.arange(N),j),1)
    I=np.eye(N); g=[[I,I,I]]; h=[[0,0,0]]; F=I.copy()
    lamb=1.0
    for j in range(1,D+1):
        hj=[]
        for b in range(3):
            M=np.zeros((N,N))
            for c in (1,2,3):
                if j>=c: M+=g[j-c][b]@P[b,c]
            hj.append(M)
        g.append([hj[1]+hj[2],hj[0]+hj[2],hj[0]+hj[1]]); h.append(hj); F+=sum(hj)
        if j>4: g[j-4]=None
    return F
t=time.time(); out={}
for k1,k2 in ('WW','WC','CC','WK','CK','KK'):
    F=pairdist(k1,k2); out[k1+k2]=F; print(k1+k2,'total %.8e'%F.sum(1)[5 if k1!=k2 else 1], time.time()-t,flush=True)
np.savez('pairsBTM_D%d.npz'%D,**out)
