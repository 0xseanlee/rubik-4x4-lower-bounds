# Usage: run in a directory holding data/final_fit.npz copied as final_fit.npz and the raw test-2 samples t2_w1..5.f32, t2_u1..5.f32
# (1.2 GB, not in the repository; SHA-256 in the backup file raw_t2_hashes.txt). Output: output/eb_t2.txt.
# rigorous p-value for "OBTM diameter <= 35" from test 2: Maurer-Pontil empirical Bernstein (2009, Thm 4), no plug-in variance
import numpy as np, math, sys
nc=17; n=5*10**8; N=7401196841564901869874093974498574336000000000; L=16705346856578305514404373714537038078964105920; th=N/L
cols=[1,2,3,4,6,7,8,9,10,11,13,14,15,16]; b=np.load('final_fit.npz')['b']
def phi(x):
    z=np.column_stack([x[:,cols],x[:,0]]); m=z.shape[1]
    q=[np.ones(len(z))]+[z[:,i] for i in range(m)]; q+=[z[:,i]*z[:,j] for i in range(m-1) for j in range(i,m-1)]; return np.column_stack(q)
def stats(tag):
    s1=s2=0.; mx=0
    for i in range(1,6):
        x=np.fromfile('t2_%s%d.f32'%(tag,i),dtype=np.float32).reshape(-1,nc).astype(float)
        for y in np.array_split(x,8): g=np.maximum(0,.443-np.exp(phi(y)@b)); s1+=g.sum(); s2+=(g**2).sum(); mx=max(mx,g.max())
    return s1/n,s2/n,mx
mw,qw,xw=stats('w'); mu,qu,xu=stats('u'); vw=qw-mw**2; vu=qu-mu**2; D=mw-th*mu
print('means',mw,mu,'variances',vw,vu,'max g seen',xw,xu,'D',D)
B=.443
def p(D,vw,vu,n):
    f=lambda l: (math.sqrt(2*vw*l/n)+7*B*l/(3*(n-1))) + th*(math.sqrt(2*vu*l/n)+7*B*l/(3*(n-1)))
    lo,hi=0.,2000.
    for _ in range(200):
        m=(lo+hi)/2
        if f(m)<-D: lo=m
        else: hi=m
    return 4*math.exp(-lo)
print('two-sample union, rigorous p <= %.2e'%p(D,vw,vu,n))
# paired version: Z_i = g(w_i) - th g(u_i), range length b=B(1+th).  Order of samples was fixed in advance only through chunks, so use Var(Z)=vw+th^2 vu -2 th cov, |cov|<=mean products
b=B*(1+th); vz=(vw+th*th*vu)*n/(n-1)+2*th*mw*mu*n/(n-1)   # sample covariance >= -mw*mu*n/(n-1) since g>=0
lo,hi=0.,2000.
for _ in range(200):
    l=(lo+hi)/2
    if math.sqrt(2*vz*l/n)+7*b*l/(3*(n-1))<-D: lo=l
    else: hi=l
print('paired, rigorous p <= %.2e'%(2*math.exp(-lo)))
