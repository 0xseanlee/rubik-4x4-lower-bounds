# CLAUDE_EXP_027 — Exact evaluation of dense contact weights for OBTM at D = 35

Status: COMPUTATIONALLY CERTIFIED numbers, no bound. **OBTM ≥ 36 stays OPEN.** Theory and theorem statements:
`../../proofs/CLAUDE_PROOF_005_contact_weight.md`. Outcome and limits: `../../failed-approaches/FA_014_contact_weights.md`.

## Result

g(x) = (107 − s)(108 − s)/2, s = 14 n_cw + 12 n_dd + 4 n_cc + 5 (n_wc1 + n_wc2).
Σ_w g = 11478552051746564696417246382705482662288467528720, Σ_x g = 6273670572854351903103852883561521610752000000000,
quotient 1.8296389519. A certificate needs a quotient < 1.

## Files

| file | purpose |
|---|---|
| `model.py`, `gen_types.py` | slot model; writes `types.bin` for the evaluator |
| `kdp.cpp` | exact evaluator for k-tuples of contacts (three 60-bit primes) |
| `combine.py`, `moments.py` | Chinese remainder theorem, exact fractions |
| `lp_contacts.py` | exact optimal weight of degree ≤ K with primal and dual certificate |
| `integer_inequality.py` | both sides of the inequality as integers |
| `brute_words.py`, `check_brute.py`, `enum_contacts.cpp`, `check_enum.py` | exhaustive checks for D ≤ 6 |
| `indep_check.py` | second method at D = 35 without symmetry reduction |
| `witness.cpp`, `check_witness.py` | explicit legal positions for the dual support |
| `gen_sampler.py`, `sample_contacts.cpp`, `mc_limit.py` | sampling (evidence only) |
| `toy222.py` | test on the 2×2×2 (half-turn metric, diameter 11) |
| `output/` | all 55 exact products (`moments_D35/`), certificates, witnesses, logs, histograms of the samples |

## Reproduce

```
W=/tmp/exp027; mkdir -p $W/out; g++ -O3 -march=native -fopenmp -o $W/kdp kdp.cpp; python3 gen_types.py $W/types.bin
$W/kdp $W/types.bin 35 cw cw > $W/out/D35_cw_cw.txt      # one file per multiset of 1..3 of: cw dd cc wc1 wc2 (all 55: output/logs/run2_k23.sh)
python3 lp_contacts.py output/moments_D35 2 cw,dd,cc,wc $W/K2.json; python3 lp_contacts.py output/moments_D35 3 cw,dd,cc,wc $W/K3.json
python3 integer_inequality.py output/moments_D35
OUT=$W/sampler.bin python3 gen_sampler.py; g++ -O3 -march=native -fopenmp -o $W/enum enum_contacts.cpp; $W/enum $W/sampler.bin 6 > $W/enum6.txt
python3 check_enum.py output/moments_D35 6 $W/enum6.txt; python3 indep_check.py output/moments_D35 cw cw; python3 check_witness.py output/witness_K2.txt output/witness_K3.txt
```

## Cost (measured, 2 threads)

| product | orbits | time | peak memory |
|---|---|---|---|
| one contact | 72 | < 0.1 s | 0.01 GB |
| cw·cw | 20,880 | 0.2 s | 0.01 GB |
| cw·wc1·wc2 (largest of degree 3) | 23,887,872 | 88 s | 4.1 GB |
| degree 4, largest type (estimate) | 6.3·10⁹ | not run | > 1 TB with the same program |

An earlier version of `kdp.cpp` stored functions that are not invariant under axis reversal. Its values for ≥ 2 contacts were wrong and are not
in this folder. The brute-force check found the error.

## Sampling evidence

10.4·10⁹ words and 10.4·10⁹ uniform positions (all seeds 101–110 and one run of 4·10⁸;
`output/sampling/contact_histograms_all.npz`, `output/mc_limit_all.txt`): best ratios for degree 2–6 are 0.8106,
0.7999, 0.7241, 0.7163, 0.6734.
* An earlier run on 6.4·10⁹ samples (`output/mc_limit.txt`) gave the same values to three digits. Correction of 2026-12-28: the
  stored histogram file `contact_histograms.npz` holds 7.4·10⁹ per side (seeds 101–107 and the 4·10⁸ run). It is not the
  set of samples used for `mc_limit.txt`.
* Coldest cell with all samples: 0.5317 ± 0.0037.
The coldest cells of the counts have ratio ≥ 0.53, so no function of these counts is expected to reach 0.443.
