# pair-model coldness of a colouring quotient WITHOUT anchor information: labels for wings and centres; relation tables averaged over rotations automatically
import numpy as np, sys, itertools
from model import *
Z=np.load('pairs_D35.npz'); tot=Z['WC'].sum(1)[0]
fax=np.array([[i for i in range(3) if p[i] in(0,3)][0] for p in C]); fs=np.array([[2*i+(p[i]==3) for i in range(3) if p[i] in(0,3)][0] for p in C])
WWr=(Z['WW']/tot).reshape(24,24,24,24)*552; WCr=(Z['WC']/tot).reshape(24,24,24,24)*576; CCr=(Z['CC']/tot).reshape(24,24,24,24)*552
def _rots():
    import itertools as it
    G={ (tuple(range(24)),tuple(range(24))) }; gens=[]
    from model import perms as pf
    pW,pC=pf('W'),pf('C')
    for a in range(3):
        a1=np.arange(24);a2=np.arange(24)
        for l in range(4): a1=pW[a,l][a1]; a2=pC[a,l][a2]
        gens.append((a1,a2))
    q=list(G)
    for g in q:
        for x,y in gens:
            n=(tuple(x[list(g[0])]),tuple(y[list(g[1])]))
            if n not in G: G.add(n); q.append(n)
    return [(np.array(a),np.array(b)) for a,b in q]
RT=_rots(); assert len(RT)==24
def ra(R,t1,t2): return sum(R[:,:,r[t1]][:,:,:,r[t2]] for r in RT)/24
WWr=ra(WWr,0,0); WCr=ra(WCr,0,1); CCr=ra(CCr,1,1)
def coarse(R,la,lb,same):
    ka=sorted(set(la)); kb=sorted(set(lb)); out=np.zeros((len(ka),len(kb),24,24))
    for a,x in enumerate(ka):
        for b,y in enumerate(kb):
            I=[(i,j) for i in range(24) for j in range(24) if la[i]==x and lb[j]==y and not(same and i==j)]
            out[a,b]=np.mean([R[i,j] for i,j in I],0)
    return out
def rotavg(R): return R
rng=np.random.default_rng(0)
def run(wl,cl,its=60000,reps=4):
    # state: label at each slot
    LW=np.log(np.maximum(coarse(WWr,wl,wl,True),1e-9)); LC=np.log(np.maximum(coarse(CCr,cl,cl,True),1e-9)); LX=np.log(coarse(WCr,wl,cl,False))
    ki={k:i for i,k in enumerate(sorted(set(wl)))}; kc={k:i for i,k in enumerate(sorted(set(cl)))}
    w0=np.array([ki[x] for x in wl]); c0=np.array([kc[x] for x in cl]); s=np.arange(24)
    for A in (LW,LC):
        for q in s: A[:,:,q,q]=0
    def tot_(w,c): return LW[w[:,None],w[None],s[:,None],s[None]].sum()/2+LC[c[:,None],c[None],s[:,None],s[None]].sum()/2+LX[w[:,None],c[None],s[:,None],s[None]].sum()
    def eW(w,c,p,l): return LW[l,w,p,s].sum()-LW[l,w[p],p,p]+LX[l,c,p,s].sum()
    def eC(w,c,p,l): return LC[l,c,p,s].sum()-LC[l,c[p],p,p]+LX[w,l,s,p].sum()
    base=[tot_(rng.permutation(w0),rng.permutation(c0)) for _ in range(3000)]; best=9
    for _ in range(reps):
        w=rng.permutation(w0); c=rng.permutation(c0); e=tot_(w,c)
        for it in range(its):
            T=.08*(5e-3)**(it/its); arr,ef,L=(w,eW,LW) if (rng.random()<.5 and len(ki)>1) or len(kc)==1 else (c,eC,LC)
            p,q=rng.integers(24,size=2); a,b=arr[p],arr[q]
            if a==b: continue
            o=ef(w,c,p,a)+ef(w,c,q,b)-L[a,b,p,q]; arr[p],arr[q]=b,a; n=ef(w,c,p,b)+ef(w,c,q,a)-L[b,a,p,q]
            if n>o and rng.random()>=np.exp((o-n)/T): arr[p],arr[q]=a,b
        best=min(best,tot_(w,c))
    from math import factorial as F; idx=1
    for l in (w0,c0):
        m=F(24)
        for x in np.bincount(l): m//=F(int(x))
        idx*=m
    return idx,np.std(base),best
one=[0]*24; ax=list(fax); face=list(fs)
wax=[[i for i in range(3) if p[i] in(1,2)][0] for p in W]   # edge direction axis of a wing slot
def wface(p): return p
chir=[]
for p in W:
    d=[i for i in range(3) if p[i] in(1,2)][0]; b,cc=(d+1)%3,(d+2)%3; chir.append((p[d]-1+(p[b]==3)+(p[cc]==3))%2)
if __name__=="__main__":
    tests={'C axis3':(one,ax),'C faces6':(one,face),'C {x-,x+},rest':(one,[f if f<2 else 9 for f in fs]),'C x|rest':(one,[a==0 for a in fax]),'C x-,x+,y,z':(one,[f if f<2 else 2+a for f,a in zip(fs,fax)]),
     'W axis3':(wax,one),'W chir2':(chir,one),'W axis3 chir':([a*2+c for a,c in zip(wax,chir)],one),'W chir x C axis3':(chir,ax),'W chir x C faces':(chir,face),'W axis3 x C axis3':(wax,ax)}
    for n,(a,b) in tests.items():
        i,sd,m=run(a,b); print('%-20s index %.3e  sd %.4f  min logR %.4f -> R %.4f  ratio@35 %.4f'%(n,i,sd,m,np.exp(m),np.exp(m)*2.2571142498),flush=True)
