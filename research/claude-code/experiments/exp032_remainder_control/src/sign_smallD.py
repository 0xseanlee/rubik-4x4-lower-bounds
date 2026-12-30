# Smallest eigenvalue of T_D on small labelled spaces for small D, against the uniform bound -eps_D (sign_cert.py), plus the one-dimensional representation in which every cut turn acts as -1.
src=open('signrule.py').read().split("for name,ty in")[0]; exec(src)
eps={3:1.079,5:0.1452,8:6.320e-3,10:7.745e-4,17:4.651e-7}
def coeff(D): # (1-z)^2/(3-2(1-z)^3), coefficient of z^D: partial sums of the alternating representation
    num=[1,-2,1]; den=[1,6,-6,2]; a=[]
    for n in range(D+1): a.append((num[n] if n<3 else 0)-sum(den[k]*a[n-k] for k in (1,2,3) if k<=n))
    return a
L=[1]; X={0:1}
for c in range(1,41): f=sum({1:9,2:27,3:27}[k]*X[c-k] for k in (1,2,3) if k<=c); X[c]=2*f; L.append(L[-1]+3*f)
a=coeff(40)
sp={n:space(t) for n,t in (('1 wing',(0,)),('1 corner',(2,)),('2 wings',(0,0)),('wing+corner',(0,2)),('2 corners',(2,2)))}
for D in (1,2,3,4,5,6,8,10,12,17):
    out=[]
    for n,P in sp.items():
        M=words(P,np.eye(P.shape[3]),D); out.append('%s %.2e'%(n,np.linalg.eigvalsh((M+M.T)/2)[0]))
    print('D=%2d'%D,' | '.join(out),'| all cuts = -1: %.2e'%(a[D]/L[D]),'| eps_D',eps.get(D)); sys.stdout.flush()
print('D=35 all cuts = -1: %.3e ; D=36: %.3e'%(a[35]/L[35],a[36]/L[36]))
