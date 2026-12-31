# Lower bound for the norm of T_35 on the functions of high body order, from the orbit of the solved cube under the six outer cuts.
# <v,Tv>/|v|^2 >= share of the canonical words that use outer cuts only (v = indicator of the orbit, all matrix elements >= 0);
# the part of v in functions of <= k pieces has relative squared norm <= dim V_{<=k} * u(orbit), and |T| <= 1 there.
from fractions import Fraction as F
from math import comb, factorial as f
def L(D,syl):
    X={0:1}; tot=1
    for c in range(1,D+1):
        g=sum(syl[k]*X[c-k] for k in syl if k<=c); X[c]=2*g; tot+=3*g   # g = words of cost c ending on one given axis
    return tot
full={1:9,2:27,3:27}; two={1:6,2:9}
N=f(7)*3**6*f(24)*f(24)//f(4)**6
O=f(8)*3**7*f(12)*2**11//2      # positions of the 3x3x3 cube = orbit of the solved 4x4x4 under outer turns, DBL corner fixed
print('N = %.6e  |L35| = %.10e  orbit = %.4e  u(orbit) = %.3e'%(N,L(35,full),O,O/N))
s=F(L(35,two),L(35,full)); print('share of words with outer cuts only: %.5e (rate %.4f)'%(float(s),float(s)**(1/35)))
for D in (17,18,34): print('  D=%d: %.4e'%(D,L(D,two)/L(D,full)))
for k in range(0,10):
    dim=sum(comb(55,j)*23**j for j in range(k+1)); r=float(s)-dim*O/N
    print('k = %d: dim V_<=k <= %.3e ; norm of T_35 on V_>%d is at least %.4e'%(k,dim,k,r))
