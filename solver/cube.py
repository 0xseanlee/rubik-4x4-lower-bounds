"""Sticker model for order 2 through 4 cubes. Coordinates are right-handed."""
from itertools import product


def apply(state, p):
    """Apply pullback permutation p to color or sticker bytes, including another p."""
    if len(state) != len(p):
        raise ValueError("unequal sizes")
    return p.translate(state.ljust(256, b'\0'))


def inverse(p):
    out = bytearray(len(p))
    for dest, src in enumerate(p):
        out[src] = dest
    return bytes(out)


class Cube:
    def __init__(self, n):
        if n not in (2, 3, 4):
            raise ValueError(n)
        self.n = n
        # Each sticker is the boundary coordinate of a cubie and an outward
        # normal. Encode -x,+x,-y,+y,-z,+z as 0 through 5.
        self.stickers = tuple(
            (xyz, normal)
            for xyz in product(range(n), repeat=3)
            for normal in range(6)
            if xyz[normal // 2] == (normal % 2) * (n - 1)
        )
        self.index = {s: i for i, s in enumerate(self.stickers)}
        self.identity = bytes(range(len(self.stickers)))
        self.solved = bytes(face for _, face in self.stickers)
        rotations = [self.identity]
        quarter = [self.turn(axis, range(n)) for axis in range(3)]
        for p in rotations:
            for q in quarter:
                r = apply(p, q)
                if r not in rotations:
                    rotations.append(r)
        self.rotations = tuple(rotations)

    def turn(self, axis, layers, amount=1):
        """Positive quarter turn uses the right-hand rule around the axis (0=x, 1=y, 2=z)."""
        layers = set(layers)
        if axis not in range(3) or not layers <= set(range(self.n)):
            raise ValueError((axis, layers))
        u, v = (axis + 1) % 3, (axis + 2) % 3
        p = bytearray(self.identity)
        for i, (xyz, face) in enumerate(self.stickers):
            if xyz[axis] not in layers:
                continue
            xyz = list(xyz)
            for _ in range(amount % 4):
                xyz[u], xyz[v] = self.n - 1 - xyz[v], xyz[u]
                k, side = divmod(face, 2)
                if k == u:
                    face = 2 * v + side
                elif k == v:
                    face = 2 * u + 1 - side
            p[self.index[tuple(xyz), face]] = i
        return bytes(p)

    def moves(self, metric, quarter_only=False):
        """All generators in a fixed frame, without identifying rotations."""
        n = self.n
        if metric == 'slice':
            blocks = [(i,) for i in range(n)]
        elif metric == 'block':
            blocks = [range(i, j) for i in range(n) for j in range(i + 1, n + 1)
                      if j - i < n]
        elif metric in ('outer', 'wide'):
            blocks = [(0,), (n - 1,)]
            if metric == 'wide' and n >= 3:
                blocks.extend([(0, 1), (n - 2, n - 1)])
        else:
            raise ValueError(metric)
        return tuple(self.turn(axis, block, q)
                     for axis in range(3)
                     for block in blocks
                     for q in ((1, 3) if quarter_only else (1, 2, 3)))

    def canonical(self, state):
        """Lexicographically least representative under spatial reorientation."""
        return min(apply(state, p) for p in self.rotations)
