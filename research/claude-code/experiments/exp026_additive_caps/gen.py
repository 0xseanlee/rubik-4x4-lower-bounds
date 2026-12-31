# dump move tables on places (wings, centres, corner stickers) for BTM (54 interval moves) and OBTM (27 block moves), anchored frame; and solved corner sticker places
import numpy as np
from model import *
for met,layers in (('BTM',[(1,),(2,),(3,),(1,2),(2,3),(1,2,3)]),('OBTM',[(3,),(2,3),(1,2,3)])):
    out=[]
    for k in 'WCK':
        pm=perms(k); n=24
        for a in range(3):
            for L in layers:
                q=np.arange(n)
                for l in L: q=np.asarray(pm[a,l])[q]
                r=q.copy()
                for e in range(3): out.append(r.copy()); r=q[r]
                assert (r==np.arange(n)).all()
    np.array(out,dtype=np.int32).tofile('mv_%s.bin'%met)
K7=[i for i,s in enumerate(Kst) if s[1][0]==0 and tuple(s[0])!=(0,0,0)]; print(Kst[:4],K7); assert len(K7)==7; open("k7.txt","w").write(" ".join(map(str,K7)))
faces=[[z for z in range(24) if C[z][a]==v] for a in range(3) for v in (0,3)]; print([len(f) for f in faces]); np.array(faces,dtype=np.int32).tofile('faces.bin')
