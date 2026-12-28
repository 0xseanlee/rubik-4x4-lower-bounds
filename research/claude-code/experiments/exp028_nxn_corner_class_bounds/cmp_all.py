import subprocess, numpy as np, os
from gens import *
for M,n,D,ps in (('BTM',4,34,[2147483647]),('SSQTM',5,54,[2147483647,2147483629])):
    K=table(M,n); L=max(K)
    for p in ps:
        inp=f'{M}{n} {L} {D} {p}\n'+'\n'.join(' '.join(map(str,K.get(c,[0]*4))) for c in range(1,L+1))+'\n1\n0\n'
        subprocess.run(['./exact_dump'],input=inp,text=True,capture_output=True,env=dict(os.environ,DUMP='d.bin',OMP_NUM_THREADS='3'),check=True)
        a=np.sort(np.fromfile('d.bin',dtype=np.uint64).astype(np.int64)); b=np.sort(np.load(f'indep_{M}{n}_{D}_{p}.npy'))
        print(M,n,'D',D,'prime',p,'all 3,674,160 class counts agree as multisets:',bool((a==b).all()))
W={'A':71595869556040761583968063192464278400061397052022312630515675430912,'B':111581655257588020896225542538741647329654957982}
for k,fn,p in (('A','indep_SSQTM5_54_2147483647.npy',2147483647),('A','indep_SSQTM5_54_2147483629.npy',2147483629),('B','indep_BTM4_34_2147483647.npy',2147483647)):
    x=np.load(fn); print(k,'mod',p,'classes with this residue in the independent run:',int((x==W[k]%p).sum()))
