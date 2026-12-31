"""Exact word counts of the 2x2x2 block subgroup J inside the 4x4x4 (OBTM).
J = <blocks of the two outer layers {2,3} on each axis, DBL anchored>: all eight octants move rigidly, so J is isomorphic to its corner action,
the 2x2x2 group (3,674,160 elements).  Its nine moves are OBTM moves of cost 1.  N_J(q,D) = number of canonical words of cost <= D in these moves
that reach the unique element of J with corner state q.  These are canonical OBTM words, so N_D(x_q) >= N_J(q,D).  Exact by CRT (two 61-bit primes)."""
exec(open('head2.py').read())
D=35; Tq=121495065350400
Tt=T.T.copy(); e=int(np.nonzero(K==key(ID[None,:])[0])[0][0])
P1,P2=(1<<61)-1,(1<<61)-31
def run(p):
    la=[np.zeros(n,np.uint64) for _ in range(3)]; acc=np.zeros(n,np.uint64); acc[e]=1; out={}
    for d in range(1,D+1):
        if d==1:
            z=np.zeros(n,np.uint64); z[e]=1; src=[z,z,z]
        else: src=[(la[(a+1)%3]+la[(a+2)%3])%p for a in range(3)]
        la=[(src[a][Tt[3*a]]+src[a][Tt[3*a+1]]+src[a][Tt[3*a+2]])%p for a in range(3)]
        acc=(acc+la[0]+la[1]+la[2])%p
        if d in (20,25,26,27,28,30,35): out[d]=acc.copy()
    return out
from concurrent.futures import ThreadPoolExecutor
with ThreadPoolExecutor(2) as ex: r1,r2=ex.map(run,(P1,P2))
# sigma-fixed states: x with SIG x SIG^-1 = x, as facelet maps  S[x][SIGi] ...
conj=SIG[S[:,SIGi]]; fix=np.nonzero((conj==S).all(1))[0]; print('sigma-fixed corner states',len(fix)); assert len(fix)==162
inv=pow(P1,-1,P2)
def crt(a,b): return a+P1*(((b-a)*inv)%P2)
tot=lambda d: 1+sum(9*6**(k-1) for k in range(1,d+1))
for d in sorted(r1):
    v=[crt(int(r1[d][i]),int(r2[d][i])) for i in fix]
    allmin=None
    if d in (28,35):
        s1=int(sum(crt(int(a),int(b)) for a,b in zip(r1[d].tolist(),r2[d].tolist()))); assert s1==tot(d),(s1,tot(d))
    print('D=%d words %.4e mean/state %.4e | min over 162 sigma-fixed q: %d  max %d  min/(3|T_q|) = %.4g'%(d,tot(d),tot(d)/n,min(v),max(v),min(v)/(3*Tq)))
