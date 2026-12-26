import numpy as np, itertools
exec(open('tq.py').read().split("def sample(n):")[0].replace("sys.argv[1]","'4000'").replace("len(sys.argv)>1","True"))
from tqproj2 import *
cc=T['cc']; one=T['c']; faces=[C[np.where(face==k)[0][0]] for k in range(6)]; print('faces',faces)
axis=[next(i for i in range(3) if p[i] in(0,3)) for p in faces]; print('axis of face',axis)
dens=np.exp(cc+one[:,None,:,None]+one[None,:,None,:])
def model(col,table,masks):
    q=max(col)+1; P=np.zeros((q,q,24,24)); n=np.zeros((q,q))
    for a in range(6):
        for b in range(6): w=4*(4-(a==b)); P[col[a],col[b]]+=w*dens[a,b]; n[col[a],col[b]]+=w
    L=np.log(np.maximum(P/n[:,:,None,None],1e-300)); perm=[iC[p] for p in cen]
    c,r=load(table); d=dict(zip(c.tolist(),r.tolist()))
    def en(ms):
        lab=np.ones((len(ms),24),int)
        for i,m in enumerate(ms):
            for j in range(24):
                if m>>j&1: lab[i,perm[j]]=0
        e=np.zeros(len(ms))
        for a in range(24):
            for b in range(a): e+=L[lab[:,a],lab[:,b],a,b]
        return e
    e=en(masks); ex=np.array([d[m] for m in masks]); print(table,'T_q: exact mean R %.5f ; pair model exp %.5f ; mean ln R %.4f vs %.4f ; corr of ln %.4f'%(ex.mean(),np.exp(e).mean(),np.log(ex).mean(),e.mean(),np.corrcoef(np.log(ex),e)[0,1]))
    rs=np.random.default_rng(1).choice(len(c),20000 if len(c)>20000 else len(c),replace=False); e=en(c[rs].tolist()); ex=r[rs]
    for lo,hi in ((-9,-.1),(-.1,0),(0,.1),(.1,.3),(.3,.6),(.6,9)):
        s=(e>=lo)&(e<hi); 
        if s.any(): print('   uniform classes with model ln in [%.1f,%.1f): %d  mean model %.4f  exact %.4f'%(lo,hi,s.sum(),np.exp(e[s]).mean(),ex[s].mean()))
model([0 if axis[k]==0 else 1 for k in range(6)],'CEN2',all3)
c,r=load('CEN1'); start=c[0]; col=[1]*6; f0=face[iC[cen[[j for j in range(24) if start>>j&1][0]]]]; col[f0]=0
model(col,'CEN1',four)
