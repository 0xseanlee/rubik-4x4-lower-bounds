# Exact counts for positions that are invariant under the central inversion (mirror through the centre + colour swap).
# 1. |T| from the centraliser formula, 2. canonical words W with W^inv = W (self-symmetric words), 3. comparison with the generic number of words.
import itertools, math
from fractions import Fraction as F
from math import factorial as f
N=7401196841564901869874093974498574336000000000
L35=16705346856578305514404373714537038078964105920
P35=15153144347001044240460369102559782214788278923
nw=2**12*f(12); nx=f(12)//f(4)**3*2**12; nk=4*1296          # wings, centre colourings, corner states (4 target structures)
T=nk*nw*nx                                                  # corner DBL fixed, so no division by 24
print('|T| =',T,'= %.4e'%T,' N/|T| = %.4e'%(N/T))
print('words per position of T if uniform: all %.4f, pruned %.4f; pairs needed: 2'%(L35/N,P35/N))
# self-symmetric words: structure = signed permutation matrix; syllable t=(0,t1,t2,t3) on axis a
def rotm(a,k):
    M=[[int(i==j) for j in range(3)] for i in range(3)]
    b,c=(a+1)%3,(a+2)%3
    for _ in range(k%4):
        R=[[int(i==j) for j in range(3)] for i in range(3)]
        R[b][b]=0;R[c][c]=0;R[c][b]=1;R[b][c]=-1
        M=[[sum(R[i][k]*M[k][j] for k in range(3)) for j in range(3)] for i in range(3)]
    return M
def mul(A,B): return tuple(tuple(sum(A[i][k]*B[k][j] for k in range(3)) for j in range(3)) for i in range(3))
def det(M): return (M[0][0]*(M[1][1]*M[2][2]-M[1][2]*M[2][1])-M[0][1]*(M[1][0]*M[2][2]-M[1][2]*M[2][0])+M[0][2]*(M[1][0]*M[2][1]-M[1][1]*M[2][0]))
INV=((-1,0,0),(0,-1,0),(0,0,-1))
def image(S,a,t):
    """layer angles t (length 4) on axis a, mapped by the symmetry S; returns (axis, angles)"""
    e=[int(i==a) for i in range(3)]; v=[sum(S[i][k]*e[k] for k in range(3)) for i in range(3)]
    b=[i for i in range(3) if v[i]][0]; sg=v[b]
    r=[0]*4
    for j in range(4):
        jj=j if sg==1 else 3-j
        r[jj]=(t[j]*sg*det(S))%4          # a rotation angle is an axial quantity: it gets the factor det(S) about the image of the axis
    return b,tuple(r)
def cost(t): return sum(t[i]!=t[i+1] for i in range(3))
syl=[(a,(0,)+t) for a in range(3) for t in itertools.product(range(4),repeat=3) if any(t)]
D=36
def allowed(S):
    out=[]
    for a,t in syl:
        b,r=image(S,a,t)
        if b==a and all((r[j]-t[j]-r[0])%4==0 for j in range(4)):
            out.append((a,cost(t),mul(tuple(map(tuple,rotm(a,-r[0]))),S)))
    return out
tr={}; todo=[INV]
while todo:
    S=todo.pop()
    if S in tr: continue
    tr[S]=allowed(S); todo+= [x[2] for x in tr[S]]
print('structures reached by self-symmetric words:',len(tr),[tuple(S[i][i] for i in range(3)) for S in tr])
cnt=[{} for _ in range(D+1)]; cnt[0][(INV,-1)]=1
for d in range(D+1):
    for (S,la),n in cnt[d].items():
        for a,c,S2 in tr[S]:
            if a!=la and d+c<=D: cnt[d+c][(S2,a)]=cnt[d+c].get((S2,a),0)+n
z=[sum(c.values()) for c in cnt]
print('self-symmetric words by cost 1..8:',z[1:9]); cum=sum(z[:36])
print('self-symmetric words of cost <= 35: %.4e'%cum,' growth %.4f'%(z[36]/z[35]))
print('generic words expected in T: %.4e'%(L35*T/N),' ratio self-symmetric/generic: %.3f'%(cum/(L35*T/N)))
