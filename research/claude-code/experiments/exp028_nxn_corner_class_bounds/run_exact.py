import sys,subprocess
from gens import *; from fractions import Fraction as F
from sympy import prevprime
from math import prod
M,n,D,idx,Npos=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]),[int(x) for x in sys.argv[4].split(',')],None
K=table(M,n); L=max(K); T=sum(totals(M,n,D)[:D+1]); Nn=N(n) if len(sys.argv)<6 else eval(sys.argv[5]); fib=Nn//3674160; assert fib*3674160==Nn
ps=[]; p=2**61
while prod(ps or [1])<=T: p=prevprime(p); ps.append(p)
res={}; 
for p in ps:
    inp=f'{M}{n} {L} {D} {p}\n'+'\n'.join(' '.join(map(str,K.get(c,[0]*4))) for c in range(1,L+1))+f'\n{len(idx)}\n'+' '.join(map(str,idx))+'\n'
    o=subprocess.run(['./exact'],input=inp,capture_output=True,text=True).stdout.split(); assert int(o[o.index('total')+1])==T%p
    for w in o[o.index('classes')+1:]: i,v=map(int,w.split(':')); res.setdefault(i,[]).append(v)
Q=prod(ps)
def crt(r): return sum(x*(Q//p)*pow(Q//p,-1,p) for x,p in zip(r,ps))%Q
print(M,'n',n,'D',D,'primes',len(ps),'total words',T,'(total agrees mod every prime)'); print('positions per corner class',fib)
for i in idx: W=crt(res[i]); print('class',i,'words',W,'deficit positions-words',fib-W,'ratio %.12f'%float(F(W,fib)),'CERTIFIES >= %d'%(D+1) if W<fib else 'no')
