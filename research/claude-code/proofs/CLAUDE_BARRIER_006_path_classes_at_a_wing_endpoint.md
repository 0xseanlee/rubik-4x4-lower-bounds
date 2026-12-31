# CLAUDE_BARRIER_006 — The union over all path classes at one wing endpoint cannot be bounded by counting

Session of 2026-12-28, after ASTRA Checkpoint 010 (its open point: "the union of all path classes at the same wing endpoint").
Ordinary six-colour cube, block turns, budget 30, DBL corner fixed. No labelled centres in any target set.

**Answer in short.**
* If the path classes ending at some wing endpoint produce, counted with multiplicity, fewer colourings than exist, then BTM ≥ 31
  (Lemma 1). So the question is a count.
* The count fails, exactly and by a margin that no better capacity bound can repair: over **every** corner state there are on average at
  least **3.98657793 path classes per centre colouring** at a wing endpoint (Theorem 1, exact integers).
* So a gap proof has to show that *different* path classes give the same colouring. At an endpoint with an average number of classes at least
  74.9% of the classes would have to be redundant.
* BTM ≥ 31 stays OPEN. Nothing here says that a gap does not exist; the heuristics say that it does.

## 1. Definitions

* W = 24!, Z = 24!/4!⁶ = 3246670537110000, F = W·Z. A corner state q carries F positions: W wing endpoints times Z colourings.
* Words are canonical: consecutive syllables turn different axes. A **C syllable** turns the far outer layer; the other syllables are **inner**.
  An **inner gap** is a maximal run of inner syllables, including the runs at both ends and empty runs.
* Inner turns rotate the six four-slot wing rings and commute with each other on wings. So the action of a gap on the wings is its phase vector in
  (ℤ/4)⁶.
* A **path class** (Astra 010, `capacity.py`) is the ordered list of complete C syllables, inner parts included, together with the phase vector of every
  gap. Its cost is the least cost of a word in it. All its words end at the same corner state and the same wing endpoint.
* O_c is the set of colourings reached by the words of the class c of cost ≤ 30.

## 2. The criterion

**Lemma 1 (THEOREM).** Let P(q, w) be the set of path classes of cost ≤ 30 ending at (q, w), and

  A(q) = (1/F) · Σ_w Σ_{c ∈ P(q,w)} min(|O_c|, Z).

If A(q) < 1 for some q, then some position over q needs at least 31 block turns.

*Proof.* The colourings reached at (q, w) number at most Σ_c |O_c|, and each |O_c| ≤ Z. If the average over w of the inner sum is below Z, it is below Z
for some w. A colouring is then missed there. ∎

Splitting off "heavy" classes does not help. For any threshold κ ≤ Z, discarding the endpoints hit by a class with |O_c| ≥ κ and averaging the light
classes over the rest needs (light mass per position) + (heavy classes per endpoint) < 1, and that sum is at least A(q).

## 3. The count

**Theorem 1 (COMPUTATIONALLY CERTIFIED: exact integers, modulo three 50-bit primes).** For each of the 3,674,160 corner states q, the number of path
classes of cost ≤ 30 ending over q is at least

  8030528872073289255845321304672777442666 = 3.98657793… · F.

