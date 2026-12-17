# Exact verification

Run these commands from the repository root, keeping assertions enabled.

```sh
python3 -B solver/check.py --orders-only
python3 experiments/compare.py
sh experiments/verify.sh
python3 -B solver/check.py --sympy
sh formal/verify.sh
```

* The order check uses Python's standard library. The short comparison
  checks the recorded integer outputs, target conversion, residue
  multiplicities, unconditioned totals at every depth and inequalities.
  These two commands alone do not repeat the large computations.
* The shell verifier compiles [census.cpp](census.cpp) and the separate
  [bidirectional verifier](independent/README.md), runs the census, then
  both target pairs, diffs all three outputs against [results](results/)
  and reruns the numerical comparison on fresh outputs. It requires a
  POSIX shell, diff, mktemp, Python 3.10+ and g++ with unsigned __int128.
  Allow 2 GiB RAM and several minutes on one CPU. No downloads, GPU,
  random seeds or precomputed transition tables are needed.
* The full sticker tests include BFS and the optional SymPy cross-check.
  Omit --sympy for standard library only. Lean 4.12.0 checks the abstract
  proof and arithmetic, with [explicit hypotheses](../formal/README.md).

Recorded environment: Linux x86-64, GCC 14.2.0, Python 3.12.14, SymPy
1.14.0 and Lean 4.12.0. The scripts compile locally. The binaries and
temporary tables are disposable.

The [census log](results/census.txt) gives the three cost rows in power
order 0 through 3, the target population, cumulative counts at rank
123080 and across all ranks, then the smallest value, number of
deficient ranks and sum of positive deficits. [meet.txt](results/meet.txt)
is the independent check at rank 123080. [extra.txt](results/extra.txt)
checks examples attaining the same minimum value at other ranks. The
[sticker log](results/model.txt) and [Lean log](results/lean.txt)
document the other tests. See [the proof](../PROOFS.md) for interpretation.
