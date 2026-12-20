"""Price every verified exception as ordinary physical quarter turns."""
from pathlib import Path
from collections import Counter
if not __debug__:
    raise RuntimeError('Assertions required')
p=Path(__file__).resolve().parents[1]/'bt49/tail/words.txt'
cost={}
for line in p.read_text().splitlines():
    i,*word=line.split()
    assert int(i) not in cost
    cost[int(i)]=sum(1+(w[3]=='2') for w in word)
assert sorted(cost)==list(range(56)) and max(cost.values())==23
print('Exceptional BQTM prices',sorted(Counter(cost.values()).items()))
