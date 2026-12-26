# FA_013 — Additive potentials (cost partitioning) from small components

Status: **FAILED for OBTM 36 and BTM 31** with the components listed below. The cap is a THEOREM plus an exact enumeration
(single precision, outward margins; one implementation in C++, spot-checked by a Python version).

**Setting.** φ(x) = Σ_i φ_i(x_i), where x_i is the state of component i (a set of pieces). Let c_i(m) be the largest increase of φ_i
under the move m. If Σ_i c_i(m) ≤ 1 for all moves m, then d(x) ≥ φ(x) − φ(solved). Such sums can beat every single component
(Astra, ASTRA_VII_002; CLAUDE_AUDIT_006 §2). How far can they go?

**Proposition (dual bound).** For each i let w_i be a random word that takes the solved state of component i to x_i. Then
φ(x) − φ(solved) ≤ Σ_m max_i E[number of m in w_i].

*Proof.* φ_i(x_i) − φ_i(solved) ≤ Σ_m c_i(m)·E[#m in w_i], and c_i ≥ 0 because m permutes a finite set. Sum over i and use
Σ_i c_i(m) ≤ 1. ∎

The bound does not grow with the number of components, as long as their words use the moves in a similar way.

**Choice of words.** w_i = (random geodesic to y)·r with r uniform of length t and y = x_i·r⁻¹. The suffix r spreads the use of moves.
The expected use is computed exactly for all x_i and all solved starts, and the worst case is taken move by move.

| components | states | OBTM cap | t |
|---|---|---|---|
| any three labelled wings (all 2024 starts) | 12,144 | 26.48 | 9 |
| one centre colour (6 faces) | 10,626 | below the row above, move by move | 5 |
| all seven corners | 3,674,160 | below the first row, move by move | 8 |
| **any number of components of these types** | | **26.48** | |

* The 27 OBTM block moves are also BTM moves of cost 1, so the same cap holds in BTM.
* **26.48 < 31 and 26.48 < 36.** So no additive potential from these components proves either target.
* The cap is not tight. The gains actually found are ≤ 1 over the best component.

**What is not excluded.** Larger components (four or more wings, mixed components), and potentials that are not sums. A component
with k pieces adds about log(24)/log(growth) ≈ 1 per wing to the distance, so the cap would rise slowly (HEURISTIC).

Programs: `experiments/exp026_additive_caps/` (`gen.py`, `addcap.cpp`, `common.py`).
