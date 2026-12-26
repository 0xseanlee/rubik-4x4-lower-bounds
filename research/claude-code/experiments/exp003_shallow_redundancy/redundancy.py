"""CLAUDE_EXP_003: exact-weight alternating-syllable word counts A_d versus
reported exact-distance position counts (Norskog 2011, also reproduced by the
repository's audit/shallow_audit.log for BTM). Exact integers.
Per-axis row sums s_k of the cost table (63 nonzero anchored residues per axis):
  OBTM: s1=9  s2=27 s3=27   (computed in CLAUDE_EXP_001)
  BTM : s1=18 s2=43 s3=2    (PROOFS.md table, reproduced in CLAUDE_EXP_001)
A_0=1, A_d = sum_{k=1}^{min(d,3)} (2+[k=d]) s_k A_{d-k}.
"""
rows = {"OBTM": [9, 27, 27], "BTM": [18, 43, 2]}
positions = {  # exact distance shells, positions column (Norskog, forum node 235)
    "OBTM": [1, 27, 567, 11742, 243152],
    "BTM":  [1, 54, 2070, 78649, 2973289],
}
for m, s in rows.items():
    A = [1]
    for d in range(1, 41):
        A.append(sum((2 + (k == d)) * s[k-1] * A[d-k] for k in range(1, min(d, 3) + 1)))
    print(m, "A_d d<=6:", A[:7])
    for d, p in enumerate(positions[m]):
        print(f"  d={d} words={A[d]} positions={p} words-positions={A[d]-p} "
              f"redundant_fraction={(A[d]-p)/A[d]:.6f}")
    print(f"  asymptotic ratio A_40/A_39 = {A[40]/A[39]:.6f}")
