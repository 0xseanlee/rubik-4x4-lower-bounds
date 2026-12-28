import Rubik4x4.LowerBound

/-!
# The 4×4×4 supercube: positions with labelled stickers

Zero `sorry`, zero `admit`, zero `native_decide`.

An `LState := Place → Place` records, for every sticker place `i`, the home place `s i` of the sticker
lying at `i`. Every sticker is distinguishable, in particular each of the 24 centre stickers, so these
are the positions of the 4×4×4 **supercube**. Moves, reachability, solvedness and solvability are word
for word those of `CubeModel` and `Metrics` (`act`, `Reachable`, `IsSolved`, `applyMoves`,
`SolvableIn`), with the colouring `homeColor` replaced by the identity labelling `solvedL`.

`lower_bound_anchored_L` is the labelled counterpart of `lower_bound_anchored`: the same family of
`H · 2 · (24!/2)²` anchored states is constructed, but no colour fibre is divided out, so the hypothesis
is `W < H · 2 · (24!/2)²`.
-/

namespace Rubik4x4

/-- A labelled sticker state: `s i` is the home place of the sticker at place `i`. -/
abbrev LState := Place → Place

/-- The solved supercube: every sticker at its home place. -/
def solvedL : LState := fun i => i

/-- Action of a permutation on a labelled state, as `act` on `CubeState`. -/
def actL (p : Perm) (s : LState) : LState :=
  fun i => s (p.apply i)

theorem actL_id (s : LState) : actL Perm.id s = s := by
  funext i; simp [actL, Perm.apply_id]

theorem actL_comp (p q : Perm) (s : LState) : actL (p.comp q) s = actL q (actL p s) := by
  funext i; simp [actL, Perm.apply_comp]

/-- A labelled state is solved iff it is a proper whole-cube rotation of `solvedL`. -/
def IsSolvedL (s : LState) : Prop :=
  ∃ r, InRot r ∧ s = actL r solvedL

/-- Physical reachability by sequences of basic layer quarter-turns, as `Reachable`. -/
inductive ReachableL : LState → Prop
  | solved : ReachableL solvedL
  | step (a : Fin 3) (l : Fin 4) {s : LState} : ReachableL s → ReachableL (actL (layerTurn a l) s)

def applyMovesL (w : List Move) (s : LState) : LState :=
  actL (evalMoves w) s

/-- `s` is solvable in `≤ d` moves of metric `M` iff some sequence of `≤ d` valid moves takes it to a
proper whole-cube rotation of `solvedL`, as `SolvableIn`. -/
def SolvableInL (M : Metric) (d : Nat) (s : LState) : Prop :=
  ∃ w : List Move, (∀ m ∈ w, M.valid m = true) ∧ w.length ≤ d ∧ IsSolvedL (applyMovesL w s)

theorem inAnchored_reachableL {p : Perm} (hp : InAnchored p) : ReachableL (actL p solvedL) := by
  induction hp with
  | id => rw [actL_id]; exact ReachableL.solved
  | step a l _ ih =>
    have h := ReachableL.step a ⟨l.val + 1, by omega⟩ ih
    rwa [← actL_comp] at h

theorem anchored_rot_rigidityL {p q r : Perm} (hp : InAnchored p) (hq : InAnchored q)
    (hr : InRot r) (heq : actL p solvedL = actL (r.comp q) solvedL) : r = Perm.id := by
  apply rot_fixes_corner0_colors r (mem_rotations_of_inRot hr)
  intro i hi
  have h1 := congrFun heq i
  simp only [actL, solvedL, Perm.apply_comp] at h1
  rw [anchored_fixes_corner0 hp i hi, anchored_fixes_corner0 hq i hi] at h1
  rw [← h1]

