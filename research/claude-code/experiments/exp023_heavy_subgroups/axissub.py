# Words of L<=35 that keep the centre AXIS partition {x,y,z centre sets} on the axes (up to permuting the axes) at every step.
# A syllable (t1,t2,t3) on axis a does this iff t1 = t2 mod 2.  Exact integers.  S3 state = induced permutation of the axes.
import itertools
from math import factorial, comb
N=7401196841564901869874093974498574336000000000; D=35
Ts=[t for t in itertools.product(range(4),repeat=3) if t!=(0,0,0)]; cost=lambda t:(t[0]!=0)+(t[1]!=t[0])+(t[2]!=t[1])
def run(ok):
    # state: (last axis, axis permutation)
    S=list(itertools.permutations(range(3))); A=[{} for _ in range(D+1)]; A[0][(None,(0,1,2))]=1
    for d in range(1,D+1):
        cur={}
        for t,c in tc:
            if c>d or not ok(t): continue
            for (la,p),v in A[d-c].items():
                for a in range(3):
                    if a==la: continue
                    q=list(p)
                    if t[0]%2: b,e=[i for i in range(3) if i!=a]; q[b],q[e]=q[e],q[b]
                    k=(a,tuple(q)); cur[k]=cur.get(k,0)+v
        A[d]=cur
    tot={}
    for d in range(D+1):
        for (la,p),v in A[d].items(): tot[p]=tot.get(p,0)+v
    return tot
tc=[(t,cost(t)) for t in Ts]
full=run(lambda t:True); L35=sum(full.values()); print('|L<=35| =',L35)
sub=run(lambda t:(t[0]-t[1])%2==0); print('axis-preserving words', {k:'%.5e'%v for k,v in sub.items()})
cls=factorial(24)//factorial(8)**3; per=N//cls; print('classes of the axis colouring C(24;8,8,8) =',cls,' N/cls exact?',N%cls==0,' positions per class %.4e'%per)
ident=sub[(0,1,2)]; print('fraction of all words: %.4e ; mean N over the class "every centre on its own axis" from these words alone: %.4e'%(sum(sub.values())/L35, ident/per))
cyc=[(0,1,2),(1,2,0),(2,0,1)]; m=sum(sub[p] for p in cyc)/per/6561
print('contribution to the class-projected mean of N over T_q: %.4f (threshold 3)'%m)
# rigorous parity split: every axis-preserving syllable; positions reached form the coset class; number of positions in class with all constraints
print('T_q elements in these three classes: %d of %d'%(3*comb(8,4)*264539520,459270*264539520))
