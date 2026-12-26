# tables for rep3.cpp from geometry only (indep.py), plus the data that define g
import numpy as np
from indep import *
with open('rep3_tables.bin','wb') as f:
    for k in 'WCK':
        for ax in range(3):
            for l in (1,2,3): turn(k,ax,l,1).astype(np.int32).tofile(f)
    K7.astype(np.int32).tofile(f); face.astype(np.int32).tofile(f)
    # all corner states of a cubie: for each reference sticker h (K7 order) and target t the images of the 3 stickers of its cubie
    slots=np.array([[stk[(K[h][0],d)] for d in range(3)] for h in K7]); slots.astype(np.int32).tofile(f)
    Kp=np.zeros((24,7),int)
    M=np.zeros((7,24,3),np.int32)
    for t in range(24):
        r=np.tile(K7[None,:],(1,1)); 
        for j in range(7):
            q=r.copy(); q[0,j]=t; M[j,t]=fullcorner(q)[0,slots[j]]
    M.tofile(f)
    cub=np.array([corners.index(K[t][0]) for t in range(24)],np.int32); cub.tofile(f)
    for n in ('w','c','k','ww','wc','cc','wk','ck','kk'): T[n].astype(np.float64).tofile(f)
    np.array([len(F)],np.int32).tofile(f)
    for ty,u,w in F: np.array([ty],np.int32).tofile(f); u.tofile(f); w.tofile(f)
    np.array([len(b)],np.int32).tofile(f); b.astype(np.float64).tofile(f)
print('tables written')
