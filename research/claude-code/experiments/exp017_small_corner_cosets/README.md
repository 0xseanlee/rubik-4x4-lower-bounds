# CLAUDE_EXP_017 — small corner coset spaces for BTM ≥ 30 and SSTM ≥ 33

**Status: scan in progress.** The integers of finished certificates are exact; the scan itself
is in double precision.

E. Stanwood (*Lower bounds for God's number of the 4×4×4 cube*, 22 December 2026, open
problem 3) asks for the smallest index of a subgroup `H ≤ C` of the group of corner states
(`|C| = 3,674,160`) for which counting on `H\C` proves BTM ≥ 30, and SSTM ≥ 33. His values are at
most 15,309 and 76,545.

* `fullf.cpp`: words of cost ≤ 29 (BTM) or ≤ 32 (SSTM) for each corner state.
* `common.g`, `subgroups.g` (GAP): the subgroups of `C` below a given index, up to conjugacy.
* `scan.cpp`: the best ratio over all start and target cosets, for each subgroup. `agg.cpp`: a
  slower version without the summation over the twist subgroup, for cross-checks.
* `exact_verify.py`: exact integers for one subgroup, start and target, from the independent
  sticker model of EXP_015. `analyze.py`: structure of a subgroup.
