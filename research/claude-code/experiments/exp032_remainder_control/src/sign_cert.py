# Uniform sign rule: for EVERY unitary representation rho of the cube group, sum over canonical OBTM words of cost <= D satisfies rho(T_D) >= -eps_D.
# W(z) = (sum_a Q_a(z) - 2)^(-1); eigenvalues of Q_a(z): q_j(z) = 1/p_j(z), p_j(z) = (1+3z)^j (1-z)^(3-j), j = number of cuts of axis a that fix the vector.
# Step 1 (exact rational boxes): on the closed half disc |z| <= R, y >= 0:  F_j = Re p_j + tau(x) * Im p_j / y - (2/3)|p_j|^2 > 0 for j = 0..3, tau(x) = a + b x > 0.
# Step 2: explicit upper bound of the circle integral |z| = R with ||W(z)|| <= 1/kappa(z), kappa(z) = 3 dist(2/3, H(z)), H(z) = convex hull of q_0..q_3.
#   Upper sums over 2 M cells: on a cell of half width h the distance is at least (value of one fixed supporting direction at the midpoint) - h * (Lipschitz bound of the q_j).
#   First version (2026-12-30, commit d241a93) used kappa = 3 m y / sqrt(y^2+tau^2), which vanishes at z = -R, where the integral then diverges logarithmically.
from fractions import Fraction as Fr
import math, sys
R=Fr(7,50); a=Fr(78,1000); b=Fr(54,100)
def pol(j): # coefficients of (1+3z)^j (1-z)^(3-j)
    c=[Fr(1)]
    for t in [Fr(3)]*j+[Fr(-1)]*(3-j): c=[(c[i] if i<len(c) else 0)+(t*c[i-1] if i>0 else 0) for i in range(len(c)+1)]
    return c
P=[pol(j) for j in range(4)]
def F(j,x,y):
    c=P[j]; s=y*y; tau=a+b*x; r2=x*x+s
    re=c[0]+c[1]*x+c[2]*(x*x-s)+c[3]*(x**3-3*x*s); im=c[1]+2*c[2]*x+c[3]*(3*x*x-s)
    return re+tau*im-Fr(2,3)*(1+6*x+9*r2)**j*(1-2*x+r2)**(3-j)
# interval arithmetic on boxes [x0,x1]x[y0,y1] with exact rationals
def mul(u,v): p=[u[0]*v[0],u[0]*v[1],u[1]*v[0],u[1]*v[1]]; return (min(p),max(p))
def add(*l): return (sum(t[0] for t in l),sum(t[1] for t in l))
def sc(k,u): return (k*u[0],k*u[1]) if k>=0 else (k*u[1],k*u[0])
def sq(u): lo=0 if u[0]<=0<=u[1] else min(u[0]**2,u[1]**2); return (lo,max(u[0]**2,u[1]**2))
def powi(u,n):
    r=(Fr(1),Fr(1))
    for _ in range(n): r=mul(r,u)
    return r
def Fbox(j,X,S):
    # centred form: value at centre minus bounds of the partial derivatives times the half widths
    xc=(X[0]+X[1])/2; sc_=(S[0]+S[1])/2; hx=(X[1]-X[0])/2; hs=(S[1]-S[0])/2
    c=P[j]; tau=a+b*xc; r2=xc*xc+sc_
    val=c[0]+c[1]*xc+c[2]*(xc*xc-sc_)+c[3]*(xc**3-3*xc*sc_)+tau*(c[1]+2*c[2]*xc+c[3]*(3*xc*xc-sc_))-Fr(2,3)*(1+6*xc+9*r2)**j*(1-2*xc+r2)**(3-j)
    T=(a+b*X[0],a+b*X[1]); X2=sq(X); R2=add(X2,S)
    im=add((c[1],c[1]),sc(2*c[2],X),sc(c[3],add(sc(3,X2),sc(-1,S))))
    A=add((1,1),sc(6,X),sc(9,R2)); B=add((1,1),sc(-2,X),R2)
    dre=add((c[1],c[1]),sc(2*c[2],X),sc(c[3],add(sc(3,X2),sc(-3,S)))); dim=add((2*c[2],2*c[2]),sc(6*c[3],X))
    dA=add((6,6),sc(18,X)); dB=add((-2,-2),sc(2,X)); z=(Fr(0),Fr(0))
    g=add(mul(sc(j,dA),mul(powi(A,j-1),powi(B,3-j))) if j>0 else z, mul(sc(3-j,dB),mul(powi(A,j),powi(B,2-j))) if j<3 else z)
    dx=add(dre,sc(b,im),mul(T,dim),sc(-Fr(2,3),g))
    g2=add(sc(9*j,mul(powi(A,j-1),powi(B,3-j))) if j>0 else z, sc(3-j,mul(powi(A,j),powi(B,2-j))) if j<3 else z)
    ds=add((-c[2],-c[2]),sc(-3*c[3],X),sc(-c[3],T),sc(-Fr(2,3),g2))
    return val-max(abs(dx[0]),abs(dx[1]))*hx-max(abs(ds[0]),abs(ds[1]))*hs
