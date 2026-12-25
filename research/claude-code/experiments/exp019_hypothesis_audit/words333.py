# Canonical-word counts of the 3x3x3 (HTM and QTM), divided by the number of positions.
# Syllables per axis, consecutive syllables on different axes (3 axes).
N3 = 43252003274489856000
def cumulative(syl, L):
    e = [0] * (L + 1)
    for k in range(1, L + 1):
        e[k] = sum(n * (1 if k == c else 2 * e[k - c]) for c, n in syl.items() if c <= k)
    cum = [1]
    for k in range(1, L + 1):
        cum.append(cum[-1] + 3 * e[k])
    return cum
htm = cumulative({1: 6, 2: 9}, 26)          # one face (6 turns) or both faces (9 pairs)
face = {1: 2, 2: 1}                           # QTM per face: quarter turns cost 1, half turn cost 2
syl = {}
for c, n in face.items(): syl[c] = syl.get(c, 0) + 2 * n
for c1, n1 in face.items():
    for c2, n2 in face.items(): syl[c1 + c2] = syl.get(c1 + c2, 0) + n1 * n2
qtm = cumulative(syl, 30)
for d in range(16, 21): print("HTM", d, "%.4g" % (htm[d] / N3))
for d in range(20, 27): print("QTM", d, "%.4g" % (qtm[d] / N3))
