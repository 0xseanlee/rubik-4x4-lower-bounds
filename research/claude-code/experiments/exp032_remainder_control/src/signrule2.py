import sys
sys.argv=['x']; src=open('signrule.py').read().split("for name,ty in")[0]; exec(src)
import sys, time
which=sys.stdin.read().split()
ALL={'wwc':('2 wings+corner',(0,0,2)),'wcc':('wing+2 corners',(0,2,2)),'www':('3 wings',(0,0,0)),'wxx':('wing+2 centre slots',(0,1,1)),'wwx':('2 wings+centre slot',(0,0,1))}
for k in which:
    name,ty=ALL[k]; t0=time.time(); P=space(ty); N=P.shape[3]
    op=LinearOperator((N,N),matvec=lambda v:words(P,v.ravel()),dtype=float); lo=eigsh(op,k=1,which='SA',return_eigenvectors=False,tol=1e-4,ncv=24,maxiter=20); print('%-20s N=%6d smallest %.3e  %.0fs'%(name,N,lo[0],time.time()-t0)); sys.stdout.flush()
