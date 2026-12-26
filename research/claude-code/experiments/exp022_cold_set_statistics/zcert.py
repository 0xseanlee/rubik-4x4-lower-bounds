import re,math,sys
def rd(f):
    t=open(f).read(); return int(re.search(r'n (\d+)',t)[1]),[(a,int(b)) for a,b in re.findall(r'L<=(-?[\d.]+): (\d+)',t)]
nw,W=rd(sys.argv[1]); nu,U=rd(sys.argv[2]); th=float(sys.argv[3])
from math import lgamma,log,exp
for (c,x),(_,y) in zip(W,U):
    r=(x/nw)/(y/nu); se=r*math.sqrt(1/x+1/y)
    # exact conditional test: under H0 (ratio>=th), given x+y, x ~ stochastically >= Bin(x+y, p0), p0 = th*nw/(th*nw+nu)
    p0=th*nw/(th*nw+nu); n=x+y; lb=lambda k: lgamma(n+1)-lgamma(k+1)-lgamma(n-k+1)+k*log(p0)+(n-k)*log(1-p0)
    m=lb(x); s=sum(exp(lb(k)-m) for k in range(max(0,x-4000),x+1)); lp=(m+log(s))/log(10)
    print('L<=%s n_w=%d n_u=%d P_u=%.3e ratio=%.4f +- %.4f  threshold=%.6f  words/position on S=%.4f  log10 p-value=%.1f'%(c,x,y,y/nu,r,se,th,r/th,lp))
