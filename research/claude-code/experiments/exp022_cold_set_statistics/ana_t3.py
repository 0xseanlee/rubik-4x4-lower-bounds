# Preregistered analysis of test 3 (PREREGISTRATION_3.md): one run of rep3 per mode.
import re,math
N=7401196841564901869874093974498574336000000000; L=16705346856578305514404373714537038078964105920; th=N/L
r={}
for l in open('t3.log'):
    m=re.match(r'mode (\d) seed (\d+) n (\d+) kept (\d+) g>0 (\d+) sum_g (\S+) sum_g2 (\S+)',l)
    if m: r[int(m[1])]=(int(m[2]),int(m[3]),int(m[4]),int(m[5]),float(m[6]),float(m[7]))
(sw,n,kw,pw,aw,bw),(su,n2,ku,pu,au,bu)=r[0],r[1]; assert (sw,su,n,n2)==(3001,3002,2*10**8,2*10**8)
mw,mu=aw/n,au/n; vw,vu=bw/n-mw**2,bu/n-mu**2; D=mw-th*mu; se=math.sqrt((vw+th**2*vu)/n); z=D/se
print('kept words %d uniform %d ; g>0 words %d uniform %d'%(kw,ku,pw,pu))
print('mean_words(g) = %.6e mean_uniform(g) = %.6e ratio = %.5f +- %.5f (needed for diameter <= 35: >= %.7f)'%(mw,mu,mw/mu,mw/mu*math.sqrt(vw/n/mw**2+vu/n/mu**2),th))
print('D = %.4e se = %.3e z = %.2f'%(D,se,z)); V=se**2*1.05; B=.443/n; t=-D
# NOTE (2026-12-28): plug-in variance, not a valid bound; the rigorous value is in eb_t3.py / output/eb_t3.txt.
print('Bernstein bound on the H0 p-value: %.2e'%(math.exp(-t*t/2/(V+B*t/3)) if t>0 else 1))
# consistency with test 2
m2w,m2u,D2,se2=2.738064e-06,6.600795e-06,-1.8638e-07,1.642e-08
print('difference to test 2: D3-D2 = %.2f sigma'%((D-D2)/math.hypot(se,se2)),'; pooled z = %.2f'%((D/se**2+D2/se2**2)/math.sqrt(1/se**2+1/se2**2)))
