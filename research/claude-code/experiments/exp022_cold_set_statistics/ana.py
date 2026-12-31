import numpy as np, sys, itertools
s=np.load('feats_s.npy'); nf=len(s)
w=np.fromfile(sys.argv[1] if len(sys.argv)>1 else 'w35.f32',dtype=np.float32).reshape(-1,nf).astype(float); u=np.fromfile('u.f32',dtype=np.float32).reshape(-1,nf).astype(float)
print('uniform mean',u.mean(0).round(3),'var',u.var(0).round(3)); print('words mean',w.mean(0).round(4)); print('s         ',s.round(4))
print('skew(u)',((u**3).mean(0)).round(2),'kurt',((u**4).mean(0)).round(2))
lw,lu=w@s,u@s; print('ell sd u',lu.std(),'mean w',lw.mean())
qs=np.quantile(lu,[0,1e-5,1e-4,1e-3,3e-3,.01,.03,.1,.3,.5,.7,.9,.99,1])
hu=np.histogram(lu,qs)[0]; hw=np.histogram(lw,qs)[0]
for a,b,x,y in zip(qs[:-1],qs[1:],hu,hw): print('ell in [%.3f,%.3f] n_u=%d n_w=%d ratio %.4f +- %.4f'%(a,b,x,y,y/x,(y/x)*np.sqrt(1/max(y,1)+1/x)))
def lam(Pw,Pu):
    n=len(Pw); Mw=Pw.T@Pw/n; Mu=Pu.T@Pu/len(Pu); e,V=np.linalg.eigh(Mu); W=V/np.sqrt(e); A=W.T@Mw@W; ev,X=np.linalg.eigh(A); return ev[0],W@X[:,0]
def poly(x,k): return np.vander(x/lu.std(),k+1)
print('1-D ell: lam_min deg1..7',[round(lam(poly(lw,k),poly(lu,k))[0],4) for k in range(1,8)])
h=len(w)//2
def feat(x,deg,idx):
    cols=[np.ones(len(x))]
    for k in range(1,deg+1):
        for c in itertools.combinations_with_replacement(idx,k): cols.append(np.prod(x[:,c],axis=1))
    return np.stack(cols,1)
for deg,idx in ((1,range(nf)),(2,range(nf)),(2,[0,2,3,5,6]),(3,[0,2,3,5,6])):
    A,B=feat(w[:h],deg,idx),feat(u[:h],deg,idx); l,q=lam(A,B)
    A2,B2=feat(w[h:],deg,idx),feat(u[h:],deg,idx); r=((A2@q)**2).mean()/((B2@q)**2).mean()
    print('multi deg',deg,'features',len(list(idx)),'basis',A.shape[1],'train %.4f test %.4f'%(l,r))
