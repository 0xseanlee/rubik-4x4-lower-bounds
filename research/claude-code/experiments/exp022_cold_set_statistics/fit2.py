import numpy as np
nc=17; w=np.fromfile('tr_w.f32',dtype=np.float32).reshape(-1,nc).astype(float); u=np.fromfile('tr_u.f32',dtype=np.float32).reshape(-1,nc).astype(float); N=2e7; th=.443043
cols=[1,2,3,4,6,7,8,9,10,11,13,14,15,16]
def phi(x):
    z=np.column_stack([x[:,cols],x[:,0]]); q=[np.ones(len(z))]+[z[:,i] for i in range(z.shape[1])]; m=z.shape[1]
    q+=[z[:,i]*z[:,j] for i in range(m-1) for j in range(i,m-1)]; return np.column_stack(q)
Xw,Xu=phi(w),phi(u); sc=np.sqrt((Xu**2).mean(0)); Xw/=sc; Xu/=sc
def fit(Iw,Iu,lamb):
    A=np.vstack([Xw[Iw],Xu[Iu]]); y=np.r_[np.ones(Iw.sum()),np.zeros(Iu.sum())]; b=np.zeros(A.shape[1])
    for it in range(12):
        p=1/(1+np.exp(-A@b)); d=np.linalg.solve((A*(p*(1-p))[:,None]).T@A+lamb*np.eye(len(b)),A.T@(y-p)-lamb*b); b+=d
        if abs(d).max()<1e-6: break
    return b
rng=np.random.default_rng(3); fw=rng.integers(2,size=len(w)); fu=rng.integers(2,size=len(u))
def z(sw,su,t0):
    g=lambda s: np.maximum(0,t0-np.exp(s)); a,b=g(sw),g(su); D=a.sum()/N-th*b.sum()/N; v=(a**2).sum()/N**2+th**2*(b**2).sum()/N**2; return D/np.sqrt(v),a.sum()/b.sum()
for cut in (-.75,-.9):
  for lamb in (2,30,300):
    r=[]
    for k in (0,1):
        b=fit((fw==k)&(w[:,0]<cut),(fu==k)&(u[:,0]<cut),lamb); sel1=(fw!=k)&(w[:,0]<cut); sel2=(fu!=k)&(u[:,0]<cut); r.append([z(Xw[sel1]@b,Xu[sel2]@b,t) for t in (.443,.46,.48,.5)])
    print('cut',cut,'ridge',lamb,'z on 2e7 held-out (2 folds), t0=.443,.46,.48,.5:',np.array(r)[:,:,0].round(2).tolist(),'weighted ratio',np.array(r)[:,:,1].round(4).tolist(),flush=True)
# baseline: L only through monotone calibration
b=fit(np.ones(len(w),bool)&(w[:,0]<-.75),(u[:,0]<-.75),30); np.savez('final_fit.npz',b=b/sc)