theorem canonical_of_solvableL_anchored {M : Metric} {d : Nat} {p : Perm}
    (hp : InAnchored p) (hsol : SolvableInL M d (actL p solvedL)) :
    ∃ cw : CanWord, IsCanonical cw = true ∧ wordCost M cw ≤ d ∧
      actL p solvedL = actL (evalCanWord cw) solvedL := by
  obtain ⟨w, hw, hlen, r0, hr0, heq⟩ := hsol
  obtain ⟨cw, r, hcan, hcost, hr, hev⟩ := factor_valid_moves_len M w.length w rfl hw
  obtain ⟨r_inv, hr_inv, hrr, hr_r⟩ := inRot_inv hr
  have heq2 : actL (p.comp (evalCanWord cw)) solvedL = actL (r0.comp r_inv) solvedL := by
    have h1 : actL (p.comp ((evalCanWord cw).comp r)) solvedL = actL r0 solvedL := by
      rw [← hev, actL_comp]; exact heq
    have h2 : actL r_inv (actL (p.comp ((evalCanWord cw).comp r)) solvedL) = actL r_inv (actL r0 solvedL) :=
      congrArg (actL r_inv) h1
    rw [← actL_comp, ← actL_comp, Perm.comp_assoc, Perm.comp_assoc, hrr,
        Perm.comp_id (inAnchored_isCanon (evalCanWord_inAnchored cw))] at h2
    exact h2
  have hrig : r0.comp r_inv = Perm.id := by
    have h3 : actL (p.comp (evalCanWord cw)) solvedL = actL ((r0.comp r_inv).comp Perm.id) solvedL := by
      rw [Perm.comp_id (inRot_isCanon (inRot_comp hr0 hr_inv))]; exact heq2
    exact anchored_rot_rigidityL (inAnchored_comp hp (evalCanWord_inAnchored cw)) InAnchored.id
      (inRot_comp hr0 hr_inv) h3
  rw [hrig, actL_id] at heq2
  refine ⟨revNegCanWord cw, isCanonical_revNeg hcan, by rw [wordCost_revNeg]; omega, ?_⟩
  have h4 := congrArg (actL (evalCanWord (revNegCanWord cw))) heq2
  rw [← actL_comp, Perm.comp_assoc, evalCanWord_revNeg cw, Perm.comp_id (inAnchored_isCanon hp)] at h4
  exact h4

