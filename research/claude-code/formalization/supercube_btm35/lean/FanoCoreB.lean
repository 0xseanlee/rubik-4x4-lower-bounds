import Rubik4x4.Q5103Core

/-!
# Fano-plane corner quotient `Q_F = Fin 30 × Fin 729` and the `Vec30` packed representation

Zero `sorry`, zero `admit`, zero `native_decide`.

The anchored corner states are pairs (positions `cPos`, twists `cOri`). Two states are in the
same class when they have the same twists and their position maps pull the Fano plane
`lineList` back to the same set of lines. Equivalently, the class of a state `p` is the coset
`H·p` of the subgroup `H ≅ GL(3,2)` of twist-free corner permutations that preserve the plane.
There are `30 × 729 = 21,870` classes of `168` corner states each.
-/

namespace Rubik4x4.KernelSuperBTM35

open Rubik4x4 Rubik4x4.KernelSSQTM38

/-- Bits per packed slot of the dynamic program. -/
def W33 : Nat := 184

def slotMask33 : Nat := 0xffffffffffffffffffffffffffffffffffffffffffffff

theorem slotMask33_eq : slotMask33 = 1 <<< W33 - 1 := by decide +kernel

/-! ### 1. Triples of corner slots and the Fano plane -/

/-- The 35 three-element subsets of `Fin 7`, in lexicographic order. -/
def triList : List (Fin 7 × Fin 7 × Fin 7) :=
  [(0, 1, 2), (0, 1, 3), (0, 1, 4), (0, 1, 5), (0, 1, 6), (0, 2, 3), (0, 2, 4), (0, 2, 5), (0, 2, 6), (0, 3, 4), (0, 3, 5), (0, 3, 6), (0, 4, 5), (0, 4, 6), (0, 5, 6), (1, 2, 3), (1, 2, 4), (1, 2, 5), (1, 2, 6), (1, 3, 4), (1, 3, 5), (1, 3, 6), (1, 4, 5), (1, 4, 6), (1, 5, 6), (2, 3, 4), (2, 3, 5), (2, 3, 6), (2, 4, 5), (2, 4, 6), (2, 5, 6), (3, 4, 5), (3, 4, 6), (3, 5, 6), (4, 5, 6)]

def triA (i : Fin 35) : Fin 7 := (triList.getD i.val (0, 0, 0)).1
def triB (i : Fin 35) : Fin 7 := (triList.getD i.val (0, 0, 0)).2.1
def triC (i : Fin 35) : Fin 7 := (triList.getD i.val (0, 0, 0)).2.2

/-- The seven lines of the Fano plane used for the quotient. -/
def lineList : List (Fin 7 × Fin 7 × Fin 7) :=
  [(0, 1, 4), (0, 2, 6), (0, 3, 5), (1, 2, 3), (1, 5, 6), (2, 4, 5), (3, 4, 6)]

/-- `{x, y, z}` is a line (in any order). -/
def isLineF (x y z : Fin 7) : Bool :=
  lineList.any fun l =>
    (l.1 == x && l.2.1 == y && l.2.2 == z) || (l.1 == x && l.2.1 == z && l.2.2 == y) ||
    (l.1 == y && l.2.1 == x && l.2.2 == z) || (l.1 == y && l.2.1 == z && l.2.2 == x) ||
    (l.1 == z && l.2.1 == x && l.2.2 == y) || (l.1 == z && l.2.1 == y && l.2.2 == x)

theorem isLineF_p1 : ∀ x y z : Fin 7, isLineF x z y = isLineF x y z := by decide +kernel
theorem isLineF_p2 : ∀ x y z : Fin 7, isLineF y x z = isLineF x y z := by decide +kernel
theorem isLineF_p3 : ∀ x y z : Fin 7, isLineF y z x = isLineF x y z := by decide +kernel
theorem isLineF_p4 : ∀ x y z : Fin 7, isLineF z x y = isLineF x y z := by decide +kernel
theorem isLineF_p5 : ∀ x y z : Fin 7, isLineF z y x = isLineF x y z := by decide +kernel

