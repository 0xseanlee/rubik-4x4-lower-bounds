# Coldness reachable by weights that ignore centres (features WW, WK, W1): logistic density-ratio fit (quadratic features), half train / half test.
import numpy as np
from scipy.optimize import minimize
u=np.fromfile('t_u.f32',np.float32).reshape(-1,17).astype(float); w=np.fromfile('t_w.f32',np.float32).reshape(-1,17).astype(float); H=len(u)//2
def run(name,cols):
    def phi(x):
        z=x[:,cols]; m=z.shape[1]; return np.column_stack([np.ones(len(z)),z]+[z[:,i]*z[:,j] for i in range(m) for j in range(i,m)])
    A=np.vstack([phi(w[:H]),phi(u[:H])]); y=np.r_[np.ones(H),np.zeros(H)]; s=A.std(0); s[0]=1; A/=s
    def f(b): t=A@b; p=1/(1+np.exp(-t)); return (np.logaddexp(0,t)-y*t).mean()+1e-6*b@b, A.T@(p-y)/len(y)+2e-6*b
    b=minimize(f,np.zeros(A.shape[1]),jac=True,method='L-BFGS-B',options=dict(maxiter=150)).x/s
    su=phi(u[H:])@b; sw=phi(w[H:])@b; out=[]
    for q in (.1,.01,.003,.001,.0003):
        t=np.quantile(su,q); a=(sw<=t).sum(); c=(su<=t).sum(); out.append('%g: %.3f+-%.3f'%(q,a/c,a/c*np.sqrt(1/max(a,1)+1/c)))
    print(name,' density at uniform tail q ->',out)
run('all 11 features        ',list(range(6,17)))
run('no centres (WW,WK,W1)  ',[8,11,12,13,14,15,16])
run('no centre-centre, no WC',[8,11,12,13]) 
