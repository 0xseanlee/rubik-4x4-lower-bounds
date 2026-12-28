import subprocess
from gens import *; from fractions import Fraction as F
for M,n,D in (('SSQTM',5,54),('BTM',4,34)):
    K=table(M,n); L=max(K); t=totals(M,n,D); g=float(F(t[D],t[D-1]))
    inp=['1',f'{M}{n} {L} {g!r} {D} {D}']+[' '.join(map(str,K.get(c,[0]*4))) for c in range(1,L+1)]
    print(subprocess.run(['./cls'],input='\n'.join(inp)+'\n',capture_output=True,text=True).stdout.strip())