theorem isLineF_perm (σ : Fin 7 → Fin 7) {x y z x' y' z' : Fin 7}
    (h : (x' = x ∧ y' = y ∧ z' = z) ∨ (x' = x ∧ y' = z ∧ z' = y) ∨ (x' = y ∧ y' = x ∧ z' = z) ∨
         (x' = y ∧ y' = z ∧ z' = x) ∨ (x' = z ∧ y' = x ∧ z' = y) ∨ (x' = z ∧ y' = y ∧ z' = x)) :
    isLineF (σ x') (σ y') (σ z') = isLineF (σ x) (σ y) (σ z) := by
  rcases h with ⟨h1, h2, h3⟩ | ⟨h1, h2, h3⟩ | ⟨h1, h2, h3⟩ | ⟨h1, h2, h3⟩ | ⟨h1, h2, h3⟩ | ⟨h1, h2, h3⟩ <;>
    rw [h1, h2, h3]
  · exact isLineF_p1 _ _ _
  · exact isLineF_p2 _ _ _
  · exact isLineF_p3 _ _ _
  · exact isLineF_p4 _ _ _
  · exact isLineF_p5 _ _ _

/-- Which triples does `σ` map onto lines: the Fano plane pulled back by `σ`. -/
def lineSet (σ : Fin 7 → Fin 7) (i : Fin 35) : Bool :=
  isLineF (σ (triA i)) (σ (triB i)) (σ (triC i))

/-- `jmap a i`: the index of the image of triple `i` under the outer-layer corner cycle of axis `a`. -/
def jmap (a : Fin 3) (i : Fin 35) : Fin 35 :=
  match a.val with
  | 0 =>
    match i.val with
    | 0 => 0 | 1 => 3 | 2 => 1 | 3 => 4 | 4 => 2 | 5 => 7 | 6 => 5 | 7 => 8 | 8 => 6 | 9 => 10 | 10 => 14 | 11 => 12 | 12 => 11 | 13 => 9 | 14 => 13 | 15 => 17 | 16 => 15 | 17 => 18 | 18 => 16 | 19 => 20 | 20 => 24 | 21 => 22 | 22 => 21 | 23 => 19 | 24 => 23 | 25 => 26 | 26 => 30 | 27 => 28 | 28 => 27 | 29 => 25 | 30 => 29 | 31 => 33 | 32 => 31 | 33 => 34
    | _ => 32
  | 1 =>
    match i.val with
    | 0 => 8 | 1 => 5 | 2 => 6 | 3 => 0 | 4 => 7 | 5 => 11 | 6 => 13 | 7 => 4 | 8 => 14 | 9 => 9 | 10 => 1 | 11 => 10 | 12 => 2 | 13 => 12 | 14 => 3 | 15 => 27 | 16 => 29 | 17 => 18 | 18 => 30 | 19 => 25 | 20 => 15 | 21 => 26 | 22 => 16 | 23 => 28 | 24 => 17 | 25 => 32 | 26 => 21 | 27 => 33 | 28 => 23 | 29 => 34 | 30 => 24 | 31 => 19 | 32 => 31 | 33 => 20
    | _ => 22
  | _ =>
    match i.val with
    | 0 => 2 | 1 => 19 | 2 => 23 | 3 => 22 | 4 => 16 | 5 => 9 | 6 => 13 | 7 => 12 | 8 => 6 | 9 => 32 | 10 => 31 | 11 => 25 | 12 => 34 | 13 => 29 | 14 => 28 | 15 => 1 | 16 => 4 | 17 => 3 | 18 => 0 | 19 => 21 | 20 => 20 | 21 => 15 | 22 => 24 | 23 => 18 | 24 => 17 | 25 => 11 | 26 => 10 | 27 => 5 | 28 => 14 | 29 => 8 | 30 => 7 | 31 => 33 | 32 => 27 | 33 => 26
    | _ => 30

theorem jmap_spec : ∀ (a : Fin 3) (i : Fin 35),
    (triA (jmap a i) = genCPos a (triA i) ∧ triB (jmap a i) = genCPos a (triB i) ∧ triC (jmap a i) = genCPos a (triC i)) ∨
    (triA (jmap a i) = genCPos a (triA i) ∧ triB (jmap a i) = genCPos a (triC i) ∧ triC (jmap a i) = genCPos a (triB i)) ∨
    (triA (jmap a i) = genCPos a (triB i) ∧ triB (jmap a i) = genCPos a (triA i) ∧ triC (jmap a i) = genCPos a (triC i)) ∨
    (triA (jmap a i) = genCPos a (triB i) ∧ triB (jmap a i) = genCPos a (triC i) ∧ triC (jmap a i) = genCPos a (triA i)) ∨
    (triA (jmap a i) = genCPos a (triC i) ∧ triB (jmap a i) = genCPos a (triA i) ∧ triC (jmap a i) = genCPos a (triB i)) ∨
    (triA (jmap a i) = genCPos a (triC i) ∧ triB (jmap a i) = genCPos a (triB i) ∧ triC (jmap a i) = genCPos a (triA i)) := by
  decide +kernel

theorem lineSet_gen (σ : Fin 7 → Fin 7) (a : Fin 3) (i : Fin 35) :
    isLineF (σ (genCPos a (triA i))) (σ (genCPos a (triB i))) (σ (genCPos a (triC i))) =
      lineSet σ (jmap a i) :=
  (isLineF_perm σ (jmap_spec a i)).symm

/-! ### 2. The 30 pulled-back planes and their transitions -/

def cosetMask (k : Fin 30) : Nat :=
  match k.val with
  | 0 => 0x111008504 | 1 => 0xa1008884 | 2 => 0x210808308 | 3 => 0x220408290 | 4 => 0xc0808848 | 5 => 0x140408450 | 6 => 0x105011102 | 7 => 0x89012082 | 8 => 0x202821102 | 9 => 0x202442082 | 10 => 0x88824042 | 11 => 0x104444042 | 12 => 0x404210308 | 13 => 0x408110290 | 14 => 0x402220504 | 15 => 0x402140884 | 16 => 0x4080a0450 | 17 => 0x4040c0848 | 18 => 0xc0212028 | 19 => 0x140111030 | 20 => 0xa0224024 | 21 => 0x110144024 | 22 => 0x2200a1030 | 23 => 0x2100c2028 | 24 => 0x25081801 | 25 => 0x19082401 | 26 => 0x42901801 | 27 => 0x42602401 | 28 => 0x18904201
  | _ => 0x24604201

def cosetTab (k : Fin 30) (i : Fin 35) : Bool := bitPred (cosetMask k) i.val

def fanoStep (a : Fin 3) (k : Fin 30) : Fin 30 :=
  match a.val with
  | 0 =>
    match k.val with
    | 0 => 13 | 1 => 19 | 2 => 7 | 3 => 18 | 4 => 6 | 5 => 12 | 6 => 15 | 7 => 21 | 8 => 1 | 9 => 20 | 10 => 0 | 11 => 14 | 12 => 9 | 13 => 23 | 14 => 3 | 15 => 22 | 16 => 2 | 17 => 8 | 18 => 11 | 19 => 17 | 20 => 5 | 21 => 16 | 22 => 4 | 23 => 10 | 24 => 26 | 25 => 28 | 26 => 24 | 27 => 29 | 28 => 25
    | _ => 27
  | 1 =>
    match k.val with
    | 0 => 26 | 1 => 19 | 2 => 28 | 3 => 13 | 4 => 21 | 5 => 15 | 6 => 27 | 7 => 5 | 8 => 25 | 9 => 16 | 10 => 0 | 11 => 14 | 12 => 29 | 13 => 3 | 14 => 24 | 15 => 22 | 16 => 1 | 17 => 20 | 18 => 11 | 19 => 9 | 20 => 6 | 21 => 8 | 22 => 7 | 23 => 10 | 24 => 18 | 25 => 4 | 26 => 23 | 27 => 17 | 28 => 2
    | _ => 12
  | _ =>
    match k.val with
    | 0 => 29 | 1 => 27 | 2 => 20 | 3 => 18 | 4 => 14 | 5 => 12 | 6 => 3 | 7 => 5 | 8 => 1 | 9 => 4 | 10 => 0 | 11 => 2 | 12 => 22 | 13 => 19 | 14 => 24 | 15 => 26 | 16 => 6 | 17 => 8 | 18 => 16 | 19 => 13 | 20 => 25 | 21 => 28 | 22 => 7 | 23 => 10 | 24 => 9 | 25 => 11 | 26 => 15 | 27 => 17 | 28 => 21
    | _ => 23

def fanoStepInv (a : Fin 3) (k : Fin 30) : Fin 30 :=
  match a.val with
  | 0 =>
    match k.val with
    | 0 => 10 | 1 => 8 | 2 => 16 | 3 => 14 | 4 => 22 | 5 => 20 | 6 => 4 | 7 => 2 | 8 => 17 | 9 => 12 | 10 => 23 | 11 => 18 | 12 => 5 | 13 => 0 | 14 => 11 | 15 => 6 | 16 => 21 | 17 => 19 | 18 => 3 | 19 => 1 | 20 => 9 | 21 => 7 | 22 => 15 | 23 => 13 | 24 => 26 | 25 => 28 | 26 => 24 | 27 => 29 | 28 => 25
    | _ => 27
  | 1 =>
    match k.val with
    | 0 => 10 | 1 => 16 | 2 => 28 | 3 => 13 | 4 => 25 | 5 => 7 | 6 => 20 | 7 => 22 | 8 => 21 | 9 => 19 | 10 => 23 | 11 => 18 | 12 => 29 | 13 => 3 | 14 => 11 | 15 => 5 | 16 => 9 | 17 => 27 | 18 => 24 | 19 => 1 | 20 => 17 | 21 => 4 | 22 => 15 | 23 => 26 | 24 => 14 | 25 => 8 | 26 => 0 | 27 => 6 | 28 => 2
    | _ => 12
  | _ =>
    match k.val with
    | 0 => 10 | 1 => 8 | 2 => 11 | 3 => 6 | 4 => 9 | 5 => 7 | 6 => 16 | 7 => 22 | 8 => 17 | 9 => 24 | 10 => 23 | 11 => 25 | 12 => 5 | 13 => 19 | 14 => 4 | 15 => 26 | 16 => 18 | 17 => 27 | 18 => 3 | 19 => 13 | 20 => 2 | 21 => 28 | 22 => 12 | 23 => 29 | 24 => 14 | 25 => 20 | 26 => 15 | 27 => 1 | 28 => 21
    | _ => 0

theorem cosetTab_step : ∀ (a : Fin 3) (k : Fin 30) (i : Fin 35),
    cosetTab k (jmap a i) = cosetTab (fanoStep a k) i := by
  decide +kernel

theorem cosetTab_inj : ∀ k k' : Fin 30, (∀ i : Fin 35, cosetTab k i = cosetTab k' i) → k = k' := by
  decide +kernel

theorem fanoStepInv_left : ∀ (a : Fin 3) (k : Fin 30), fanoStepInv a (fanoStep a k) = k := by
  decide +kernel

/-- Index of the pulled-back plane among the 30 (`0` if it is none of them). -/
def fanoIdx (σ : Fin 7 → Fin 7) : Fin 30 :=
  ((List.finRange 30).find? (fun k => (List.finRange 35).all (fun i => lineSet σ i == cosetTab k i))).getD 0

theorem finRange30_find_eq : ∀ k : Fin 30, (List.finRange 30).find? (fun x => x == k) = some k := by
  decide +kernel

theorem fanoIdx_spec {σ : Fin 7 → Fin 7} {k : Fin 30} (h : ∀ i, lineSet σ i = cosetTab k i) :
    fanoIdx σ = k := by
  have hpred : (fun k' : Fin 30 => (List.finRange 35).all (fun i => lineSet σ i == cosetTab k' i)) =
      (fun k' => k' == k) := by
    funext k'
    by_cases hk : k' = k
    · subst hk
      rw [beq_self_eq_true, List.all_eq_true]
      intro i _
      rw [h i, beq_self_eq_true]
    · rw [beq_false_of_ne hk]
      cases hc : (List.finRange 35).all (fun i => lineSet σ i == cosetTab k' i) with
      | false => rfl
      | true =>
        exfalso; apply hk
        rw [List.all_eq_true] at hc
        refine (cosetTab_inj k k' (fun i => ?_)).symm
        have hi := hc i (List.mem_finRange i)
        rw [beq_iff_eq] at hi
        rw [← h i, hi]
  unfold fanoIdx
  rw [hpred, finRange30_find_eq]
  rfl

/-! ### 3. The projection and its transition law -/

theorem cPos_id : ∀ c : Fin 7, cPos Perm.id c = c := by decide +kernel

theorem lineSet_id : ∀ i : Fin 35, lineSet (cPos Perm.id) i = cosetTab 0 i := by decide +kernel

theorem cPos_comp_inner1 (p : Perm) (a : Fin 3) (c : Fin 7) :
    cPos (p.comp (layerTurn a 1)) c = cPos p c := by
  unfold cPos cornerPlace0; rw [Perm.apply_comp, layerTurn_inner1_fixes_movable]

theorem cPos_comp_inner2 (p : Perm) (a : Fin 3) (c : Fin 7) :
    cPos (p.comp (layerTurn a 2)) c = cPos p c := by
  unfold cPos cornerPlace0; rw [Perm.apply_comp, layerTurn_inner2_fixes_movable]

theorem cPos_comp_outer {p : Perm} (hp : InAnchored p) (a : Fin 3) (c : Fin 7) :
    cPos (p.comp (layerTurn a 3)) c = cPos p (genCPos a c) := by
  rw [cPos_comp hp (layerTurn3_inAnchored a), cPos_layerTurn3]

theorem lineSet_outer {p : Perm} (hp : InAnchored p) (a : Fin 3) (i : Fin 35) :
    lineSet (cPos (p.comp (layerTurn a 3))) i = lineSet (cPos p) (jmap a i) := by
  unfold lineSet
  rw [cPos_comp_outer hp, cPos_comp_outer hp, cPos_comp_outer hp]
  exact lineSet_gen (cPos p) a i

/-- Every anchored state pulls the plane back to one of the 30 tabulated planes. -/
theorem lineSet_anchored {p : Perm} (hp : InAnchored p) :
    ∃ k : Fin 30, ∀ i, lineSet (cPos p) i = cosetTab k i := by
  induction hp with
  | id => exact ⟨0, lineSet_id⟩
  | @step a l q hq ih =>
    obtain ⟨k, hk⟩ := ih
    match l with
    | ⟨0, _⟩ =>
      refine ⟨k, fun i => ?_⟩
      have h : cPos (q.comp (layerTurn a 1)) = cPos q := funext (cPos_comp_inner1 q a)
      exact (congrArg (fun σ => lineSet σ i) h).trans (hk i)
    | ⟨1, _⟩ =>
      refine ⟨k, fun i => ?_⟩
      have h : cPos (q.comp (layerTurn a 2)) = cPos q := funext (cPos_comp_inner2 q a)
      exact (congrArg (fun σ => lineSet σ i) h).trans (hk i)
    | ⟨2, _⟩ =>
      exact ⟨fanoStep a k, fun i => (lineSet_outer hq a i).trans ((hk (jmap a i)).trans (cosetTab_step a k i))⟩

abbrev QF := Fin 30 × Fin 729

def projF (p : Perm) : QF := (fanoIdx (cPos p), (proj5103 p).2)

def q0F : QF := (0, 0)
def qStarF : QF := (28, 0)

def stepQF (a : Fin 3) (q : QF) : QF := (fanoStep a q.1, stepTw5103 a q.2)
def invStepQF (a : Fin 3) (q : QF) : QF := (fanoStepInv a q.1, invStepTw5103 a q.2)

theorem invStepQF_left (a : Fin 3) (q : QF) : invStepQF a (stepQF a q) = q := by
  rcases q with ⟨k, t⟩
  unfold invStepQF stepQF
  rw [fanoStepInv_left, invStepTw5103_left]

theorem projF_id : projF Perm.id = q0F := by
  unfold projF q0F
  rw [fanoIdx_spec lineSet_id, proj5103_id]
  rfl

theorem projF_comp_inner1 {p : Perm} (hp : InAnchored p) (a : Fin 3) :
    projF (p.comp (layerTurn a 1)) = projF p := by
  unfold projF
  rw [funext (cPos_comp_inner1 p a), proj5103_comp_inner1 hp a]

theorem projF_comp_inner2 {p : Perm} (hp : InAnchored p) (a : Fin 3) :
    projF (p.comp (layerTurn a 2)) = projF p := by
  unfold projF
  rw [funext (cPos_comp_inner2 p a), proj5103_comp_inner2 hp a]

theorem projF_comp_outer {p : Perm} (hp : InAnchored p) (a : Fin 3) :
    projF (p.comp (layerTurn a 3)) = stepQF a (projF p) := by
  obtain ⟨k, hk⟩ := lineSet_anchored hp
  have h1 : fanoIdx (cPos p) = k := fanoIdx_spec hk
  have h2 : fanoIdx (cPos (p.comp (layerTurn a 3))) = fanoStep a k :=
    fanoIdx_spec (fun i => (lineSet_outer hp a i).trans ((hk (jmap a i)).trans (cosetTab_step a k i)))
  unfold projF stepQF
  rw [h1, h2, proj5103_comp_outer hp a]
  rfl

theorem projF_comp_pow_inner1 {p : Perm} (hp : InAnchored p) (a : Fin 3) (k : Nat) :
    projF (p.comp ((layerTurn a 1).pow k)) = projF p := by
  have hg : InAnchored (layerTurn a 1) := by
    have h := InAnchored.step a ⟨0, by omega⟩ InAnchored.id
    change InAnchored (Perm.id.comp (layerTurn a 1)) at h
    rwa [Perm.id_comp (layerTurn_isCanon _ _)] at h
  induction k generalizing p with
  | zero => rw [Perm.pow, Perm.comp_id (inAnchored_isCanon hp)]
  | succ m ih =>
    change projF (p.comp ((layerTurn a 1).comp ((layerTurn a 1).pow m))) = projF p
    rw [← Perm.comp_assoc, ih (inAnchored_comp hp hg), projF_comp_inner1 hp a]

theorem projF_comp_pow_inner2 {p : Perm} (hp : InAnchored p) (a : Fin 3) (k : Nat) :
    projF (p.comp ((layerTurn a 2).pow k)) = projF p := by
  have hg : InAnchored (layerTurn a 2) := by
    have h := InAnchored.step a ⟨1, by omega⟩ InAnchored.id
    change InAnchored (Perm.id.comp (layerTurn a 2)) at h
    rwa [Perm.id_comp (layerTurn_isCanon _ _)] at h
  induction k generalizing p with
  | zero => rw [Perm.pow, Perm.comp_id (inAnchored_isCanon hp)]
  | succ m ih =>
    change projF (p.comp ((layerTurn a 2).comp ((layerTurn a 2).pow m))) = projF p
    rw [← Perm.comp_assoc, ih (inAnchored_comp hp hg), projF_comp_inner2 hp a]

theorem projF_comp_pow_outer {p : Perm} (hp : InAnchored p) (a : Fin 3) (k : Nat) :
    projF (p.comp ((layerTurn a 3).pow k)) = iterateN (stepQF a) k (projF p) := by
  induction k generalizing p with
  | zero => rw [Perm.pow, Perm.comp_id (inAnchored_isCanon hp)]; rfl
  | succ m ih =>
    have hg := layerTurn3_inAnchored a
    rw [Perm.pow, ← Perm.comp_assoc, ih (inAnchored_comp hp hg), projF_comp_outer hp a]
    rfl

theorem projF_step (p : Perm) (a : Fin 3) (u : AxisBlock) (hp : InAnchored p) :
    projF (p.comp (blockPerm a u)) = iterateN (stepQF a) (blockU3 u) (projF p) := by
  have hg1 : InAnchored (layerTurn a 1) := by
    have h := InAnchored.step a ⟨0, by omega⟩ InAnchored.id
    change InAnchored (Perm.id.comp (layerTurn a 1)) at h
    rwa [Perm.id_comp (layerTurn_isCanon _ _)] at h
  have hg2 : InAnchored (layerTurn a 2) := by
    have h := InAnchored.step a ⟨1, by omega⟩ InAnchored.id
    change InAnchored (Perm.id.comp (layerTurn a 2)) at h
    rwa [Perm.id_comp (layerTurn_isCanon _ _)] at h
  unfold blockPerm
  rw [← Perm.comp_assoc, ← Perm.comp_assoc]
  rw [projF_comp_pow_outer (inAnchored_comp (inAnchored_comp hp (inAnchored_pow hg1 _)) (inAnchored_pow hg2 _))]
  rw [projF_comp_pow_inner2 (inAnchored_comp hp (inAnchored_pow hg1 _))]
  rw [projF_comp_pow_inner1 hp]

theorem projF_eq_of_corner_eq {p q : Perm}
    (h : ∀ u : Place, isCornerPlace u = true → p.apply u = q.apply u) :
    projF p = projF q := by
  have hcpos : ∀ c, cPos p c = cPos q c := fun c => by
    unfold cPos cornerPlace0; rw [h _ (cornerSticker_isCorner c 0)]
  unfold projF
  rw [funext hcpos, proj5103_eq_of_corner_eq h]

/-! ### Fast corner evaluation (copied verbatim from `KernelSSQTM38`, which this file does not import) -/

def cornerStepF (st : (Fin 7 → Fin 7) × (Fin 7 → Fin 3)) (a : Fin 3) :
    (Fin 7 → Fin 7) × (Fin 7 → Fin 3) :=
  (fun c => st.1 (genCPos a c), fun c => addMod3 (st.2 (genCPos a c)) (genCOri a c))

def evalCornerFastAux (st : (Fin 7 → Fin 7) × (Fin 7 → Fin 3)) :
    List (Fin 3 × Nat) → (Fin 7 → Fin 7) × (Fin 7 → Fin 3)
  | [] => st
  | (a, k) :: rest => evalCornerFastAux (iterateN (fun s => cornerStepF s a) k st) rest

def evalCornerFast (w : List (Fin 3 × Nat)) : (Fin 7 → Fin 7) × (Fin 7 → Fin 3) :=
  evalCornerFastAux (id, fun _ => 0) w

theorem cPos_cOri_pow_layerTurn3 {p : Perm} (hp : InAnchored p) (a : Fin 3) :
    ∀ (k : Nat) (st : (Fin 7 → Fin 7) × (Fin 7 → Fin 3)),
      (∀ c, cPos p c = st.1 c) → (∀ c, cOri p c = st.2 c) →
      (∀ c, cPos (p.comp ((layerTurn a 3).pow k)) c = (iterateN (fun s => cornerStepF s a) k st).1 c) ∧
      (∀ c, cOri (p.comp ((layerTurn a 3).pow k)) c = (iterateN (fun s => cornerStepF s a) k st).2 c) := by
  intro k
  induction k generalizing p with
  | zero =>
    intro st h1 h2
    rw [Perm.pow, Perm.comp_id (inAnchored_isCanon hp)]
    exact ⟨h1, h2⟩
  | succ m ih =>
    intro st h1 h2
    have hg := layerTurn3_inAnchored a
    rw [Perm.pow, ← Perm.comp_assoc]
    apply ih (inAnchored_comp hp hg) (cornerStepF st a)
    · intro c; rw [cPos_comp hp hg, cPos_layerTurn3, h1]; rfl
    · intro c; rw [cOri_comp hp hg, cPos_layerTurn3, cOri_layerTurn3, h2]; rfl

theorem evalCornerFast_spec (w : List (Fin 3 × Nat)) :
    (∀ c, cPos (evalCornerWordL w) c = (evalCornerFast w).1 c) ∧
    (∀ c, cOri (evalCornerWordL w) c = (evalCornerFast w).2 c) := by
  have haux : ∀ (l : List (Fin 3 × Nat)) (acc : Perm) (st : (Fin 7 → Fin 7) × (Fin 7 → Fin 3)),
      InAnchored acc → (∀ c, cPos acc c = st.1 c) → (∀ c, cOri acc c = st.2 c) →
      (∀ c, cPos (l.foldl (fun a ak => a.comp ((layerTurn ak.1 3).pow ak.2)) acc) c = (evalCornerFastAux st l).1 c) ∧
      (∀ c, cOri (l.foldl (fun a ak => a.comp ((layerTurn ak.1 3).pow ak.2)) acc) c = (evalCornerFastAux st l).2 c) := by
    intro l
    induction l with
    | nil => intro acc st _ h1 h2; exact ⟨h1, h2⟩
    | cons hd tl ih =>
      intro acc st hacc h1 h2
      have hpow := cPos_cOri_pow_layerTurn3 hacc hd.1 hd.2 st h1 h2
      exact ih _ _ (inAnchored_comp hacc (inAnchored_pow (layerTurn3_inAnchored hd.1) hd.2)) hpow.1 hpow.2
  have hid : (∀ c : Fin 7, cPos Perm.id c = c) ∧ (∀ c : Fin 7, cOri Perm.id c = 0) := by decide +kernel
  exact haux w Perm.id (id, fun _ => 0) InAnchored.id hid.1 hid.2

/-! ### 4. `Vec30`: a function `QF → Nat` packed into 30 numbers of 729 slots -/

structure Vec30 where
  v0 : Nat
  v1 : Nat
  v2 : Nat
  v3 : Nat
  v4 : Nat
  v5 : Nat
  v6 : Nat
  v7 : Nat
  v8 : Nat
  v9 : Nat
  v10 : Nat
  v11 : Nat
  v12 : Nat
  v13 : Nat
  v14 : Nat
  v15 : Nat
  v16 : Nat
  v17 : Nat
  v18 : Nat
  v19 : Nat
  v20 : Nat
  v21 : Nat
  v22 : Nat
  v23 : Nat
  v24 : Nat
  v25 : Nat
  v26 : Nat
  v27 : Nat
  v28 : Nat
  v29 : Nat

def Vec30.zero : Vec30 := ⟨0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0⟩
def Vec30.add (a b : Vec30) : Vec30 :=
  ⟨a.v0 + b.v0, a.v1 + b.v1, a.v2 + b.v2, a.v3 + b.v3, a.v4 + b.v4, a.v5 + b.v5, a.v6 + b.v6, a.v7 + b.v7, a.v8 + b.v8, a.v9 + b.v9, a.v10 + b.v10, a.v11 + b.v11, a.v12 + b.v12, a.v13 + b.v13, a.v14 + b.v14, a.v15 + b.v15, a.v16 + b.v16, a.v17 + b.v17, a.v18 + b.v18, a.v19 + b.v19, a.v20 + b.v20, a.v21 + b.v21, a.v22 + b.v22, a.v23 + b.v23, a.v24 + b.v24, a.v25 + b.v25, a.v26 + b.v26, a.v27 + b.v27, a.v28 + b.v28, a.v29 + b.v29⟩
def Vec30.scale (k : Nat) (a : Vec30) : Vec30 :=
  ⟨k * a.v0, k * a.v1, k * a.v2, k * a.v3, k * a.v4, k * a.v5, k * a.v6, k * a.v7, k * a.v8, k * a.v9, k * a.v10, k * a.v11, k * a.v12, k * a.v13, k * a.v14, k * a.v15, k * a.v16, k * a.v17, k * a.v18, k * a.v19, k * a.v20, k * a.v21, k * a.v22, k * a.v23, k * a.v24, k * a.v25, k * a.v26, k * a.v27, k * a.v28, k * a.v29⟩

def Vec30.coord (v : Vec30) (p : Fin 30) : Nat :=
  match p.val with
  | 0 => v.v0 | 1 => v.v1 | 2 => v.v2 | 3 => v.v3 | 4 => v.v4 | 5 => v.v5 | 6 => v.v6 | 7 => v.v7 | 8 => v.v8 | 9 => v.v9 | 10 => v.v10 | 11 => v.v11 | 12 => v.v12 | 13 => v.v13 | 14 => v.v14 | 15 => v.v15 | 16 => v.v16 | 17 => v.v17 | 18 => v.v18 | 19 => v.v19 | 20 => v.v20 | 21 => v.v21 | 22 => v.v22 | 23 => v.v23 | 24 => v.v24 | 25 => v.v25 | 26 => v.v26 | 27 => v.v27 | 28 => v.v28 | _ => v.v29

def Vec30.Represents (v : Vec30) (f : QF → Nat) (B : Nat) : Prop :=
  (∀ p : Fin 30, v.coord p < 2 ^ (729 * W33)) ∧
  (∀ q : QF, getSlot W33 (v.coord q.1) q.2.val = f q ∧ f q ≤ B)

theorem Vec30.rep_congr {v : Vec30} {f g : QF → Nat} {B : Nat} (hv : v.Represents f B)
    (h : ∀ q, f q = g q) : v.Represents g B :=
  ⟨hv.1, fun q => by rw [← h q]; exact hv.2 q⟩

theorem Vec30.zero_coord (p : Fin 30) : Vec30.zero.coord p = 0 := by
  match p with | ⟨0, _⟩ | ⟨1, _⟩ | ⟨2, _⟩ | ⟨3, _⟩ | ⟨4, _⟩ | ⟨5, _⟩ | ⟨6, _⟩ | ⟨7, _⟩ | ⟨8, _⟩ | ⟨9, _⟩ | ⟨10, _⟩ | ⟨11, _⟩ | ⟨12, _⟩ | ⟨13, _⟩ | ⟨14, _⟩ | ⟨15, _⟩ | ⟨16, _⟩ | ⟨17, _⟩ | ⟨18, _⟩ | ⟨19, _⟩ | ⟨20, _⟩ | ⟨21, _⟩ | ⟨22, _⟩ | ⟨23, _⟩ | ⟨24, _⟩ | ⟨25, _⟩ | ⟨26, _⟩ | ⟨27, _⟩ | ⟨28, _⟩ | ⟨29, _⟩ => rfl | ⟨_ + 30, h⟩ => exact absurd h (by omega)

theorem Vec30.zero_rep : Vec30.zero.Represents (fun _ => 0) 0 := by
  refine ⟨fun p => ?_, fun q => ?_⟩
  · rw [Vec30.zero_coord]; exact Nat.pow_pos (by omega)
  · rw [Vec30.zero_coord]; exact ⟨by unfold getSlot; simp, Nat.le_refl 0⟩

theorem Vec30.add_coord (a b : Vec30) (p : Fin 30) : (a.add b).coord p = a.coord p + b.coord p := by
  match p with | ⟨0, _⟩ | ⟨1, _⟩ | ⟨2, _⟩ | ⟨3, _⟩ | ⟨4, _⟩ | ⟨5, _⟩ | ⟨6, _⟩ | ⟨7, _⟩ | ⟨8, _⟩ | ⟨9, _⟩ | ⟨10, _⟩ | ⟨11, _⟩ | ⟨12, _⟩ | ⟨13, _⟩ | ⟨14, _⟩ | ⟨15, _⟩ | ⟨16, _⟩ | ⟨17, _⟩ | ⟨18, _⟩ | ⟨19, _⟩ | ⟨20, _⟩ | ⟨21, _⟩ | ⟨22, _⟩ | ⟨23, _⟩ | ⟨24, _⟩ | ⟨25, _⟩ | ⟨26, _⟩ | ⟨27, _⟩ | ⟨28, _⟩ | ⟨29, _⟩ => rfl | ⟨_ + 30, h⟩ => exact absurd h (by omega)

theorem Vec30.scale_coord (c : Nat) (a : Vec30) (p : Fin 30) : (a.scale c).coord p = c * a.coord p := by
  match p with | ⟨0, _⟩ | ⟨1, _⟩ | ⟨2, _⟩ | ⟨3, _⟩ | ⟨4, _⟩ | ⟨5, _⟩ | ⟨6, _⟩ | ⟨7, _⟩ | ⟨8, _⟩ | ⟨9, _⟩ | ⟨10, _⟩ | ⟨11, _⟩ | ⟨12, _⟩ | ⟨13, _⟩ | ⟨14, _⟩ | ⟨15, _⟩ | ⟨16, _⟩ | ⟨17, _⟩ | ⟨18, _⟩ | ⟨19, _⟩ | ⟨20, _⟩ | ⟨21, _⟩ | ⟨22, _⟩ | ⟨23, _⟩ | ⟨24, _⟩ | ⟨25, _⟩ | ⟨26, _⟩ | ⟨27, _⟩ | ⟨28, _⟩ | ⟨29, _⟩ => rfl | ⟨_ + 30, h⟩ => exact absurd h (by omega)

theorem Vec30.add_rep {a b : Vec30} {fa fb : QF → Nat} {Ba Bb : Nat}
    (ha : a.Represents fa Ba) (hb : b.Represents fb Bb) (hB : Ba + Bb < 2 ^ W33) :
    (a.add b).Represents (fun q => fa q + fb q) (Ba + Bb) := by
  have hslot : ∀ p : Fin 30,
      a.coord p + b.coord p < 2 ^ (729 * W33) ∧
      ∀ j, j < 729 → getSlot W33 (a.coord p + b.coord p) j =
        getSlot W33 (a.coord p) j + getSlot W33 (b.coord p) j := fun p =>
    slots_add (ha.1 p) (hb.1 p) (fun j hj => by
      have h1 := ha.2 (p, ⟨j, hj⟩); have h2 := hb.2 (p, ⟨j, hj⟩)
      rw [h1.1, h2.1]; omega)
  refine ⟨fun p => by rw [Vec30.add_coord]; exact (hslot p).1, fun q => ?_⟩
  rcases q with ⟨p, t⟩
  rw [Vec30.add_coord, (hslot p).2 t.val t.isLt, (ha.2 (p, t)).1, (hb.2 (p, t)).1]
  exact ⟨rfl, Nat.add_le_add (ha.2 (p, t)).2 (hb.2 (p, t)).2⟩

theorem Vec30.scale_rep {a : Vec30} {fa : QF → Nat} {Ba : Nat}
    (k : Nat) (ha : a.Represents fa Ba) (hB : k * Ba < 2 ^ W33) :
    (a.scale k).Represents (fun q => k * fa q) (k * Ba) := by
  have hslot : ∀ p : Fin 30,
      k * a.coord p < 2 ^ (729 * W33) ∧
      ∀ j, j < 729 → getSlot W33 (k * a.coord p) j = k * getSlot W33 (a.coord p) j := fun p =>
    slots_mul_left (ha.1 p) (fun j hj => by
      have h1 := ha.2 (p, ⟨j, hj⟩)
      rw [h1.1]
      have hle : k * fa (p, ⟨j, hj⟩) ≤ k * Ba := Nat.mul_le_mul_left k h1.2
      omega)
  refine ⟨fun p => by rw [Vec30.scale_coord]; exact (hslot p).1, fun q => ?_⟩
  rcases q with ⟨p, t⟩
  rw [Vec30.scale_coord, (hslot p).2 t.val t.isLt, (ha.2 (p, t)).1]
  exact ⟨rfl, Nat.mul_le_mul_left k (ha.2 (p, t)).2⟩

end Rubik4x4.KernelSuperBTM35
