import sys,math
# usage: cfm.py words-files -- reference-files  (output of cfmitm); shares of the pruned and all-cut words from prL_10M.txt
W,U=' '.join(sys.argv[1:]).split('--'); pc=0.90707*0.43499; wpp=2.2571142498
def load(fs):
    R={}; H=0
    for f in fs.split():
        L=open(f).read().split('\n'); n=float(L[0].split()[4]); H+=float(L[0].split()[-1])
        for l in L[1:]:
            if l: v=list(map(float,l.split())); a=R.setdefault(v[0],[0]*5); a[0]+=n; a[1]+=n*v[1]; a[2]+=(n*v[2])**2; a[3]+=n*v[3]; a[4]+=(n*v[4])**2
    return {t:(a[1]/a[0],math.sqrt(a[2])/a[0],a[3]/a[0],math.sqrt(a[4])/a[0]) for t,a in R.items()},H
w,hw=load(W); u,hu=load(U); print('contact-free ends: words %d, reference %d'%(hw,hu))
for t in w:
    if u[t][0]==0 or w[t][0]==0: continue
    x=w[t]; y=u[t]; r=x[0]/y[0]; e=r*math.hypot(x[1]/x[0],y[1]/y[0]); p=x[2]/y[0]; ep=p*math.hypot(x[3]/x[2],y[1]/y[0])
    print('L <= %5.2f: share of positions %.3e | r (all words) %.4f +- %.4f | pruned words per position %.4f +- %.4f | density of the pruned all-cut words %.4f +- %.4f (needed < %.4f) | density of all all-cut words %.4f'%(t,y[0],r,e,p*wpp,ep*wpp,p/pc,ep/pc,1/(wpp*pc),r/0.43069))
