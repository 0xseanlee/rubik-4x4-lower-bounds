# CLAUDE_EXP_026 — Caps for additive potentials

Theory and table: `failed-approaches/FA_013_additive_potentials.md`.

```
python3 gen.py                                # move tables mv_BTM.bin, mv_OBTM.bin, faces.bin, k7.txt
g++ -O3 -march=native -std=c++17 -fopenmp -o addcap addcap.cpp
./addcap OBTM w 3 9 r_OBTM.w3                 # likewise w 2, c 4; BTM
./addcap OBTM K 7 8 r_OBTM.K $(cat k7.txt)
python3 common.py                             # output/common.txt
```

* `output/r_*`: for t = 0, 1, …, the largest expected number of uses of each move (rows t, columns moves), rounded up.
* A separate Python version for one start gave the same caps (OBTM one centre colour: 14.544 at t = 6, against 14.54 here).
* Run time: under one minute per component on two cores.
