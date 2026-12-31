import numpy as np, itertools
from math import factorial as f
N=5040*729
a=np.fromfile('rj.bin',dtype=np.float64); R=a[:N].reshape(5040,729); J=a[N:].reshape(5040,729)
F=7401196841564901869874093974498574336000000000/(5103*2)
un=18.5**37
perms=np.array(list(itertools.permutations(range(1,8))))   # perms[i][l-1] = cubie in slot l ; same order as std::next_permutation
for t in range(1,8):
    r=np.zeros((7,729)); j=np.zeros((7,729))
    for s in range(7):
        m=perms[:,s]==t
        r[s]=R[m].sum(0); j[s]=J[m].sum(0)
    r*=un; j*=un; d=r-j
    i=np.unravel_index(d.argmin(),d.shape); k=np.unravel_index(r.argmin(),r.shape)
    print('tracked cubie',t,'min (R-J)/F = %.8f'%(d.min()/F),'(R-J)=%.12e'%d.min(),' min R/F = %.8f'%(r.min()/F),'R=%.15e J there=%.15e'%(r[k],j[k]))
print('GPT floor 11741776110198794521541606950065477214616832 =',11741776110198794521541606950065477214616832/F)
print('GPT R at 2694: 13341035277908794613384272172116350398906368 =',13341035277908794613384272172116350398906368/F, ' J 1599259167710000091842665222050873184289536')
