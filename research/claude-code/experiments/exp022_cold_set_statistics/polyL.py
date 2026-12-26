import numpy as np, scipy.linalg as sl
u=np.fromfile('uL.f32',np.float32).astype(float); w=np.fromfile('wL.f32',np.float32).astype(float)
print(len(u),len(w)); m,s=u.mean(),u.std(); print('uniform L: mean %.4f std %.4f skew %.3f exkurt %.3f min %.3f'%(m,s,((u-m)**3).mean()/s**3,((u-m)**4).mean()/s**4-3,u.min()),' words mean %.4f std %.4f'%(w.mean(),w.std()))
qs=[1e-4,1e-3,.01,.05,.25,.5,.75,.95,.99]; print('quantiles u',np.quantile(u,qs).round(3))
h=np.histogram_bin_edges(u,60); a=np.histogram(u,h)[0]; b=np.histogram(w,h)[0]
print('density by L:',[(round((h[i]+h[i+1])/2,2),round(b[i]/len(w)/(a[i]/len(u)),3),a[i]) for i in range(0,60,3) if a[i]>50])
H=len(u)//2
for d in range(1,8):
    def V(x): return np.polynomial.hermite_e.hermevander((x-m)/s,d)
    A=V(w[:H]).T@V(w[:H])/H; B=V(u[:H]).T@V(u[:H])/H; e,v=sl.eigh(A,B); q=v[:,0]
    print(d,'train %.4f'%e[0],'held-out %.4f'%(((V(w[H:])@q)**2).mean()/((V(u[H:])@q)**2).mean()))