/-- **Master lower-bound theorem for the supercube.** If the canonical words of cost `≤ d` whose corner
state is one of `H` given anchored corner states inject into `Fin W`, and `W < H · 2 · (24!/2)²`, then
some reachable labelled state is not solvable in `≤ d` moves. -/
theorem lower_bound_anchored_L
    (M : Metric) (d W H : Nat)
    (corners : Fin H → Perm)
    (h_anc : ∀ i, InAnchored (corners i))
    (h_dist : ∀ i j, (∀ u : Place, isCornerPlace u = true → (corners i).apply u = (corners j).apply u) → i = j)
    (rank : ∀ (cw : CanWord), IsCanonical cw = true → wordCost M cw ≤ d →
      (∃ i : Fin H, ∀ u : Place, isCornerPlace u = true → (evalCanWord cw).apply u = (corners i).apply u) →
      Fin W)
    (hrank_inj : ∀ cw1 h1 hc1 hi1 cw2 h2 hc2 hi2,
      rank cw1 h1 hc1 hi1 = rank cw2 h2 hc2 hi2 → cw1 = cw2)
    (hW : W < H * (2 * (fact 24 / 2) * (fact 24 / 2))) :
    ∃ s : LState, ReachableL s ∧ ¬ SolvableInL M d s := by
  classical
  let A := fact 24 / 2
  have hApos : 0 < A := by decide +kernel
  -- Build the concrete Perm for each (i : Fin H, b : Bool, w : Fin A, c : Fin A)
  have hperm : ∀ (x : Fin (H * (2 * A * A))),
      ∃ p : Perm, InAnchored p ∧
        (let idx := x.val
         let i : Fin H := ⟨idx / (2 * A * A), by
           have := x.isLt; exact Nat.div_lt_of_lt_mul (by rwa [Nat.mul_comm])⟩
         let rem1 := idx % (2 * A * A)
         let b : Bool := (rem1 / (A * A)) == 1
         let rem2 := rem1 % (A * A)
         let w : Nat := rem2 / A
         let c : Nat := rem2 % A
         (∀ u : Place, isCornerPlace u = true → p.apply u = (corners i).apply u) ∧
         (∀ j : Fin 24, wingPermOf p j =
           wingPermOf (corners i) (if b then wingPermOf oddWingPerm (evenFyPerm w j) else evenFyPerm w j)) ∧
         (∀ j : Fin 24, centPermOf p j =
           evenFyPerm c (centPermOf (corners i) (if b then centPermOf oddWingPerm j else j)))) := by
    intro x
    let idx := x.val
    let i : Fin H := ⟨idx / (2 * A * A), by
      have := x.isLt; exact Nat.div_lt_of_lt_mul (by rwa [Nat.mul_comm])⟩
    let rem1 := idx % (2 * A * A)
    let b : Bool := (rem1 / (A * A)) == 1
    let rem2 := rem1 % (A * A)
    let w : Nat := rem2 / A
    let c : Nat := rem2 % A
    obtain ⟨pc, hpc_anc, hpc_cor, hpc_wing, hpc_cent⟩ := realize_cent_A24 (evenFyPerm_inA24Gen c)
    obtain ⟨pw, hpw_anc, hpw_cor, hpw_cent, hpw_wing⟩ := realize_wing_A24 (evenFyPerm_inA24Gen w)
    let q : Perm := if b then oddWingPerm.comp pw else pw
    have hq_anc : InAnchored q := by
      dsimp [q]; split
      · exact inAnchored_comp oddWingPerm_inAnchored hpw_anc
      · exact hpw_anc
    let p : Perm := pc.comp ((corners i).comp q)
    refine ⟨p, inAnchored_comp hpc_anc (inAnchored_comp (h_anc i) hq_anc), ?_, ?_, ?_⟩
    · intro u hu
      dsimp [p]
      rw [Perm.apply_comp, Perm.apply_comp]
      have hqu : q.apply u = u := by
        dsimp [q]; split
        · rw [Perm.apply_comp, hpw_cor u hu, oddWingPerm_fixes_corners u hu]
        · exact hpw_cor u hu
      rw [hqu]
      exact hpc_cor _ (anchored_preserves_corner (h_anc i) hu)
    · intro j
      dsimp [p]
      rw [wingPermOf_comp (inAnchored_comp (h_anc i) hq_anc)]
      rw [wingPermOf_comp hq_anc]
      have hpc_w : ∀ k, wingPermOf pc k = k := fun k => by
        unfold wingPermOf; rw [hpc_wing k, wingIdxOf_wingRep]
      rw [hpc_w]
      dsimp [q]; split
      · rw [wingPermOf_comp hpw_anc]
        have hpw_w : wingPermOf pw j = evenFyPerm w j := by
          unfold wingPermOf; rw [hpw_wing j, wingIdxOf_wingRep]
        rw [hpw_w]
      · have hpw_w : wingPermOf pw j = evenFyPerm w j := by
          unfold wingPermOf; rw [hpw_wing j, wingIdxOf_wingRep]
        rw [hpw_w]
    · intro j
      dsimp [p]
      rw [centPermOf_comp (inAnchored_comp (h_anc i) hq_anc)]
      rw [centPermOf_comp hq_anc]
      have hpc_c : ∀ k, centPermOf pc k = evenFyPerm c k := fun k => by
        unfold centPermOf; rw [hpc_cent k, centIdxOf_centrePlace]
      rw [hpc_c]
      dsimp [q]; split
      · rw [centPermOf_comp hpw_anc]
        have hpw_c : centPermOf pw j = j := by
          unfold centPermOf; rw [hpw_cent j, centIdxOf_centrePlace]
        rw [hpw_c]
      · have hpw_c : centPermOf pw j = j := by
          unfold centPermOf; rw [hpw_cent j, centIdxOf_centrePlace]
        rw [hpw_c]

  -- Proof by contradiction: suppose every such labelled state is solvable in ≤ d moves
  apply Classical.byContradiction; intro hno
  have hall : ∀ x : Fin (H * (2 * A * A)),
      SolvableInL M d (actL (Classical.choose (hperm x)) solvedL) := by
    intro x
    apply Classical.byContradiction; intro hns
    exact hno ⟨actL (Classical.choose (hperm x)) solvedL,
      inAnchored_reachableL (Classical.choose_spec (hperm x)).1, hns⟩
  have hcw : ∀ x : Fin (H * (2 * A * A)),
      ∃ cw : CanWord, IsCanonical cw = true ∧ wordCost M cw ≤ d ∧
        actL (evalCanWord cw) solvedL = actL (Classical.choose (hperm x)) solvedL := by
    intro x
    obtain ⟨cw, h1, h2, h3⟩ := canonical_of_solvableL_anchored (Classical.choose_spec (hperm x)).1 (hall x)
    exact ⟨cw, h1, h2, h3.symm⟩
  let f : Fin (H * (2 * A * A)) → Fin W := fun x =>
    let cw := Classical.choose (hcw x)
    let hspec := Classical.choose_spec (hcw x)
    let px := Classical.choose (hperm x)
    let hpx := Classical.choose_spec (hperm x)
    have hcor : ∃ i : Fin H, ∀ u : Place, isCornerPlace u = true → (evalCanWord cw).apply u = (corners i).apply u := by
      refine ⟨⟨x.val / (2 * A * A), Nat.div_lt_of_lt_mul (Nat.lt_of_lt_of_eq x.isLt (Nat.mul_comm _ _))⟩, ?_⟩
      intro u hu
      have heq : (evalCanWord cw).apply u = px.apply u := congrFun hspec.2.2 u
      rw [heq]; exact hpx.2.1 u hu
    rank cw hspec.1 hspec.2.1 hcor
  -- f is injective: equal ranks give equal words, hence equal labelled states
  have hinj : ∀ x1 x2, f x1 = f x2 → x1 = x2 := by
    intro x1 x2 hf12
    have hcw_eq : Classical.choose (hcw x1) = Classical.choose (hcw x2) :=
      hrank_inj _ _ _ _ _ _ _ _ hf12
    have happ : ∀ u : Place, (Classical.choose (hperm x1)).apply u = (Classical.choose (hperm x2)).apply u := by
      intro u
      have s1 := congrFun (Classical.choose_spec (hcw x1)).2.2 u
      have s2 := congrFun (Classical.choose_spec (hcw x2)).2.2 u
      rw [hcw_eq] at s1
      exact s1.symm.trans s2
    let p1 := Classical.choose (hperm x1); let hp1 := Classical.choose_spec (hperm x1)
    let p2 := Classical.choose (hperm x2); let hp2 := Classical.choose_spec (hperm x2)
    -- 1. Corner indices agree
    have hi12 : (⟨x1.val / (2 * A * A), Nat.div_lt_of_lt_mul (Nat.lt_of_lt_of_eq x1.isLt (Nat.mul_comm _ _))⟩ : Fin H) =
        ⟨x2.val / (2 * A * A), Nat.div_lt_of_lt_mul (Nat.lt_of_lt_of_eq x2.isLt (Nat.mul_comm _ _))⟩ :=
      h_dist _ _ fun u hu => by
        rw [← hp1.2.1 u hu, ← hp2.2.1 u hu]
        exact happ u
    let i1 : Fin H := ⟨x1.val / (2 * A * A), Nat.div_lt_of_lt_mul (Nat.lt_of_lt_of_eq x1.isLt (Nat.mul_comm _ _))⟩
    -- 2. Wing parities and wing codes agree
    let b1 := ((x1.val % (2 * A * A)) / (A * A)) == 1
    let b2 := ((x2.val % (2 * A * A)) / (A * A)) == 1
    let w1 := ((x1.val % (2 * A * A)) % (A * A)) / A
    let w2 := ((x2.val % (2 * A * A)) % (A * A)) / A
    have hw_fn : (fun j => if b1 then wingPermOf oddWingPerm (evenFyPerm w1 j) else evenFyPerm w1 j) =
        (fun j => if b2 then wingPermOf oddWingPerm (evenFyPerm w2 j) else evenFyPerm w2 j) := by
      funext j
      have h1 := hp1.2.2.1 j
      have h2 := hp2.2.2.1 j
      rw [← hi12] at h2
      have hweq : wingPermOf p1 j = wingPermOf p2 j := congrArg wingIdxOf (happ (wingRep j))
      rw [h1, h2] at hweq
      exact (wingPermOf_bij (h_anc i1)).1 _ _ hweq
    have hb12 : b1 = b2 := by
      have hp_eq := congrArg invPar24 hw_fn
      have hpa_val : invPar24 (fun j => if b1 then wingPermOf oddWingPerm (evenFyPerm w1 j) else evenFyPerm w1 j) = b1 := by
        cases b1
        · simpa using invPar24_evenFyPerm w1
        · simp only [ite_true]
          rw [invPar24_comp_bij _ _ (wingPermOf_bij oddWingPerm_inAnchored).1 (evenFyPerm_bij w1).1 (evenFyPerm_bij w1).2]
          rw [oddWingPerm_wingPar, invPar24_evenFyPerm w1]; rfl
      have hpb_val : invPar24 (fun j => if b2 then wingPermOf oddWingPerm (evenFyPerm w2 j) else evenFyPerm w2 j) = b2 := by
        cases b2
        · simpa using invPar24_evenFyPerm w2
        · simp only [ite_true]
          rw [invPar24_comp_bij _ _ (wingPermOf_bij oddWingPerm_inAnchored).1 (evenFyPerm_bij w2).1 (evenFyPerm_bij w2).2]
          rw [oddWingPerm_wingPar, invPar24_evenFyPerm w2]; rfl
      rw [hpa_val, hpb_val] at hp_eq; exact hp_eq
    have hb12' : (((x1.val % (2 * A * A)) / (A * A)) == 1) = (((x2.val % (2 * A * A)) / (A * A)) == 1) := hb12
    have hw12 : w1 = w2 := by
      have hw_fn' := hw_fn
      rw [hb12] at hw_fn'
      have heven : evenFyPerm w1 = evenFyPerm w2 := by
        funext j
        have hj := congrFun hw_fn' j
        cases hbb : b2
        · simpa [hbb] using hj
        · simp only [hbb, ite_true] at hj
          exact (wingPermOf_bij oddWingPerm_inAnchored).1 _ _ hj
      have hwa_lt : w1 < A := by
        dsimp [w1]; exact Nat.div_lt_of_lt_mul (Nat.mod_lt _ (Nat.mul_pos hApos hApos))
      have hwb_lt : w2 < A := by
        dsimp [w2]; exact Nat.div_lt_of_lt_mul (Nat.mod_lt _ (Nat.mul_pos hApos hApos))
      exact evenFyPerm_inj hwa_lt hwb_lt heven
    -- 3. Centre codes agree: the labelled centre permutations are equal
    let c1 := ((x1.val % (2 * A * A)) % (A * A)) % A
    let c2 := ((x2.val % (2 * A * A)) % (A * A)) % A
    have hc12 : c1 = c2 := by
      let fbase : Fin 24 → Fin 24 := fun m => centPermOf (corners i1) (if b1 then centPermOf oddWingPerm m else m)
      have hfbase_surj : ∀ y, ∃ m, fbase m = y := by
        intro y
        obtain ⟨z, hz⟩ := (centPermOf_bij (h_anc i1)).2 y
        cases hb1_v : b1
        · exact ⟨z, by dsimp [fbase]; rw [hb1_v]; exact hz⟩
        · obtain ⟨m, hm⟩ := (centPermOf_bij oddWingPerm_inAnchored).2 z
          exact ⟨m, by dsimp [fbase]; rw [hb1_v]; simp only [ite_true]; rw [hm, hz]⟩
      have heven : evenFyPerm c1 = evenFyPerm c2 := by
        funext y
        obtain ⟨m, hm⟩ := hfbase_surj y
        have h1 := hp1.2.2.2 m
        have h2 := hp2.2.2.2 m
        rw [← hi12, ← hb12'] at h2
        change centPermOf p1 m = evenFyPerm c1 (fbase m) at h1
        change centPermOf p2 m = evenFyPerm c2 (fbase m) at h2
        have hceq : centPermOf p1 m = centPermOf p2 m := congrArg centIdxOf (happ (centrePlace m))
        rw [h1, h2, hm] at hceq
        exact hceq
      exact evenFyPerm_inj (Nat.mod_lt _ hApos) (Nat.mod_lt _ hApos) heven
    -- Combine i, b, w, c into x1 = x2
    have hi12v : x1.val / (2 * A * A) = x2.val / (2 * A * A) := congrArg Fin.val hi12
    have hb12_val : (x1.val % (2 * A * A)) / (A * A) = (x2.val % (2 * A * A)) / (A * A) := by
      have hAApos : 0 < A * A := Nat.mul_pos hApos hApos
      have h2AA_eq : 2 * A * A = 2 * (A * A) := Nat.mul_assoc 2 A A
      have h2AApos : 0 < 2 * A * A := by rw [h2AA_eq]; omega
      have h2AA_comm : 2 * A * A = (A * A) * 2 := by rw [h2AA_eq, Nat.mul_comm]
      have h1 : (x1.val % (2 * A * A)) / (A * A) < 2 :=
        Nat.div_lt_of_lt_mul (Nat.lt_of_lt_of_eq (Nat.mod_lt x1.val h2AApos) h2AA_comm)
      have h2 : (x2.val % (2 * A * A)) / (A * A) < 2 :=
        Nat.div_lt_of_lt_mul (Nat.lt_of_lt_of_eq (Nat.mod_lt x2.val h2AApos) h2AA_comm)
      have hb := hb12
      dsimp [b1, b2] at hb
      have hcases1 : (x1.val % (2 * A * A)) / (A * A) = 0 ∨ (x1.val % (2 * A * A)) / (A * A) = 1 := by
        generalize (x1.val % (2 * A * A)) / (A * A) = q at h1 ⊢; omega
      have hcases2 : (x2.val % (2 * A * A)) / (A * A) = 0 ∨ (x2.val % (2 * A * A)) / (A * A) = 1 := by
        generalize (x2.val % (2 * A * A)) / (A * A) = q at h2 ⊢; omega
      rcases hcases1 with e1 | e1 <;> rcases hcases2 with e2 | e2 <;> simp [e1, e2] at hb ⊢
    have hrem2_eq : (x1.val % (2 * A * A)) % (A * A) = (x2.val % (2 * A * A)) % (A * A) := by
      have d1 := Nat.div_add_mod ((x1.val % (2 * A * A)) % (A * A)) A
      have d2 := Nat.div_add_mod ((x2.val % (2 * A * A)) % (A * A)) A
      change A * w1 + c1 = (x1.val % (2 * A * A)) % (A * A) at d1
      change A * w2 + c2 = (x2.val % (2 * A * A)) % (A * A) at d2
      rw [← d1, ← d2, hw12, hc12]
    have hrem1_eq : x1.val % (2 * A * A) = x2.val % (2 * A * A) := by
      have d1 := Nat.div_add_mod (x1.val % (2 * A * A)) (A * A)
      have d2 := Nat.div_add_mod (x2.val % (2 * A * A)) (A * A)
      rw [← d1, ← d2, hb12_val, hrem2_eq]
    have hx_eq : x1.val = x2.val := by
      have d1 := Nat.div_add_mod x1.val (2 * A * A)
      have d2 := Nat.div_add_mod x2.val (2 * A * A)
      rw [← d1, ← d2, hi12v, hrem1_eq]
    exact Fin.ext hx_eq
  have hle := fin_inj_le f hinj
  dsimp only [A] at hle
  omega

end Rubik4x4