n=0; worst=None; st=[((-R,R),(Fr(0),R*R))]
while st:
    X,S=st.pop(); xm=0 if X[0]<=0<=X[1] else min(abs(X[0]),abs(X[1]))
    if xm*xm+S[0]>R*R: continue
    m=min(Fbox(j,X,S) for j in range(4)); n+=1
    if m>0: worst=m if worst is None or m<worst else worst; continue
    if n>400000: print('too many boxes',X,S); sys.exit()
    # split the longer scaled side
    if (X[1]-X[0])*R>(S[1]-S[0]): c=(X[0]+X[1])/2; st+=[((X[0],c),S),((c,X[1]),S)]
    else: c=(S[0]+S[1])/2; st+=[(X,(S[0],c)),(X,(c,S[1]))]
print('Step 1: F_j > 0 on the closed half disc |z| <= %s, tau = %s + %s x : PASS with %d exact rational boxes'%(R,a,b,n))
# Step 2
import numpy as np
def LD(D):
    X={0:1}; tot=[1]; s={1:9,2:27,3:27}
    for c in range(1,D+1): f=sum(s[k]*X[c-k] for k in s if k<=c); X[c]=2*f; tot.append(tot[-1]+3*f)
    return tot
L=LD(40); r=float(R); al=float(a); be=float(b)
def dist(z):
    """lower bound of the distance from 2/3 to the hull of q_j(z): best supporting direction among the normals of the edges and the directions to the vertices"""
    q=np.array([1/((1+3*z)**j*(1-z)**(3-j)) for j in range(4)])-2/3
    best=np.full(z.shape,-1.0)
    cand=[q[j]/abs(q[j]) for j in range(4)]
    for i in range(4):
        for j in range(i):
            e=q[i]-q[j]; n=1j*e/abs(e); cand+= [n,-n]
    for n in cand: best=np.maximum(best,np.min((q*np.conj(n)).real,axis=0))
    return best
def lip(z): # bound of |d q_j / d phi| on the circle, enlarged by 1 per cent for the cell
    return 1.01*r*np.max(np.array([abs(1/((1+3*z)**j*(1-z)**(3-j))*(-3*j/(1+3*z)+(3-j)/(1-z))) for j in range(4)]),axis=0)
N=2_000_000; f0=0.02; edges=np.linspace(f0,math.pi,N+1); h=(edges[1]-edges[0])/2; mid=(edges[1:]+edges[:-1])/2; z=r*np.exp(1j*mid); d=dist(z); kl=3*(d-h*lip(z)-1e-12)
assert kl.min()>0
print('Step 2: distance from 2/3 to the hull on the circle, phi >= %.2f: minimum %.5f, at phi = pi: %.5f; largest relative cell error %.2e'%(f0,d.min(),d[-1],float(np.max(h*lip(z)/d))))
# phi < f0: linear functional of step 1, |2/3 - hull| >= m y/sqrt(y^2+tau^2), m = least margin
ph=np.linspace(1e-9,f0,20001); zz=r*np.exp(1j*ph); tau=al+be*zz.real; m=np.min(np.array([(lambda q:q.real-tau*q.imag/zz.imag-2/3)(1/((1+3*zz)**j*(1-zz)**(3-j))) for j in range(4)]),axis=0); m0=m.min()*0.99
print('        margin of the functional for phi <= %.2f: %.5f'%(f0,m.min()))
for D in (3,5,8,10,17,18,35,36):
    num=2*np.minimum(1,abs(np.sin((D+1)*mid/2))+(D+1)*h/2)+r*edges[1:]/(1-r)
    I=float(np.sum(num/kl))*2*h
    I0=f0*((D+1)+r/(1-r))*math.hypot(r*f0,al+be*r)/(3*m0*r*math.sin(f0)/f0)
    C=1.0001*(I+I0)/math.pi/(1-r)
    print('D=%2d  |L| = %.6e  C_D <= %.3f  eps_D <= %.3e'%(D,L[D],C,C*r**(-D)/L[D]))
