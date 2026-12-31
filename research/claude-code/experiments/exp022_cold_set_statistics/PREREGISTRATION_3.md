# Preregistration of test 3 — independent replication of test 2 (written and committed before the data are drawn)

Date (UTC): 2026-12-26, after test 2 was analysed (z = −11.35).

* **Hypothesis, weight g, threshold θ and statistic D:** exactly those of `PREREGISTRATION_2.md`. Nothing was refitted.
* **Program:** `rep3.cpp`, a second implementation. Its move tables come from integer rotation matrices (`indep.py`), its
  generator is xoshiro256**, words are sampled from the last syllable backwards with 113-bit weights, uniform
  permutations come from sorted random keys, and g is accumulated in double precision. It shares with test 2 only the
  tables that define g.
* **Samples:** one run of 2·10⁸ words (seed 3001, mode 0) and one of 2·10⁸ uniform positions (seed 3002, mode 1). No early
  stopping, no other seeds.
* **Prediction:** if test 2 reflects the true ratio, z should be near −11.35·√(2/5) = −7.2. If the diameter is ≤ 35, D ≥ 0.
* **A bug found before this registration:** the first version stored word counts in 128-bit integers, which overflow at
  1.67·10⁴⁶. The printed |L| exposed it. It was fixed (quad floats) before any test data were drawn. Test 2 is not
  affected: its program uses doubles and prints |L| = 1.6705346857·10⁴⁶.
