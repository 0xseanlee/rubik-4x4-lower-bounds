# spec.py CORNERS WINGLABELS CENTREGROUPS  e.g.  spec.py aaaaaaaa 1:w,2:v aabbbb  -> 56-char colour spec
import sys
f=list(map(int,open(__import__('os').path.join(__import__('os').path.dirname(__file__),'faces.txt')).read().split()))
c=sys.argv[1]; w=['x']*24
if sys.argv[2]!='-':
    for t in sys.argv[2].split(','): i,ch=t.split(':'); w[int(i)]=ch
z=''.join(sys.argv[3][x] for x in f) if len(sys.argv[3])==6 else sys.argv[3]
s=c+''.join(w)+z.replace('a','A').replace('b','B').replace('c','C')
assert len(s)==56; print(s)
