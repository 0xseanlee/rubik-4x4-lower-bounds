"""CLAUDE_EXP_006 independent check: exact count of R-free alternating words.

Pure Python big integers, written separately from pruned.cpp and using a
different automaton: a state is the longest suffix of the current word that is a
proper prefix of a pattern OR a single syllable, stored as a tuple and found by
direct suffix search (no failure links).  Costs come from verify_sticker.py's
physical BFS (imported by path).
Usage: python3 pruned_check.py METRIC WMAX D FILE
"""
import importlib.util, os, sys
here = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("vs", os.path.join(here, "../exp004_labeled_ball/verify_sticker.py"))
vs = importlib.util.module_from_spec(spec); spec.loader.exec_module(vs)
metric, WM, D, fn = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), sys.argv[4]
cost = vs.metric_costs(metric); wt = [cost[c] for _, c, _ in vs.SYL]
bad, pre = set(), {(s,) for s in range(189)} | {()}
for line in open(fn):
    a, y, _, _ = line.split("|")
    if int(a.split()[0]) > WM: continue
    y = tuple(map(int, y.split())); bad.add(y)
    for i in range(1, len(y)): pre.add(y[:i])
states = sorted(pre); idx = {u: i for i, u in enumerate(states)}
trans = []
for u in states:
    row = {1: [], 2: [], 3: []}
    for s in range(189):
        if u and s // 63 == u[-1] // 63: continue
        v = u + (s,)
        if any(v[i:] in bad for i in range(len(v))): continue
        for i in range(len(v)):
            if v[i:] in idx: row[wt[s]].append(idx[v[i:]]); break
    trans.append(row)
n = len(states); hist = [[0] * n]; hist[0][idx[()]] = 1; tot = 1
for d in range(1, D + 1):
    cur = [0] * n
    for k in (1, 2, 3):
        if d < k: continue
        for u, x in enumerate(hist[d - k]):
            if x:
                for v in trans[u][k]: cur[v] += x
    if d >= 3: hist[d - 3] = None
    hist.append(cur); tot += sum(cur)
print(f"{metric} patterns<= {WM}: {len(bad)}, states {n}, exact cum T_<={D} = {tot}")
