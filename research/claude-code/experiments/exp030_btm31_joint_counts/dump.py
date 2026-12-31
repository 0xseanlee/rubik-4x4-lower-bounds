# syllable tables for BTM: for axis a and t=(t1,t2,t3): cost and slot->slot permutations of 24 wings, 24 centres, 24 corner stickers
import numpy as np
from modelB import *
pm={k:perms(k) for k in 'WCK'}
rec=[]
for a in range(3):
    S={k:sylperm(pm[k],a) for k in 'WCK'}
    for i,t in enumerate(Ts):
        rec.append([a,S['W'][i][0]]+list(S['W'][i][1])+list(S['C'][i][1])+list(S['K'][i][1]))
np.array(rec,dtype=np.int32).tofile('syl.bin'); print(len(rec), 'syllables; per axis by cost', [sum(1 for r in rec if r[0]==0 and r[1]==c) for c in (1,2,3)])
