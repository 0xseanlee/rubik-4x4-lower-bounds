"""Exact checks of the two output formats. No solver imports or external packages."""
from itertools import permutations, product
from math import factorial
from pathlib import Path
import sys

if not __debug__:
    raise RuntimeError("Assertions must be enabled")
root = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).parent / "results"
fiber = factorial(24)**2 // factorial(4)**6
n = factorial(7)*3**6
assert n * fiber == 7401196841564901869874093974498574336000000000


def rank(p, twists):
    """Convert the independent local-frame coordinates to census.cpp's rank."""
    assert sum(twists) % 3 == 0 and len(twists) == 7
    index = list(permutations(range(1, 8))).index(tuple(p))
    for src, t in zip(p[:6], twists[:6]):
        index = 3*index + (t if src.bit_count() % 2 else -t % 3)
    return index


def rows(metric):
    """Compute costs by a third method, using the 4 cyclic boundary differences."""
    counts = [[0]*4 for _ in range(3)]
    for a, b, c in product(range(4), repeat=3):
        v = [0, c, b, a]
        if v == [0]*4:
            continue
        if metric == "SSTM":
            cost = 4 - max(map(v.count, range(4)))
        else:
            # Each interval transfers an arbitrary nonzero amount between two
            # boundaries modulo 4. Pair opposite nonzero differences if possible.
            dif = [(v[i] - v[i-1]) % 4 for i in range(4)]
            support = 4 - dif.count(0)
            pair = any((dif[0] + d) % 4 == 0 for d in dif[1:])
            cost = support - 1 - int(support == 4 and pair)
        counts[cost-1][a] += 1
    return counts


def read_meet(name):
    data = {}
    for line in (root / name).read_text().splitlines():
        m, d, x = line.split()
        assert m not in data
        data[m] = int(d), int(x)
    assert set(data) == {"SSTM", "BTM"}
    return data


assert rank([1,3,5,2,4,6,7], [2,2,2,1,1,1,0]) == 123080
assert rank([7,1,6,3,4,2,5], [0,2,1,0,0,2,1]) == 3225314
assert rank([2,7,5,3,1,4,6], [1,0,2,0,1,0,2]) == 1019415
primary = read_meet("meet.txt")
other = read_meet("extra.txt")
lines = iter((root / "census.txt").read_text().splitlines())
for m, depth in (("SSTM", 32), ("BTM", 29)):
    assert next(lines) == f"{m} {depth}"
    k = rows(m)
    assert [list(map(int, next(lines).split())) for _ in range(3)] == k
    assert next(lines) == f"fiber {fiber}"
    exact = [1]
    prev = 0
    for d in range(1, depth+1):
        # Three choices of axis on the empty word, two thereafter.
        exact.append(sum(sum(row) * exact[d-i] * (3 if i == d else 2)
                         for i, row in enumerate(k, 1) if i <= d))
        fields = next(lines).split()
        target = int(fields[3])
        assert prev <= target <= sum(exact)
        assert fields == ["d", str(d), "target", str(target), "total", str(sum(exact))]
        prev = target
    assert sum(exact[:-1]) < n*fiber < sum(exact)
    assert primary[m] == (depth, target) and target < fiber
    minimum = int(next(lines).split()[1])
    # The second implementation uses a different minimizer from the first
    # index printed by the census. Its value should equal the census minimum.
    assert other[m] == (depth, minimum)
    deficient = int(next(lines).split()[1])
    missing = int(next(lines).split()[1])
    assert 1 <= deficient <= n and fiber-minimum <= missing <= deficient*(fiber-minimum)
    assert 10000*missing > (109 if m == "SSTM" else 784)*n*fiber
    print(m, "budget", depth, "rank 123080", target, "shortfall", fiber-target)
assert next(lines, None) is None
