import numpy as np, sys
w=np.fromfile(sys.argv[1],dtype=np.float32); u=np.fromfile(sys.argv[2],dtype=np.float32); th=float(sys.argv[3])
print('u mean %.4f sd %.4f  E e^L %.4f ; w mean %.4f sd %.4f'%(u.mean(),u.std(),np.exp(u.astype(float)).mean(),w.mean(),w.std()))
print('TV-type optimum etc. threshold',th)
for p in (1e-5,1e-4,3e-4,1e-3,3e-3,.01,.03,.1,.3,.5):
    c=np.quantile(u,p); a=(u<=c).sum(); b=(w<=c).sum(); r=b/a*len(u)/len(w)
    print('P_u=%.0e c=%.3f n_u=%d n_w=%d ratio %.4f +- %.4f  (e^c=%.3f)'%(p,c,a,b,r,r*np.sqrt(1/a+1/max(b,1)),np.exp(c)))
