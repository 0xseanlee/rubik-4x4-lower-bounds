"""Finite model cross-checks. Run from repo root with python3 -B solver/check.py."""
import argparse
from itertools import product
from math import factorial, prod

from cube import Cube, apply, inverse


def orbit_witnesses(cube):
    """Construct a lower bound only. No group-order algorithm is assumed."""
    n = cube.n
    # A fixed order on stickers, corners first, centers last.
    def key(i):
        return -sum(x in (0, n - 1) for x in cube.stickers[i][0])

    points = sorted(cube.identity, key=key)
    rows = [dict() for _ in points]
    witnesses = []

    def sift(g):
        for i, row in zip(points, rows):
            if g[i] == i:
                continue
            if g[i] not in row:
                row[g[i]] = inverse(g)
                witnesses.append(g)
                return
            # If t[i] = g[i], replace g with inv(t) o g to fix i as well.
            g = apply(row[g[i]], g)
            assert g[i] == i

    for axis in range(3):
        for layer in range(n):
            if n != 3 or layer != 1:
                sift(cube.turn(axis, [layer]))
    # Deliberately bounded search. New entries may be used in later products.
    for k in range(100):
        if k >= len(witnesses):
            break
        g = witnesses[k]
        for h in witnesses[:k + 1]:
            sift(apply(g, h))
            sift(apply(h, g))

    for k, (i, row) in enumerate(zip(points, rows)):
        for j, t in row.items():
            assert j != i and t[j] == i
            assert all(t[l] == l for l in points[:k])
    return [1 + len(row) for row in rows if row]


