# single-piece and pair statistics at the critical depth, for different anchors (anchor = layer per axis that is never turned)
import sys, numpy as np
from model import *
N=7401196841564901869874093974498574336000000000
def elems_anchor(metric, lay):
    c=cost(metric); res=[]
    for a in range(3):
        L=[]; l=lay[a]; others=[j for j in range(4) if j!=l]
        for u,k in c.items():
            if not k: continue
            v=(0,)+u; p=np.arange(A)
            for j in others: p=pw(T[a,j],(v[j]-v[l])%4)[p]
            L.append((k,p))
        res.append(L)
    return res
def dist1(metric,d,lay,starts):
    E=elems_anchor(metric,lay); n=len(starts); mc=max(k for k,_ in E[0])
    d0=np.zeros((n,A)); 
    for i,x in enumerate(starts): d0[i,x]=1
    av=[[d0,d0,d0]]; tot=d0.copy(); cw=1.; cnt=[[1.,1.,1.]]
    inv=[[np.argsort(p) for k,p in E[a]] for a in range(3)]
    for m in range(1,d+1):
        e=[];ce=[]
        for a in range(3):
            s=np.zeros_like(d0); c=0
            for (k,p),ip in zip(E[a],inv[a]):
                if k<=m: s+=av[m-k][a][:,ip]; c+=cnt[m-k][a]
            e.append(s);ce.append(c)
        av.append([e[1]+e[2],e[0]+e[2],e[0]+e[1]]); cnt.append([ce[1]+ce[2],ce[0]+ce[2],ce[0]+ce[1]])
        tot+=sum(e); cw+=sum(ce)
    return tot/cw, cw
if __name__=="__main__":
 metric=sys.argv[1]; d=int(sys.argv[2])
 for name,lay in [('corner(0,0,0)',(0,0,0)),('wing(0,0,1)',(0,0,1)),('centre(0,1,1)',(0,1,1)),('none-like(1,1,1)',(1,1,1))]:
     P,cw=dist1(metric,d,lay,list(range(A)))
     print(name,'words/N %.5f'%(cw/N))
     for t,rg in (('corner sticker',range(24)),('wing',range(24,48)),('centre',range(48,72))):
         mins=[P[x,list(rg)].min()*24 for x in rg]; i=int(np.argmin(mins))
         print('   %-15s min density %.4f (piece %d)  mean of per-piece min %.4f'%(t,min(mins),list(rg)[i],np.mean(mins)))
