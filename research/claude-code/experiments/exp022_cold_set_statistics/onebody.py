import numpy as np
from model import *
from scipy.optimize import linear_sum_assignment
D=35
def dist(kind,D=D):
    pm=perms(kind); n=24
    P=np.zeros((3,4,n,n))
    for a in range(3):
        for c,p in sylperm(pm,a): P[a,c][np.arange(n),p]+=1   # start->end
    g=np.zeros((D+1,3,n,n)); h=np.zeros((D+1,3,n,n)); f=np.zeros((D+1,n,n))
    g[0,:]=np.eye(n); f[0]=np.eye(n)
    for j in range(1,D+1):
        for b in range(3):
            for c in (1,2,3):
                if j>=c: h[j,b]+=g[j-c,b]@P[b,c]
        for a in range(3): g[j,a]=sum(h[j,b] for b in range(3) if b!=a)
        f[j]=h[j].sum(0)
    return f
if __name__=="__main__":
    for kind in 'WCK':
        f=dist(kind); F=f.sum(0); tot=F.sum(1)
        R=F/tot[0]*24
        print(kind,'total %.10e'%tot[0],'min R %.4f max R %.4f'%(R.min(),R.max()))
        L=np.log(R)
        if kind=='W':
            r,c=linear_sum_assignment(L); print(' wings: min sum log R (labelled assignment) %.4f'%L[r,c].sum(),' max %.4f'%-linear_sum_assignment(-L)[0].sum() if 0 else '')
            r2,c2=linear_sum_assignment(-L); print('   hottest',L[r2,c2].sum(),'std of sum approx',np.sqrt((L.var(1)).sum()))
        if kind=='C':
            face=[ (p.index(0) if 0 in p else 3+p.index(3)) for p in C]
            face=np.array([ [i for i in range(3) if p[i] in(0,3)][0]*2+(p[[i for i in range(3) if p[i] in(0,3)][0]]==3) for p in C])
            RR=np.zeros((24,24))
            for i in range(24): RR[i]=R[face==face[i]].mean(0)
            LL=np.log(RR); r,c=linear_sum_assignment(LL); print(' centres(colours): min sum log R %.4f'%LL[r,c].sum(), 'min R %.4f'%RR.min(),'std',np.sqrt(LL.var(1).sum()))
