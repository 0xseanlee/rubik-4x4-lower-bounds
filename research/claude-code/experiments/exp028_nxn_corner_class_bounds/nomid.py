"""Odd n with the convention that the middle layer is never turned alone (centre-fixed frame, outer and inner slices only).
Syllable = exponents of the n-1 other layers; cost = sum of |d_i| (quarter) or number of nonzero d_i (half turns allowed as one).
Corner class modulo rotation sees only d_n - d_1."""
from gens import f,N,multin; from fractions import Fraction as F; from itertools import product
import subprocess
def table_nomid(quarter,n):
    K={}; q=[0,1,2,1]; m=n-1
    from collections import Counter
    one=Counter()
    for d in range(4): one[(q[d] if quarter else int(d>0))]+=1
    poly=Counter({0:1})
    for _ in range(m-2):
        p=Counter()
        for a,x in poly.items():
            for b,y in one.items(): p[a+b]+=x*y
        poly=p
    for a in range(4):
        for b in range(4):
            c0=(q[a]+q[b]) if quarter else int(a>0)+int(b>0)
            for c,x in poly.items():
                if c+c0: K.setdefault(c+c0,[0]*4)[(b-a)%4]+=x
    return K
def totals(K,D):
    s=[sum(K.get(c,[0]*4)) for c in range(max(K)+1)]; out=[0]*(D+1); out[0]=1; g=[0]*(D+1); g[0]=1
    for j in range(1,D+1):
        x=sum(s[c]*g[j-c] for c in range(1,min(j,len(s)-1)+1)); g[j]=2*x; out[j]=3*x
    return out
for n in (3,5,7,9):
    for quarter in (True,False):
        K=table_nomid(quarter,n); t=totals(K,300); Nn=N(n)
        if quarter:   # length parity is a function of the position (every quarter turn flips corner sign + wing signs)
            res=[]
            for e in(0,1):
                s=0
                for d in range(e,301,2):
                    s+=t[d]
                    if 2*s>=Nn: res.append((d,float(F(2*s,Nn)))); break
            B,r=max(res)
        else:
            s=0
            for d in range(301):
                s+=t[d]
                if s>=Nn: B,r=d,float(F(s,Nn)); break
        L=max(K); g=float(F(t[B],t[B-1])); inp=['1',f'X{n} {L} {g!r} {B} {B}']+[' '.join(map(str,K.get(c,[0]*4))) for c in range(1,L+1)]
        o=subprocess.run(['./cls'],input='\n'.join(inp)+'\n',capture_output=True,text=True).stdout
        ff=float(o.split('min/avg ')[1].split()[0]) if quarter else float(o.split('min/avg=')[1].split()[0])
        print('n',n,'quarter' if quarter else 'half','no middle: counting bound',B,'words/positions',round(r,4),'corner class factor',ff,'product',round(r*ff,5),flush=True)
