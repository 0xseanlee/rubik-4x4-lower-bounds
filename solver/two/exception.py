"""Check whether all three choices of distinguished pair can be exceptional."""
import hashlib
from pathlib import Path
import struct
import sys
if not __debug__:
    raise RuntimeError('Assertions required')

reps,words=[Path(p).read_bytes() for p in sys.argv[1:]]
for name,b in zip(('reps','words10'),(reps,words)):
    assert hashlib.sha256(b).hexdigest()+'  '+name in (Path(__file__).resolve().parents[1]/'ten/hashes.sha256').read_text().splitlines()
def profile(a):
    return sorted(((a>>k)&255).bit_count() for k in (0,8,16))
bad=[]
for j,(v,) in enumerate(struct.iter_unpack('<Q',words)):
    if sum(((v>>(6*k))&63)%3==2 for k in range(10))>=6:
        a,b,c,p=struct.unpack_from('<IIII',reps,16*j)
        bad.append((j,a,b,c,p))
assert bad==[(429733,198413,7084050,67076,1)]
j,a,b,c,p=bad[0]
profiles=[profile(x) for x in (a,b,a^b^0xffffff)]
assert profiles==[[2,3,3],[2,2,4],[2,3,3]]
print('exception',j,a,b,c,p,'profiles',profiles)
