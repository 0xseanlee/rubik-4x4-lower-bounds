import numpy as np
from numpy.polynomial.hermite_e import hermegauss, hermevander
from math import factorial
x,w=hermegauss(80); w=w/w.sum()
def lam(s,k):
    V=hermevander(x,k)/np.sqrt([factorial(i) for i in range(k+1)])
    M=(V*(w*np.exp(s*x-s*s/2))[:,None]).T@V
    return np.linalg.eigvalsh(M)[0]
print('threshold 1/2.2571=0.4430 ; with relation pruning 2.0509 -> 0.4876')
for s in (.30,.35,.38,.40,.424,.45,.5): print(s,[round(lam(s,k),4) for k in range(1,8)])
