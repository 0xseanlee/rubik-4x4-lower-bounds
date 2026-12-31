# growth of the restricted correlation with the size of the wing cluster: {k wings} | {2 corners or 2 labelled centre slots}, k = 2,3,4, from one exact six-piece density (4 wings first, 2 others last)
# relative to the product of the two cluster laws (no slot exclusion between different piece types). Projections by Gram matrices (sparse), double precision.
import numpy as np, sys, itertools, scipy.sparse as sp
f,note=sys.argv[1],sys.argv[2]
P=np.fromfile(f,dtype=np.float32).reshape(24,24,24,24,576).astype(np.float64); P/=P.sum()
def ind(idx,w,k,o):      # sparse columns w(x)*1[x_T = value], T of size o
    d=[(idx//24**(k-1-j))%24 for j in range(k)]; blocks=[]
    for T in itertools.combinations(range(k),o):
        key=np.zeros(len(idx),int)
        for j in T: key=key*24+d[j]
        blocks.append(sp.csr_matrix((w,(np.arange(len(idx)),key)),shape=(len(idx),24**o)))
    return sp.hstack(blocks).tocsr()
def top(G): return np.sqrt(max(np.linalg.eigvalsh((G+G.T)/2)[-1],0))
print(note,flush=True)
for k,sub in ((2,(0,1)),(2,(2,3)),(2,(0,2)),(3,(0,1,2)),(3,(1,2,3)),(4,(0,1,2,3))):
    ax=tuple(i for i in range(4) if i not in sub); M=(P.sum(ax) if ax else P).reshape(24**k,576); ia=np.where(M.sum(1)>0)[0]; ib=np.where(M.sum(0)>0)[0]; M=M[np.ix_(ia,ib)]
    sa=np.sqrt(M.sum(1)); sb=np.sqrt(M.sum(0)); K=M/sa[:,None]/sb[None,:]-np.outer(sa,sb); G0=K.T@K
    B=ind(ib,sb,2,1).toarray(); U,s,_=np.linalg.svd(B,full_matrices=False); B=U[:,s>1e-9*s[0]]; K-=(K@B)@B.T; G=K.T@K
    out='  wings %-13s | 2 others: rho %.5f'%(sub,top(G0))
    for o in (1,2,3):
        if o>=k and not (o==k): continue
        if o>k or o==3 and k<4: continue
        if o==k: continue
        C=ind(ia,sa,k,o); g=(C.T@C).toarray(); c=C.T@K; e,V=np.linalg.eigh(g); ok=e>1e-10*e[-1]; Y=(V[:,ok].T@c)/np.sqrt(e[ok])[:,None]; G2=G-Y.T@Y
        out+=' ; beyond one piece there and %d piece%s here: rho %.6f HS %.5f'%(o,'s' if o>1 else '',top(G2),np.sqrt(max(np.trace(G2),0)))
        if o==2: break
    print(out,flush=True)
