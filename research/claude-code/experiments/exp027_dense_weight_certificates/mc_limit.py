"""Statistical look at weights that are arbitrary functions of the four contact counts (degree -> infinity), and of degree K.
Reads histograms of sample_contacts.cpp. STATISTICAL EVIDENCE ONLY."""
import sys, numpy as np
from scipy.optimize import linprog
h = sum(np.fromfile(f, dtype=np.uint64).reshape(2, 25, 13, 25, 49).astype(float) for f in sys.argv[1:])
W, U = h[0] / h[0].sum(), h[1] / h[1].sum(); nw, nu = h[0], h[1]
rho = 2.2571142498; theta = 1 / rho
idx = np.stack(np.meshgrid(*[np.arange(k) for k in (25, 13, 25, 49)], indexing='ij'), -1).reshape(-1, 4); w, u = W.ravel(), U.ravel(); cw, cu = nw.ravel(), nu.ravel()
print('samples %.3g; threshold %.4f' % (h[0].sum(), theta))
# single statistic s: ratio on s <= t
for wt in ((14, 12, 4, 5), (14, 13, 4, 4)):
    s = idx @ np.array(wt); o = np.argsort(s, kind='stable'); cs, a, b = s[o], np.cumsum(w[o]), np.cumsum(u[o])
    print('weights', wt, [(t, 'density %.2e ratio %.4f' % (b[np.searchsorted(cs, t, 'right') - 1], a[np.searchsorted(cs, t, 'right') - 1] / b[np.searchsorted(cs, t, 'right') - 1])) for t in (0, 4, 8, 12, 16, 20, 25, 30, 35, 40, 50, 60) if b[np.searchsorted(cs, t, 'right') - 1] > 0])
# coldest cells, with a held-out style check: a cell set chosen on half of the data is not available from one histogram, so
# report cells ordered by the model weight instead; the best single cells with at least 2000 uniform samples:
m = cu >= 2000; r = np.where(m, w / np.maximum(u, 1e-300), 9); o = np.argsort(r)[:12]
print('coldest cells (n_cw,n_dd,n_cc,n_wc):', [(tuple(int(z) for z in idx[i]), round(r[i], 4), '+-%.4f' % (r[i] * np.sqrt(1 / max(cw[i], 1) + 1 / cu[i])), int(cu[i])) for i in o])
# degree-K weights: LP on the sampled measure, constraint H >= 0 on the box points that carry mass or lie in a wide margin
keep = (idx[:, 0] <= 12) & (idx[:, 1] <= 8) & (idx[:, 2] <= 16) & (idx[:, 3] <= 30)
A = idx[keep].astype(float); wk, uk = w[keep], u[keep]; print('mass outside the LP box: words %.1e uniform %.1e' % (1 - wk.sum(), 1 - uk.sum()))
mu = uk @ A; sd = np.sqrt(uk @ (A - mu) ** 2); Z = (A - mu) / sd
import itertools
for K in (2, 3, 4, 5, 6):
    ex = [e for e in itertools.product(range(K + 1), repeat=4) if sum(e) <= K]
    V = np.stack([np.prod([Z[:, i] ** e[i] for i in range(4)], axis=0) for e in ex], 1)
    G = (V * uk[:, None]).T @ V; ev, Q = np.linalg.eigh(G); T = Q / np.sqrt(ev); B = V @ T; cwv, cuv = wk @ B, uk @ B; rs = np.maximum(1, np.abs(B).max(1))
    act = np.unique(np.concatenate([np.argsort(-uk)[:2000], np.random.default_rng(0).integers(0, len(A), 2000)]))
    for it in range(40):
        R = linprog(cwv, A_ub=-B[act] / rs[act, None], b_ub=np.zeros(len(act)), A_eq=cuv[None], b_eq=[1], bounds=[(None, None)] * len(ex), method='highs')
        if R.status: act = np.unique(np.concatenate([act, np.random.default_rng(it).integers(0, len(A), 4000)])); continue
        v = B @ R.x / rs; bad = np.argsort(v)[:400]; bad = bad[v[bad] < -1e-7]
        if not len(bad): break
        act = np.unique(np.concatenate([act, bad]))
    print('K=%d monomials %d best ratio %.4f  rho*ratio %.4f' % (K, len(ex), R.fun, rho * R.fun), flush=True)
