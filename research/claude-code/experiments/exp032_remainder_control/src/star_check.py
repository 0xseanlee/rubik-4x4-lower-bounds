# Check of the averaged inequality for multiplicative cumulants (PROOF_006, Theorem 3) on the joint law of wing 0, wing 1 and corner K7[3] (written by ident.py).
# min ln r <= E_nu ln r = sum_j E_nu ln r_{A_j} + E_nu ln(r / prod r_{A_j}) <= sum_j E_nu ln r_{A_j} + ln E_w[(dnu/du) / prod r_{A_j}]
import numpy as np
J=np.load('J3.npy'); adm=J>0; Q=int(adm.sum()); r=J*Q; u=adm/Q
def marg(ax): # density of the marginal on the axes ax with respect to the marginal of the uniform law
    o=tuple(i for i in range(3) if i not in ax); m=J.sum(o,keepdims=True); mu=u.sum(o,keepdims=True); return np.where(mu>0,m/np.where(mu>0,mu,1),1.0)*np.ones(J.shape)
print('|Q| = %d, min ln r = %.6f'%(Q,np.log(r[adm]).min()))
for name,cl in (('{w0},{w1},{K}',[(0,),(1,),(2,)]),('{w0,K},{w1}',[(0,2),(1,)]),('{w0,w1},{K}',[(0,1),(2,)])):
    R=[marg(c) for c in cl]; pr=np.prod(R,axis=0)
    for b in (0,8,32,128):
        w=np.where(adm,pr**(-b),0); nu=w/w.sum(); lr=np.log(np.where(adm,r,1)); s=sum((nu*np.log(R_)).sum() for R_ in R); e=(nu*lr).sum(); g=np.where(adm,nu*Q/pr,0); j=np.log((J*g).sum())
        print('%-16s beta %3d: E_nu ln r = %.6f ; sum of cluster terms %.6f ; true correction %+.2e ; Jensen bound of the correction %+.2e ; bound for min ln r %.6f'%(name,b,e,s,e-s,j,s+j))