The minimum is reached at the coldest corner states of EXP_007. The mean over all q is 7.43296040·F. For the twelve antipodes with 16 shortest corner words
(Astra's rows 12–23) the number is 4.16657910·F.

*Proof.* The number of phase vectors by least gap cost 0, 1, …, 6, when the first syllable of the gap avoids the axis of the C syllable before it and the last one
avoids the axis of the C syllable after it, is

| neighbouring C syllables | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---:|---:|---:|---:|---:|---:|---:|
| on different axes | 1 | 9 | 249 | 1071 | 1578 | 972 | 216 |
| on the same axis | 0 | 18 | 93 | 1116 | 1681 | 972 | 216 |
| only one (end gap) | 1 | 18 | 255 | 1062 | 1572 | 972 | 216 |

(breadth-first search on the 4096 phase vectors). The least cost of a class is the sum of its C syllable costs and its least gap costs. So the classes are
counted by a recursion over (cost, axis of the last C syllable, corner state) with the C syllables 3, 12 or 13, and 0 or 1 per axis and outer turn at costs 1, 2, 3.
`classmod.cpp` evaluates it modulo three primes and `crt.py` recombines. Checks: the sum over all corner states equals the exact integer of the scalar recursion,
55012803025322330278670416450157323405859540356; the class counts at budgets ≤ 4 equal a brute-force enumeration of all words (0, 27, 1569, 65508, 2381289 classes with a C
syllable at costs 0–4); sampling words over q* and averaging 1/(words in the class) gives 3.99 within its error. ∎

**Corollary (THEOREM, given Theorem 1).** A(q) ≥ 3.98657793 for every q, because |O_c| ≥ 1. No upper bound for the number of colourings of a single class, however sharp, makes
the criterion of Lemma 1 succeed. In particular the saturation limits of `capacity.py` (at most about 0.002 classes per endpoint can cover all colourings alone) do not decide
the union.

**Corollary.** At a wing endpoint with at least 3.98657793·Z classes, if some colouring is missed, then fewer than Z classes already give every colouring reached there, and
at least 74.9% of the classes are redundant.

## 4. Could a special wing endpoint be an exception? (EXPERIMENTAL EVIDENCE)

Theorem 1 is an average over the 24! endpoints. Measurements at the coldest corner state (EXP_031):
* **The endpoints are almost uniform.** For k = 2, …, 6 tracked wings the collision excess χ² is 0.003, 0.004, 0.006, 0.007, 0.009. That is what single wings and pairs
  give; no higher-order effect is visible.
* **Near the coldest endpoints the density falls slowly and flattens.** For the endpoint that minimises the product of the single-wing densities, the words that agree with it
  in j wings have density 1.050, 0.997, 0.950, 0.910, 0.875, 0.842, 0.807, 0.787, 0.751 for j = 0, …, 8. A straight line in the logarithm, which ignores the
  flattening, extrapolates to 5.9 words and 1.4 path classes per colouring at the endpoint itself. The endpoint of the pair model gives 7.9 and 1.9.

So no wing endpoint is expected to have fewer path classes than colourings.

## 5. How strong would a word reduction have to be?

**Lemma 2 (THEOREM).** Let L′ be a set of words of cost ≤ 30 that still reaches every position reached by some word of cost ≤ 30. Let ε be the fraction of missed positions in a set S
of positions. Then L′ has at least (1 − ε)|S| words ending in S. So L′ proves a gap in S by counting only if it has, on average, fewer than 1/(1 − ε) words per reached position of S.

*Proof.* Each reached position of S needs a word. ∎

So a reduction can succeed only if it is almost a normal form for *six-colour positions* on S. Numbers over q* (HEURISTIC):

| set S | words per position | after all group relations (factor ≈ 0.65) | missed fraction if the rest is random |
|---|---:|---:|---:|
| all endpoints over q* | 17.84 | ≈ 11.6 | ≈ 10⁻⁵ |
| the coldest wing endpoint | ≈ 6 | ≈ 4 | ≈ 2% |

* The factor 0.65 extrapolates the relation densities of EXP_006 and EXP_009 to all lengths. Group relations can only merge words with the same labelled action.
* Merging words with different labelled actions is sound only where the colouring is known, that is as a prefix rule (FA_006; Gemini's Checkpoint 019 proves that such rules
  fail as substring rules). Prefix rules remove 1–2%.
* What is left are coincidences between unrelated words on single positions. No local rule sees them.

## 6. Consequence for the search for BTM ≥ 31

* Closed: per-class capacity bounds, heavy/light splitting, and any reduction by group relations or prefix colour rules, at a fixed wing endpoint. Together with FA_015 this covers every
  first-moment count over corners, wings and colours that has been proposed.
* Checking one explicit position needs a search through half of a 30-move word: 7.99·10²³ canonical words of cost ≤ 15, at best divided by 96 for a position with all
  symmetries. That is about 10²² nodes (ESTIMATE), beyond any available computation.
* A proof needs either a new way to certify coincidences between unrelated words in bulk, or a structural reason for one position to be far. Neither is known.
