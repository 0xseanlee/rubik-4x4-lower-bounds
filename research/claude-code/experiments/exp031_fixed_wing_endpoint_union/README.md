# CLAUDE_EXP_031 — BTM ≥ 31: the union of all path classes at one wing endpoint

Session of 2026-12-28. Owner's directive (verbatim): "優先證明固定翼塊終態下所有 ≤30 步合法路徑的中心配色聯集存在缺口，或建立更強的嚴格字詞約簡。不要重算 FA_015；
先估可行性，備份至 Drive，不合併、不發布。" and "已確認 Checkpoint 010 的舊成果，不必完整重跑。立即從尚未證明的翼塊終態聯集缺口接續，只驗證新的推導。"

Status:
* **No gap is proved. BTM ≥ 31 stays OPEN.**
* The number of path classes per colouring (§2) is COMPUTATIONALLY CERTIFIED (exact integers). Its consequence is in `proofs/CLAUDE_BARRIER_006_path_classes_at_a_wing_endpoint.md`.
* §§3–4 are Monte Carlo, EXPERIMENTAL EVIDENCE. Extrapolations are marked.
* Six-colour positions only. The definition of a path class is Astra's (Checkpoint 010, `capacity.py`); Astra's own programs were read, not rerun.

## 1. Question

Fix a corner state q and the final wing arrangement w. Do all words of cost ≤ 30 ending there produce all Z = 24!/4!⁶ colourings? Astra showed that hardly any single path class
(complete C syllables plus the wing phases of every inner gap) can do it alone. Open was the union of all classes at the same endpoint.

## 2. Path classes per colouring (exact)

`classdp` (double) and `classmod` + `crt.py` (three 50-bit primes, CRT):

| corner states | path classes of cost ≤ 30, divided by 24!·Z |
|---|---:|
| minimum over all 3,674,160 states (state 310237, coldest class) | **3.98657793** (8030528872073289255845321304672777442666 classes) |
| the twelve antipodes with 16 shortest corner words | 4.16657910 |
| mean | 7.43296040 |

* No corner state has fewer path classes than positions.
* Checks: the total equals the exact scalar recursion (55012803025322330278670416450157323405859540356); brute-force enumeration of all words agrees at budgets ≤ 4 (`brute.py`); sampling gives 3.99.

So even if every path class gave a single colouring, the average wing endpoint would get about four times as many as there are colourings.

## 3. How the words split (Monte Carlo, `classcap`, 4·10⁵ exact samples of words over q)

At the coldest state (17.84 words per position; the special antipodes have 18.71):

| words in the class | share of all words | classes per wing endpoint |
|---|---:|---:|
| 1–9 | 0.42 | 1.3·10¹⁶ |
| 10–99 | 0.22 | 4.9·10¹⁴ |
| 10²–10³ | 0.14 | 3.4·10¹³ |
| 10³–10⁶ | 0.18 | 2.5·10¹² |
| 10⁶–10⁹ | 0.033 | 4.7·10⁸ |
| ≥ 10⁹ | 0.004 | 7·10⁴ |

* The words have about 17 C syllables and 12 units of inner cost. Most gaps hold at most one inner syllable.
* Classes large enough to matter alone (≥ 10¹⁴ words) are hit by fewer than 1% of the endpoints. They carry a share of about 10⁻⁵ of the words.
* So the coverage comes from about 10¹⁶ almost rigid classes per endpoint, against 3.2·10¹⁵ colourings.

## 4. Are some wing endpoints much poorer? (Monte Carlo at the coldest state)

`coll` (12·10⁶ samples): collision excess of k tracked wings, three random choices each: k = 2: 0.0027; 3: 0.0035–0.0040; 4: 0.0052–0.0066; 5: 0.0062–0.0077; 6: 0.0084–0.0102;
k = 7, 8 within the noise. Single wings and pairs explain these values.

`agree` (4·10⁷ samples): density of words, and of path classes, among the endpoints that agree with a chosen cold endpoint in j wings, relative to uniform.

| j | words, endpoint with the coldest single slots | path classes, same | words, endpoint of the pair model | path classes, same |
|---:|---:|---:|---:|---:|
| 0 | 1.050 | 1.046 | 1.035 | 1.033 |
| 2 | 0.950 | 0.954 | 0.965 | 0.968 |
| 4 | 0.875 | 0.881 | 0.898 | 0.904 |
| 6 | 0.807 ± 0.006 | 0.802 ± 0.011 | 0.841 ± 0.006 | 0.852 ± 0.012 |
| 8 | 0.751 ± 0.045 | 0.768 ± 0.081 | 0.866 ± 0.049 | 0.817 ± 0.083 |

A linear fit of the logarithm, extrapolated to j = 24 (`fit.py`), gives 5.9 words and 1.4 classes per colouring for the first endpoint, and 7.9 and 1.9 for the second. The
quadratic fits, which see the flattening, give more. So even the coldest endpoints are expected to have more path classes than colourings. (EXTRAPOLATION.)

## 5. Reproduce

```
cp ../exp030_btm31_joint_counts/{c31.h,dump.py,modelB.py} . && python3 dump.py      # syl.bin
for p in classdp classmod classcap coll agree; do g++ -O3 -march=native -fopenmp $p.cpp -o $p; done
./classdp                                                                          # 40 s, 1 GB
for p in $(cat primes.txt); do ./classmod $p cm_$p.bin; done; python3 crt.py        # 40 s each
python3 brute.py 4; ./classcap 400000 1; ./coll 12 1
./agree 40 1; ./agree 40 2 0      # need energyBTM_D30.bin (EXP_022) and ct_q0.bin (EXP_030 ctab); 2 min each
```
