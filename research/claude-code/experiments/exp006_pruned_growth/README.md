# CLAUDE_EXP_006 — growth of the relation-pruned language

**Question (OP-1, OP-2).** Let `R` be the set of minimal reducible words of
weight ≤ W found in CLAUDE_EXP_004. Words with no factor in `R` cover every
position within distance D (CLAUDE_PROOF_001). How many such words of weight
≤ 35 (OBTM) or ≤ 30 (BTM) remain, compared with the population N = 3,674,160·F?

## Method

`pruned.cpp` builds an Aho–Corasick automaton over the 189 syllables:

* the trie contains every pattern in `R` and every single syllable, so each
  non-root state knows its last axis;
* failure links propagate the "contains a pattern" flag.

A dynamic program counts alternating, pattern-free words by exact weight, using two
base-2¹⁰⁰ limbs (exact for every d printed; overflow aborts). Long double values are
printed alongside for the ratios.

**Exact check.** For d ≤ W the pattern-free words are exactly the least words,
so `T_d` must equal the group shell `g_d` of CLAUDE_EXP_004. This is asserted
for every d ≤ W, and the program stops on a mismatch.

## Commands

```sh
g++ -O3 -march=native -std=c++17 pruned.cpp -o pruned
./pruned OBTM 6 40 obtm6.minred.txt 27 567 11742 243152 5027471 103859254
./pruned OBTM 5 40 obtm6.minred.txt 27 567 11742 243152 5027471
./pruned OBTM 4 40 obtm6.minred.txt 27 567 11742 243152
./pruned BTM 5 36 btm5.minred.txt 54 2070 78832 2991581 113130559
./pruned BTM 4 36 btm5.minred.txt 54 2070 78832 2991581
python3 pruned_check.py OBTM 6 35 obtm6.minred.txt   # independent, Python big integers
python3 pruned_check.py BTM 5 30 btm5.minred.txt
```

Each run takes ≤ 5 s; the largest automaton has 649,686 states.

## Outputs

`../../results/CLAUDE_EXP_006_*.txt`; Python check in
`../../results/CLAUDE_EXP_006_python_check.txt`. The counts are exact; the printed
growth rates are long double. A failed count here is only a statement about this
method, not about the true distance distribution.
