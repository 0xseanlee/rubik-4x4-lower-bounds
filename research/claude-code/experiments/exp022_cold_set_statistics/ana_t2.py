# Preregistered analysis of test 2 (PREREGISTRATION_2.md).  Run once, all ten chunks.
import numpy as np, math
nc=17; n=5*10**8; N=7401196841564901869874093974498574336000000000; L=16705346856578305514404373714537038078964105920; th=N/L
cols=[1,2,3,4,6,7,8,9,10,11,13,14,15,16]; b=np.load('final_fit.npz')['b']
def phi(x):
    z=np.column_stack([x[:,cols],x[:,0]]); m=z.shape[1]
    q=[np.ones(len(z))]+[z[:,i] for i in range(m)]; q+=[z[:,i]*z[:,j] for i in range(m-1) for j in range(i,m-1)]; return np.column_stack(q)
def stats(tag):
    s1=s2=0.; k=pos=0; per=[]
    for i in range(1,6):
        x=np.fromfile('t2_%s%d.f32'%(tag,i),dtype=np.float32).reshape(-1,nc).astype(float); assert x[:,0].max()<=-0.75+1e-6
        a=0.
        for y in np.array_split(x,8): g=np.maximum(0,.443-np.exp(phi(y)@b)); a+=g.sum(); s2+=(g**2).sum(); pos+=(g>0).sum()
        s1+=a; k+=len(x); per.append(a/1e8)
    return s1/n,s2/n,k,pos,per
mw,qw,kw,pw,cw=stats('w'); mu,qu,ku,pu,cu=stats('u')
D=mw-th*mu; vw=qw-mw**2; vu=qu-mu**2; se=math.sqrt((vw+th**2*vu)/n); z=D/se
print('theta = N/|L| = %.10f'%th); print('kept rows words %d uniform %d ; g>0: words %d uniform %d'%(kw,ku,pw,pu))
print('mean_words(g) = %.6e  mean_uniform(g) = %.6e  ratio = %.5f +- %.5f'%(mw,mu,mw/mu,mw/mu*math.sqrt(vw/n/mw**2+vu/n/mu**2)))
print('D = %.4e  se = %.3e  z = %.2f'%(D,se,z)); print('per-chunk D:',['%.2e'%(a-th*c) for a,c in zip(cw,cu)])
# NOTE (2026-12-28): this plug-in use of the sample variance is NOT a valid Bernstein bound; see README (Correction) and eb.py.
# Bernstein: sum of 2n independent centred variables, |.| <= B=0.443/n (words) and th*0.443/n (uniform); P(D-ED <= -t) <= exp(-t^2/2/(V+Bt/3)).
# H0: ED>=0. The variance used is the sample variance inflated by 5% (its own error is about 0.3%); normal tail is given for comparison.
V=se**2*1.05; B=.443/n; t=-D; print('Bernstein bound on the H0 p-value: %.2e ; normal tail: %.2e'%(math.exp(-t*t/2/(V+B*t/3)) if t>0 else 1, .5*math.erfc(-z/math.sqrt(2))))
fr=(mu-mw/th)/.443; print('point estimate of the implied lower bound on the fraction of positions with N(x)=0: %.3e ( = %.2e positions)'%(fr,fr*N))
