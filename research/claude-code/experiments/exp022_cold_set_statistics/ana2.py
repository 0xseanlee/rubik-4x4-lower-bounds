import numpy as np, itertools
nf=11; keep=[0,1,2,3,4,5,7,8,9,10]
w=np.fromfile('w35.f32',dtype=np.float32).reshape(-1,nf)[:,keep].astype(float); u=np.fromfile('u.f32',dtype=np.float32).reshape(-1,nf)[:,keep].astype(float)
def feat(x,deg,idx):
    cols=[np.ones(len(x))]
    for k in range(1,deg+1):
        for c in itertools.combinations_with_replacement(idx,k): cols.append(np.prod(x[:,c],axis=1))
    return np.stack(cols,1)
def lam(Pw,Pu):
    n=len(Pw); Mw=Pw.T@Pw/n; Mu=Pu.T@Pu/len(Pu); e,V=np.linalg.eigh(Mu); W=V/np.sqrt(e); ev,X=np.linalg.eigh(W.T@Mw@W); return ev[0],W@X[:,0]
h=1000000
for deg,idx in ((1,range(10)),(2,range(10)),(3,[0,2,3,5])):
    A,B=feat(w[:h],deg,idx),feat(u[:h],deg,idx); l,q=lam(A,B); A2,B2=feat(w[-h:],deg,idx),feat(u[-h:],deg,idx); r=((A2@q)**2).mean()/((B2@q)**2).mean()
    print('deg',deg,'basis',A.shape[1],'train %.4f test %.4f'%(l,r),flush=True)
