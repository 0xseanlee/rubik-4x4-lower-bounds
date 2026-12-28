# Rigorous p-values for test 3 (Maurer-Pontil 2009, Thm 4, empirical Bernstein), from the sums in output/t3.log.
# Same formulas as eb.py (test 2). Replaces the plug-in Bernstein value printed by ana_t3.py.
import re,math,sys
N=7401196841564901869874093974498574336000000000; L=16705346856578305514404373714537038078964105920; th=N/L
r={}
for l in open(sys.argv[1] if len(sys.argv)>1 else 'output/t3.log'):
    m=re.match(r'mode (\d) seed (\d+) n (\d+) kept (\d+) g>0 (\d+) sum_g (\S+) sum_g2 (\S+)',l)
    if m: r[int(m[1])]=(int(m[3]),float(m[6]),float(m[7]))
(n,aw,bw),(n2,au,bu)=r[0],r[1]; assert n==n2
mw,mu=aw/n,au/n; vw,vu=bw/n-mw**2,bu/n-mu**2; D=mw-th*mu; B=.443   # 0 <= g <= 0.443
def solve(f):
    lo,hi=0.,2000.
    for _ in range(200):
        m=(lo+hi)/2
        if f(m)<-D: lo=m
        else: hi=m
    return lo
l=solve(lambda l:(math.sqrt(2*vw*n/(n-1)*l/n)+7*B*l/(3*(n-1)))+th*(math.sqrt(2*vu*n/(n-1)*l/n)+7*B*l/(3*(n-1))))
print('means',mw,mu,'D',D)
print('two-sample union, rigorous p <= %.2e'%(4*math.exp(-l)))
b=B*(1+th); vz=(vw+th*th*vu)*n/(n-1)+2*th*mw*mu*n/(n-1)   # sample covariance >= -mw*mu*n/(n-1) since g >= 0
l=solve(lambda l: math.sqrt(2*vz*l/n)+7*b*l/(3*(n-1)))
print('paired, rigorous p <= %.2e'%(2*math.exp(-l)))
