import numpy as np, itertools
nc=17; w=np.fromfile('tr_w.f32',dtype=np.float32).reshape(-1,nc).astype(float); u=np.fromfile('tr_u.f32',dtype=np.float32).reshape(-1,nc).astype(float); N=4e7
print(len(w),len(u))
cols=[1,2,3,4,6,7,8,9,10,11,13,14,15,16]
def phi(x):
    z=x[:,cols]; z=np.column_stack([z,x[:,0]]); q=[np.ones(len(z))]+[z[:,i] for i in range(z.shape[1])]
    m=z.shape[1]; q+= [z[:,i]*z[:,j] for i in range(m-1) for j in range(i,m-1)]
    return np.column_stack(q)
rng=np.random.default_rng(1); mw=rng.random(len(w))<.5; mu=rng.random(len(u))<.5
Xw,Xu=phi(w),phi(u); sc=np.sqrt((Xu**2).mean(0)); Xw/=sc; Xu/=sc
A=np.vstack([Xw[mw],Xu[mu]]); y=np.r_[np.ones(mw.sum()),np.zeros(mu.sum())]; b=np.zeros(A.shape[1])
for it in range(12):
    p=1/(1+np.exp(-A@b)); g=A.T@(y-p)-2*b; H=(A*(p*(1-p))[:,None]).T@A+2*np.eye(len(b)); d=np.linalg.solve(H,g); b+=d
    if abs(d).max()<1e-6: break
sw,su=Xw@b,Xu@b; np.savez('fit.npz',b=b/sc)
tw,tu=sw[~mw],su[~mu]
print('held-out: statistic -> ratio (raw L for comparison)')
for P in (3e-5,1e-4,3e-4,1e-3,3e-3):
    k=int(P*N/2); c=np.sort(tu)[k]; a=(tw<=c).sum(); cL=np.sort(u[~mu][:,0])[k]; aL=(w[~mw][:,0]<=cL).sum()
    print('P_u=%.0e fit ratio %.4f +- %.4f (pred e^c=%.3f) | L ratio %.4f'%(P,a/k,a/k*np.sqrt(1/a+1/k),np.exp(c),aL/k))
