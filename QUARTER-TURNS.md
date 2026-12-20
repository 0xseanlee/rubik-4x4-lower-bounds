# Quarter turns on the ordinary 4×4×4 cube

This package supplies the arguments, source and verification records for the
[20 December update](RESEARCH-UPDATE-2026-12-20.md). It is an AI-assisted
research result coordinated by 0xseanlee. Independent implementations
here are checks within the project. External peer review and a complete
formal proof are outstanding. No claim of priority is made.

G is the largest minimum distance to solved. Four centers of the same color
are interchangeable. Proper rotations are free. Choose a contiguous
interval of one to three layers and turn it by ±90°. In SSQTM the
interval must be a singleton. In OBQTM it must touch an exterior face.
In BQTM it may be any such interval. Two quarters on the same interval
implement a half turn. The corresponding SSTM, OBTM and BTM also allow
that half turn for a cost of one.

## What the certificates establish

| Statement | Status | Where to begin |
|---|---|---|
| SSQTM G ≥ 38 | Computer-assisted lower-bound argument, independent of the external upper-bound searches | [Counting proof](experiments/quarter/README.md) |
| BQTM G ≤ 75 | Conditional, 15 + 8 + 26 + 26 | [Changing the distinguished pair](solver/two/README.md) |
| SSQTM G ≤ 82 | Conditional, 19 + 9 + 28 + 26 | [Single-layer transfer](solver/transfer/README.md) |
| OBQTM G ≤ 85 | Conditional, 29 + 30 + 26 | [Outer-block transfer](solver/transfer/WIDE.md) |

None of these results determines an exact God's Number.

### Why the lower bound is 38

Fix the anchored corner target at rank 123080. A single-layer
quarter changes the sign of the corner permutation times the sign of
the wing permutation. Rigid rotations keep this sign. The target
completions with starting sign therefore require even lengths.
To cover them through 37 one must cover them through 36.

| Quantity | Exact value |
|---|---:|
| Completions with starting sign | 1007195772852148772763583237324800000000 |
| Covering words of even cost through 36 | 516558309204839324658795491559030915072 |
| Minimum number missed in this half of the fiber | 490637463647309448104787745765769084928 |

See the [population argument](PROOFS.md), [constructive cycle
certificate](solver/GENERATORS.md) and [equitable partition](experiments/runs/README.md).
The forward count checks all 11,022,480 corner-axis flags.
The split calculation uses all 3,674,160 corner maps without the
partition. Compare [the forward record](experiments/results/even.txt)
and [the second record](experiments/results/split-quarter.txt).
The scripts also check the positive deficit and sign law. This proves
existence by counting, without specifying one hardest coloring.

### Exactly what is conditional

F means that the opposite center pairs occupy axes with an allowed split
of the distinguished pair and even wing sign. E adds the [signed wing
cut](solver/bt49/SEVEN.md). T means a legal 3×3 collapse in the actual
center frame. Each implication assumes the external [3×3 face QTM bound
of 26](https://www.cube20.org/qtm/). The following 4×4 coverage statements
are additional assumptions.

* **BQTM** requires every first-stage record, for each choice of distinguished
  pair, to lie within nine BTM of F or in Seth's pinned depth-ten list.
  It also requires every E outside [the 56 specified keys](solver/bt49/tail/README.md)
  to reach T in at most 14 stage-3 moves using the allowed half turns
  and outer quarters. The 56 exceptions are covered here by explicit words.
  [The list audit](solver/ten/README.md) verifies paths for every supplied
  row. It cannot rule out omissions from the list.
* **SSQTM** requires F within 11 SSTM from every input and T within 15
  SSTM from every E.
* **OBQTM** requires F within 11 OBTM or E within 16 OBTM from every
  input and T within 16 OBTM from every E.

The [Byun and Lv source comparison](solver/transfer/CONVENTIONS.md)
specifies the H3 alphabets, the wing-sign argument relaxing the
terminal alphabet in the last two rows, and the limits of the audit.
The universal continuation premise matters whenever shortening changes
a stage endpoint. A reported full-cube half-turn bound alone does not
supply any of these stage hypotheses.

[The one-outer-quarter proof](solver/quarters/README.md) controls
expensive terminal words. [The signed-cut certificate](solver/eight/README.md)
and its [two variants](solver/transfer/README.md) give F to E within
8, 9 and 10 quarters for BQTM, SSQTM and OBQTM respectively.
The proofs cover arbitrary wing matchings by eliminating missed legal
cuts. A nonempty residual smaller than 1024 suffices. All code and
results use the upper-bound direction of the finite checks. No
assumption that the stage lengths are optimal is needed.

## Reproduce the package

Use a fresh checkout on little-endian Linux x86-64. Use Python 3.10+
with assertions enabled, g++ with C++20 and unsigned 128-bit arithmetic,
Node.js 20 or newer, POSIX shell, coreutils, diff and tar. For the list
audit use a CPU with BMI2 and POPCNT. The optional formal replay uses
the official Lean 4.12.0 build on PATH. Allow at least 4 GiB RAM and
2 GiB scratch space and time for the full searches. Run from the root.

| Command | Verification |
|---|---|
| `sh verify_quarter_turns.sh quick` | Manifest, stored SSQTM totals, signs, generator words, all 56 reductions and their prices |
| `sh verify_quarter_turns.sh lower` | Rebuild both SSQTM counts and compare with the exact logs |
| `sh verify_quarter_turns.sh upper` | Rebuild the finite shortening, signed-cut and terminal checks without network access |
| `sh verify_quarter_turns.sh formal` | Compile the lower and upper modules and compare the axiom reports |
| `sh verify_quarter_turns.sh list` | Retrieve pinned inputs with curl, check hashes and replay the BQTM list |
| `sh verify_quarter_turns.sh all` | Run all of the above sequentially |

For a fully offline run after obtaining the [external inputs](solver/bt49/README.md),
append the absolute paths to the BT50 source directory and tar archive
to `list` or `all`. The list check does not run the upstream full
coverage computations. The digest file covers the proof sources,
dependencies and expected records for this package. The full archive
and transient generated tables are not included.

Lean checks the lower-bound implication through
[`Blocks.Quarter.concrete38`](formal/Sign.lean), including the sign
law and the passage from full fiber size to equal-sign populations.
It still requires the concrete population and numerical count.
[The upper-bound modules](formal/TRANSFER.md) prove composition
and quarter conversion under explicit hypotheses. The large searches
remain outside the kernel. The [lower](formal/quarters.txt) and
[upper](formal/transfer.txt) reports record dependencies.
