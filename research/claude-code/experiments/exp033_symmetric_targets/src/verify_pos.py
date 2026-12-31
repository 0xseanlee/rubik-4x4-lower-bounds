# Independent check of the refuting positions (exact integers, no code shared with phase3.cpp except the ordering of the output string).
# x = J-part a, then the pons asinorum (cuts 1 and 3 by a half turn on every axis), then J-part b.  Everything is rebuilt from cubie coordinates and orientation vectors.
import itertools,sys
from collections import Counter
FAC=[(ax,s,i,j) for ax in range(3) for s in range(2) for i in range(4) for j in range(4)]
def geom(f):
    ax,s,i,j=f; p=[0]*3; n=[0]*3; p[ax]=3*s; p[(ax+1)%3]=i; p[(ax+2)%3]=j; n[ax]=1 if s else -1; return tuple(p),tuple(n)
G=[geom(f) for f in FAC]; IX={g:k for k,g in enumerate(G)}
def rot(ax,g):
    p,n=g; b,d=(ax+1)%3,(ax+2)%3; q=list(p); m=list(n); q[b]=3-p[d]; q[d]=p[b]; m[b]=-n[d]; m[d]=n[b]; return tuple(q),tuple(m)
def cut(ax,k,e):
    r=[]
    for g in G:
        h=g
        if g[0][ax]>=k:
            for _ in range(e): h=rot(ax,h)
        r.append(IX[h])
    return tuple(r)
idn=tuple(range(96)); mul=lambda a,b: tuple(b[x] for x in a)      # first a, then b
L={(ax,e):cut(ax,2,e) for ax in range(3) for e in (1,2,3)}
sig=[IX[(tuple(g[0][(x-1)%3] for x in range(3)),tuple(g[1][(x-1)%3] for x in range(3)))] for g in G]
assert all(tuple(sig[cut(ax,k,e)[q]] for q in range(96))==tuple(cut((ax+1)%3,k,e)[sig[q]] for q in range(96)) for ax in range(3) for k in (1,2,3) for e in (1,2,3))
Y=idn
for ax in range(3):
    for k in (1,3): Y=mul(Y,cut(ax,k,2))
colour=lambda k: 2*FAC[k][0]+FAC[k][1]
def pos(x):
    c=[0]*96
    for q in range(96): c[x[q]]=colour(q)
    return c
sc=lambda c: 2*((c//2+1)%3)+c%2
def sigma_fixed(c): return all(c[sig[f]]==sc(c[f]) for f in range(96))
def contact_free(c):
    pairs={}
    for k,(p,n) in enumerate(G):
        for ax in range(3):
            if n[ax]==0 and p[ax]<3:
                q=list(p); q[ax]+=1; pairs.setdefault((p,tuple(q)),[]).append((k,IX[(tuple(q),n)]))
    assert len(pairs)==108
    return not any(all(c[a]==c[b] for a,b in v) for v in pairs.values())
# short J-words
def jw(w):
    x=idn
    for ax,e in w: x=mul(x,L[ax,e])
    return x
if __name__=='__main__':
    # smallest J-elements fixed by sigma, by enumeration of all words of cost <= 5
    reach={}
    fr=[((),idn)]
    for c in range(0,6):
        for w,x in fr: reach.setdefault(x,[]).append(w)
        if c==5: break
        fr=[(w+((ax,e),),mul(x,L[ax,e])) for w,x in fr for ax in range(3) if not w or w[-1][0]!=ax for e in (1,2,3)]
    small=[(min(len(w) for w in ws),x,ws) for x,ws in reach.items() if all(sig[x[q]]==x[sig[q]] for q in range(96))]
    small.sort(key=lambda t:t[0])
    for d,x,ws in small: print('sigma-fixed element of J: cost',d,'words by cost',dict(Counter(len(w) for w in ws)),'example',ws[0])

    def parse(t): return [('xyz'.index(u[0]),int(u[1])) for u in t.split()]
    want={l.split()[1]+','+l.split()[2]:l.split()[4] for l in open(sys.argv[1])} if len(sys.argv)>1 else {}
    for name,first,second in (('41,2','x1 z2 y2 z1 x2 y1 z2 y2 x1','x2 z2 y2 x2'),('52,1','x2 y2 x3 y1 x2 z1 x3 y2 x2','x2 y2 z2 x2')):
        A,B=jw(parse(first)),jw(parse(second)); x=mul(mul(A,Y),B); c=pos(x); s=''.join(map(str,c))
        assert all(sig[z[q]]==z[sig[q]] for z in (A,B,Y) for q in range(96))
        print('position',name,'| J-parts and pons fixed by sigma: yes | coloured position sigma-fixed:',sigma_fixed(c),'| contact-free:',contact_free(c),'| same colouring as the C++ program:',(want.get(name)==s) if want else 'not compared')
        print('  colouring',s)
    print('pons asinorum alone contact-free:',contact_free(pos(Y)),' solved contact-free:',contact_free(pos(idn)))
