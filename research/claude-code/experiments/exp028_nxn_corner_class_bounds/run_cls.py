import sys,subprocess
from gens import *; from fractions import Fraction as F
# cases: metric n D ; reports r*f
cases=[a.split(':') for a in sys.argv[1:]]
inp=[str(len(cases))]; info={}
for M,n,D in cases:
    n=int(n);D=int(D); K=table(M,n); L=max(K); s=[sum(K.get(c,[0]*4)) for c in range(L+1)]
    t=totals(M,n,D); g=float(F(t[D],t[D-1])); nm=f'{M}{n}'
    inp.append(f'{nm} {L} {g!r} {D} {D}'); inp+= [' '.join(map(str,K.get(c,[0]*4))) for c in range(1,L+1)]
    cum=sum(t[:D+1]); par=sum(t[D%2:D+1:2]); info[nm]=(n,D,float(F(cum,N(n))),float(F(2*par,N(n))))
out=subprocess.run(['./cls'],input='\n'.join(inp)+'\n',capture_output=True,text=True); print(out.stderr,end='')
for l in out.stdout.splitlines():
    nm=l.split()[0]; n,D,r,rp=info[nm]; f=float(l.split('min/avg=')[1].split()[0]); fp=float(l.split('min/avg ')[1].split()[0])
    pc=l.split('corner parity classes: ')[1]; w=pc.replace(',','').split(); es,ef,os_,of=float(w[2]),float(w[4]),float(w[9]),float(w[11])
    print(f'{nm:9s} D={D}: words/positions r={r:.5f}; best corner class f={f:.5f} -> r*f={r*f:.5f} | length parity: r={rp:.5f} f={fp:.5f} -> {rp*fp:.5f} | corner parity: even {2*es*r*ef:.5f} odd {2*os_*r*of:.5f}')
