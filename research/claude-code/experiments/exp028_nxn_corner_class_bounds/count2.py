from gens import *; from fractions import Fraction as F; from math import log10
# plain counting threshold for larger n, and which cases have words/positions below 4 at the first failing budget
import sys
for n in range(13,21):
    for M in ('SSTM','OBTM','BTM','SSQTM','OBQTM','BQTM','ATM'):
        if M in('BTM','BQTM') and n>16: continue
        Nn=N(n); K=table(M,n); s=[sum(K.get(c,[0]*4)) for c in range(max(K)+1)]
        # float recursion for the exact totals with big ints is fine here
        g=[1]; tot=[1]; cum=1; cp=[1,0]; par=(M=='SSQTM' and n%2==0) or M=='OBQTM'; d=0; done=[None,None]
        while True:
            d+=1; x=sum(s[c]*g[d-c] for c in range(1,min(d,len(s)-1)+1)); g.append(2*x); cum+=3*x; cp[d&1]+=3*x
            if not par:
                if cum>=Nn: r=float(F(cum,Nn)); break
            else:
                if done[d&1] is None and 2*cp[d&1]>=Nn: done[d&1]=(d,float(F(2*cp[d&1],Nn)))
                if done[0] and done[1]: d,r=max(done); break
        if r<4: print(f'n={n} {M}: bound {d}, r={r:.4f}',flush=True)
