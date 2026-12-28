import subprocess
from gens import *; from fractions import Fraction as F
Nl=f(7)*3**6*f(24)**2//2
for M,D in (('OBTM',41),('OBTM',40),('SSQTM',43)):
    K=table(M,4); L=max(K); t=totals(M,4,D); g=float(F(t[D],t[D-1]))
    inp=['1',f'{M}4 {L} {g!r} {D} {D}']+[' '.join(map(str,K.get(c,[0]*4))) for c in range(1,L+1)]
    o=subprocess.run(['./cls'],input='\n'.join(inp)+'\n',capture_output=True,text=True).stdout
    f0=float(o.split('min/avg=')[1].split()[0]); r=float(F(sum(t[:D+1]),Nl))
    rest=o.split('|')
    print(M,'super D',D,'all words: r',round(r,5),'corner min/avg',f0,'r*f',round(r*f0,5)); print('   ',o.strip().split('\n')[-1][:400],flush=True)
