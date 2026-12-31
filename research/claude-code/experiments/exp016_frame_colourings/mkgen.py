# writes the layer-turn permutations of corner positions (8), wings (24), centres (24) and syllable costs for a metric
import sys
from model import *
metric=sys.argv[1]
cpos=sorted(set(p for (p,n) in corn)); ci={p:i for i,p in enumerate(cpos)}
out=[]
for a in range(3):
    for l in range(4):
        pc=[ci[rot(a,p)] if p[a]==C[l] else ci[p] for p in cpos]
        pw_=[wing.index(rot(a,p)) if p[a]==C[l] else i for i,p in enumerate(wing)]
        pz=[cent.index(rot(a,p)) if p[a]==C[l] else i for i,p in enumerate(cent)]
        out.append(' '.join(map(str,pc+pw_+pz)))
c=cost(metric)
out.append(' '.join(f'{u[0]}{u[1]}{u[2]}:{k}' for u,k in sorted(c.items())))
# place descriptions
out.append(' '.join('%d,%d,%d'%tuple(C.index(x) for x in p) for p in cpos+wing+cent))
open(f'gen_{metric}.txt','w').write('\n'.join(out)+'\n')
