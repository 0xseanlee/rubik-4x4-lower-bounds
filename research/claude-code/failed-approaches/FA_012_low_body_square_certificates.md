# FA_012 — Squares of low-degree polynomials in adjacency modes (OBTM 36)

Status: **FAILED at feasible size** for the families tried. EXPERIMENTAL EVIDENCE, not an impossibility theorem.

**Idea.** By CLAUDE_BARRIER_005 (Theorem 1), any weight g ≥ 0 with E_words[g] < θ·E_uniform[g], θ = 0.4430, proves OBTM ≥ 36.
If g = q² with q a k-body polynomial, then E_words[g] is an exact recursion on 2k-tuples of places. No L² bound is needed,
so the integrality barrier does not apply.

**What was tried (EXP_022).** The features are the leading "preserved adjacency" modes of the exact pair marginals at D = 35.
Best ratios found by Monte Carlo:

| q | bodies in g | ratio |
|---|---|---|
| linear in 10 features | 4 | 0.776 |
| quadratic in 10 features | 8 | 0.667 (held out) |
| cubic in 4 features | 12 | 0.627 |
| degree 7 in one feature | 28 | 0.50 |
| needed | | 0.443 |

**Why it fails.** Cold positions have few preserved adjacencies, and an adjacency count cannot be negative. The cold side is a
short tail next to the bulk, so a low-degree polynomial cannot isolate it. About 32 to 40 bodies would be needed.

**What would revive it.**
* A feature with a long cold tail.
* A cheap exact recursion for one-parameter exponential weights exp(−s·count). Their transfer operator is not low-body.
* Cyclic combinations of large quotients (BARRIER_005, Theorem 3, shows that acyclic ones give nothing).
