# Kernel-checked part of the corner counting argument

Run `sh formal/verify.sh` from the repository root with Lean 4.12.0
(official Linux binary, commit `dc2533473114`). With elan installed, the
`lean-toolchain` here selects that version. Only the bundled standard
library is needed. The script compiles the modules and prints the axiom
dependencies of the main results. The finite checks use kernel reduction.
The reported dependencies were subsets of the standard Lean foundations
`propext`, `Classical.choice`, and `Quot.sound`.

## Reading the proof

* [Blocks.lean](Blocks.lean) uses a three-digit base-four code. In negative
  to positive physical order the layer powers are (0, c, b, a) and the
  code is a + 4b + 16c. The corner power is a. `corner_census` gives one
  triple for each power 0 through 3, listing the number of residues at
  costs 1, 2, 3. `cost_step` proves that adding a generator raises the
  local cost by at most one. `push_sound` preserves legal alternating
  blocks under a move, including cancellation. A list stores the last
  block played at its head.
* [Axis.lean](Axis.lean) independently connects the generator lists to
  all allowed contiguous intervals and powers via `projected_iff`.
  `lower` and `realizes` prove the cost formulas give exact minimum
  single-axis word lengths in the residue graph. Only the upper bound
  on cost increase is needed to cover reachable positions.
* [Bound.lean](Bound.lean) defines the grouped recurrence `ball` for
  cumulative budget d, forbidden last axis p and target z. Each allowed
  axis, cost k and power r contributes the number of matching codes
  times the previous entry at d − k, with that axis forbidden and its
  power undone at z. The indicator of the starting target counts the
  empty word. `count` identifies the value with a list length, and
  `cover` and `listed` prove the membership criterion both ways.
  `normalize` lifts paths to words. `obstruction` proves that if the
  list is shorter than a list of distinct states in the target fiber,
  some such state cannot be reached within budget. No injectivity
  of evaluation or uniqueness of words per state is required.
* [Action.lean](Action.lean) derives the model used by `obstruction`
  from local action laws. An edge is a single allowed code in the
  anchored frame. Code zero acts trivially. A generator after a block
  on the same axis acts by code addition. A block projects to the
  specified corner turn. The projection also maps the solved state
  to the starting target.
* [Inputs.lean](Inputs.lean) checks the population arithmetic and both
  strict inequalities, and instantiates the abstract obstruction at
  budgets 32 (SSTM) and 29 (BTM), using the counts reported for rank
  123080 as hypotheses.

## Scope

The final theorems are **conditional**. The geometric action laws, the
concrete corner projection and inverse turns, the population of the
fiber, and the external evaluations of the large dynamic programs must
be justified separately. Rank 123080 itself is not formalized. The
abstract recurrence is defined by recursion over budgets. No attempt is
made to materialize the lists or evaluate those large counts in Lean.

