import numpy as np, itertools, sys
from model import C,W as WL
N=7401196841564901869874093974498574336000000000.; L35=1.670534685657830551440437371453703807896410592e46; rho=L35/N
cen=[p for p in itertools.product(range(4),repeat=3) if sum(c in(0,3) for c in p)==1]
wid=[p for p in itertools.product(range(4),repeat=3) if sum(c in(0,3) for c in p)==2]
sg=lambda p:(p[2],p[0],p[1])
def orbs(L):
    ix={p:i for i,p in enumerate(L)}; seen=set(); o=[]
    for i,p in enumerate(L):
        if i in seen: continue
        t=[i,ix[sg(p)],ix[sg(sg(p))]]; seen|=set(t); o.append(t)
    return o
def load(q):
    f=open('tab_%s.bin'%q,'rb'); n=np.fromfile(f,np.int32,1)[0]; c=np.fromfile(f,np.int32,n); u=np.fromfile(f,np.float64,n); return c,u*n/L35
OC=orbs(cen); OW=orbs(wid)
def rep(q,masks):
    c,r=load(q); d=dict(zip(c.tolist(),r.tolist())); v=np.array([d[m] for m in masks]); print(q,'classes',len(c),'mean R %.9f min %.6f'%(r.mean(),r.min()),'| T_q classes',len(v),'mean R %.5f (rho x = %.4f) min %.4f max %.4f median %.4f'%(v.mean(),v.mean()*rho,v.min(),v.max(),np.median(v))); return v
all3=[sum(1<<o[j] for o,j in zip(OC,t)) for t in itertools.product(range(3),repeat=8)]
four=[sum(1<<OC[k][j] for k,j in zip(S,t)) for S in itertools.combinations(range(8),4) for t in itertools.product(range(3),repeat=4)]
w3=[sum(1<<o[j] for o,j in zip(OW,t)) for t in itertools.product(range(3),repeat=8)]
if __name__=='__main__':
    for q,m in (('CEN1',four),('CEN2',all3),('WING8',w3)):
        if q in sys.argv[1:]: rep(q,m)