def check_order(cube, use_sympy):
    n = cube.n
    corners = factorial(8) * 3**7
    orders = {2: corners,
              3: corners * factorial(12) * 2**10,
              4: corners * factorial(24)**2 // 2}
    factors = orbit_witnesses(cube)
    assert prod(factors) == orders[n], factors
    print(f'{n} labeled order lower bound', prod(factors), 'factors', factors)
    if n == 4:
        assert factors == [*range(24, 5, -3), *range(24, 1, -1), *range(24, 2, -1)]
        print('4 visible, free rotations', prod(factors) // (24**6 // 2) // 24)
        # Upper bound's corner twist invariant. Order normals cyclically with
        # positive determinant. Each turn permutes the triples by cyclic shifts.
        corners_xyz = {xyz for xyz, _ in cube.stickers if all(v in (0, 3) for v in xyz)}
        triples = {}
        for xyz in corners_xyz:
            normals = [2 * axis + (x == 3) for axis, x in enumerate(xyz)]
            if xyz.count(0) % 2:
                normals[1], normals[2] = normals[2], normals[1]
            triples[xyz] = [cube.index[xyz, f] for f in normals]
        for p in cube.moves('slice'):
            twist = 0
            for t in triples.values():
                s = triples[cube.stickers[p[t[0]]][0]]
                shift = s.index(p[t[0]])
                assert [p[i] for i in t] == s[shift:] + s[:shift]
                twist += shift
            assert twist % 3 == 0

    if use_sympy:
        from sympy.combinatorics import Permutation, PermutationGroup
        moves = cube.moves('outer' if n == 3 else 'slice', quarter_only=True)
        group = PermutationGroup([Permutation(list(p)) for p in moves])
        assert group.order() == orders[n]
        print(n, 'Schreier-Sims order', group.order())


def anchored(cube, moves):
    """Return distinct moves restoring the negative corner to its original pose."""
    # The three stickers at (0,0,0) have indices 0,1,2.
    assert all(cube.stickers[i][0] == (0, 0, 0) for i in range(3))
    aligned = set()
    for p in moves:
        candidates = [apply(p, r) for r in cube.rotations]
        q, = [g for g in candidates if g[:3] == cube.identity[:3]]
        aligned.add(q)
    return sorted(aligned)


def check_residues(cube):
    """Exhaust parallel moves and compare their corner actions to the 2-cube."""
    small = Cube(2)
    corner_indices = [cube.index[tuple(3*x for x in xyz), normal]
                      for xyz, normal in small.stickers]
    for axis in range(3):
        turns = [[cube.turn(axis, [layer], k) for k in range(4)]
                 for layer in range(4)]
        maps = {}
        for e in product(range(4), repeat=4):
            p = cube.identity
            for t, k in zip(turns, e):
                p = apply(p, t[k])
            q, = anchored(cube, [p])
            # Anchor on layer 0 by subtracting its exponent everywhere.
            residue = tuple((k - e[0]) % 4 for k in e[1:])
            assert maps.setdefault(residue, q) == q
            restricted = bytes(corner_indices.index(q[i]) for i in corner_indices)
            assert restricted == small.turn(axis, [1], residue[2])
        assert len(set(maps.values())) == 64


def shells(start, moves, max_depth=None):
    """BFS for small spaces only. State is visible colors, not sticker IDs."""
    seen = {start}
    frontier = [start]
    counts = []
    while frontier:
        counts.append(len(frontier))
        if len(counts) - 1 == max_depth:
            break
        children = []
        for state in frontier:
            table = state.ljust(256, b'\0')
            for p in moves:
                child = p.translate(table)
                if child not in seen:
                    seen.add(child)
                    children.append(child)
        frontier = children
    return counts


# https://www.jaapsch.net/puzzles/cube2.htm (joint distribution, margins)
# https://cube20.org/ and https://cube20.org/qtm/ (exact shell tables)
REF = {
    (2, False): [1, 9, 54, 321, 1847, 9992, 50136, 227536, 870072, 1887748,
                 623800, 2644],
    (2, True): [1, 6, 27, 120, 534, 2256, 8969, 33058, 114149, 360508,
                930588, 1350852, 782536, 90280, 276],
    (3, False): [1, 18, 243, 3240, 43239, 574908],
    (3, True): [1, 12, 114, 1068, 10011, 93840],
}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--sympy', action='store_true', help='also run Schreier-Sims')
    parser.add_argument('--orders-only', action='store_true', help='skip BFS')
    args = parser.parse_args()
    if not __debug__:
        parser.error('assertions must be enabled')
    for n in (2, 3, 4):
        cube = Cube(n)
        assert len(cube.rotations) == 24
        assert len(cube.identity) == 6 * n * n
        for metric in ('outer', 'slice', 'wide', 'block'):
            moves = set(cube.moves(metric))
            for p in moves:
                assert inverse(p) in moves
                assert apply(p, inverse(p)) == cube.identity
                for r in cube.rotations:
                    assert apply(apply(r, p), inverse(r)) in moves
        check_order(cube, args.sympy)
        if n == 4:
            check_residues(cube)
        if args.orders_only:
            continue
        if n < 4:
            for quarter in (False, True):
                moves = anchored(cube, cube.moves('outer', quarter))
                counts = shells(cube.solved, moves, None if n == 2 else 5)
                print(n, 'QTM' if quarter else 'FTM', counts)
                assert counts == REF[n, quarter]
        else:
            # Bruce Norskog, node 235 (2011-07-10), individual distances.
            expected = {
                ('slice', False): [1, 36, 999, 27186, 738096],
                ('slice', True): [1, 24, 450, 8328, 154035],
                ('wide', False): [1, 27, 567, 11742, 243152],
                ('wide', True): [1, 18, 261, 3732, 53379],
                ('block', False): [1, 54, 2070, 78649, 2973289],
                ('block', True): [1, 36, 972, 25962, 693356],
            }
            for (metric, quarter), reference in expected.items():
                moves = anchored(cube, cube.moves(metric, quarter))
                counts = shells(cube.solved, moves, 4)
                print(4, metric, 'quarter only' if quarter else 'all powers', counts)
                assert counts == reference


if __name__ == '__main__':
    main()
