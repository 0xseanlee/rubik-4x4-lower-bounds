import numpy as np, itertools
H=np.fromfile('halves_11.bin',dtype=np.int64)+np.fromfile('halves_12.bin',dtype=np.int64); n=H.sum(); full=H[4095]; print('words %d, all twelve dedges paired: %d = %.2e (words of outer cuts only: 2.16e-07)'%(n,full,full/n))
S=H.copy()                      # superset sums: S[m] = number of words with all dedges of m paired
for b in range(12):
    for m in range(4096):
        if not m>>b&1: S[m]+=S[m|1<<b]
pc=np.array([bin(m).count('1') for m in range(4096)])
for k in range(1,12): v=S[pc==k]/n; print('  %2d given dedges paired: share min %.3e mean %.3e max %.3e | uniform law %.3e'%(k,v.min(),v.mean(),v.max(),np.prod([(24-2*i)/((24-2*i)*(23-2*i)) for i in range(k)])))
res=[]
for m in range(4096):
    if pc[m]==6 and m&1: a,b=S[m],S[4095^m]; res.append(((full/n-a*b/n/n)/np.sqrt(a/n*b/n*(1-a/n)*(1-b/n)),a/n,b/n,m))
res.sort(); print('correlation of the events "A paired" and "B paired" over all 462 splits 6|6: min %.4f median %.4f max %.4f (relative error of every value about 1/sqrt(%d))'%(res[0][0],res[231][0],res[-1][0],full))
for r in (res[0],res[231],res[-1]): print('   corr %.4f  P(A) %.2e P(B) %.2e  A = dedges %s'%(r[0],r[1],r[2],[d for d in range(12) if r[3]>>d&1]))
print('growth with the cluster size: events "all d dedges of A paired" | "all d dedges of B paired" (2d wings each), averaged over all disjoint choices')
unif=[1.0]
for i in range(12): unif.append(unif[-1]*(24-2*i)/((24-2*i)*(23-2*i)))
for d in range(1,7):
    p=S[pc==d].mean()/n; q=S[pc==2*d].mean()/n; u,v=unif[d],unif[2*d]; print('  %2d | %2d wings: correlation %.4f (events seen %d) ; uniform law %.4f'%(2*d,2*d,(q-p*p)/(p*(1-p)),S[pc==2*d].mean(),(v-u*u)/(u*(1-u))))
