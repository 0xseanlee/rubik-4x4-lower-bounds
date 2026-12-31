# Generate Rubik4x4/FanoCoreB.lean and Rubik4x4/KernelSuperBTM35.lean (kernel-only proof of supercube BTM >= 35).
import json, sys
DST = sys.argv[1]
D = json.load(open('fano_data.json'))
lines = [tuple(l) for l in D['lines']]
TRI = [tuple(t) for t in D['tri']]
cos = D['cosets']; fstep = D['fstep']; finv = D['finv']
kStar, tStar = D['target']; Wval = D['W']
assert tStar == 0
GP = [[0,1,2,5,3,6,4],[0,2,6,3,4,1,5],[4,1,0,3,6,5,2]]
NK = 30
masks = [sum(1 << i for i in range(35) if L[i]) for L in cos]
TIDX = {t: i for i, t in enumerate(TRI)}
jmap = [[TIDX[tuple(sorted(GP[a][x] for x in TRI[i]))] for i in range(35)] for a in range(3)]

def tbl(name, args, vals, ty):
    cases = " | ".join(f"{i} => {v}" for i, v in enumerate(vals[:-1]))
    return f"def {name} {args} : {ty} :=\n  match k.val with\n  | {cases}\n  | _ => {vals[-1]}\n"

def fin_cases(n, body, var="k"):  # match over ⟨i,_⟩ patterns sharing one body
    pats = " | ".join(f"⟨{i}, _⟩" for i in range(n))
    return f"match {var} with | {pats} => {body} | ⟨_ + {n}, h⟩ => exact absurd h (by omega)"

V = [f"v{i}" for i in range(NK)]
fano = []
fano.append("""import Rubik4x4.Q5103Core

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

def slotMask33 : Nat := 0x""" + "f" * 46 + """

theorem slotMask33_eq : slotMask33 = 1 <<< W33 - 1 := by decide +kernel

/-! ### 1. Triples of corner slots and the Fano plane -/

/-- The 35 three-element subsets of `Fin 7`, in lexicographic order. -/
def triList : List (Fin 7 × Fin 7 × Fin 7) :=
  [""" + ", ".join(f"({a}, {b}, {c})" for a, b, c in TRI) + """]

def triA (i : Fin 35) : Fin 7 := (triList.getD i.val (0, 0, 0)).1
def triB (i : Fin 35) : Fin 7 := (triList.getD i.val (0, 0, 0)).2.1
def triC (i : Fin 35) : Fin 7 := (triList.getD i.val (0, 0, 0)).2.2

/-- The seven lines of the Fano plane used for the quotient. -/
def lineList : List (Fin 7 × Fin 7 × Fin 7) :=
  [""" + ", ".join(f"({a}, {b}, {c})" for a, b, c in lines) + """]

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
""")
for a in range(3):
    fano.append(f"  | {a if a < 2 else '_'} =>\n    match i.val with\n    | " + " | ".join(f"{i} => {jmap[a][i]}" for i in range(34)) + f"\n    | _ => {jmap[a][34]}\n")
fano.append("""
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

""")
fano.append("def cosetMask (k : Fin 30) : Nat :=\n  match k.val with\n  | " +
            " | ".join(f"{i} => 0x{masks[i]:x}" for i in range(NK - 1)) + f"\n  | _ => 0x{masks[-1]:x}\n\n")
fano.append("def cosetTab (k : Fin 30) (i : Fin 35) : Bool := bitPred (cosetMask k) i.val\n\n")
for nm, T in (("fanoStep", fstep), ("fanoStepInv", finv)):
    fano.append(f"def {nm} (a : Fin 3) (k : Fin 30) : Fin 30 :=\n  match a.val with\n")
    for a in range(3):
        fano.append(f"  | {a if a < 2 else '_'} =>\n    match k.val with\n    | " + " | ".join(f"{i} => {T[a][i]}" for i in range(NK - 1)) + f"\n    | _ => {T[a][NK-1]}\n")
    fano.append("\n")
fano.append("""theorem cosetTab_step : ∀ (a : Fin 3) (k : Fin 30) (i : Fin 35),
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
def qStarF : QF := (""" + str(kStar) + """, 0)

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
""")
for v in V: fano.append(f"  {v} : Nat\n")
zero = ", ".join("0" for _ in V)
fano.append(f"""
def Vec30.zero : Vec30 := ⟨{zero}⟩
def Vec30.add (a b : Vec30) : Vec30 :=
  ⟨{", ".join(f"a.{v} + b.{v}" for v in V)}⟩
def Vec30.scale (k : Nat) (a : Vec30) : Vec30 :=
  ⟨{", ".join(f"k * a.{v}" for v in V)}⟩

def Vec30.coord (v : Vec30) (p : Fin 30) : Nat :=
  match p.val with
  | {" | ".join(f"{i} => v.{V[i]}" for i in range(NK-1))} | _ => v.{V[-1]}

def Vec30.Represents (v : Vec30) (f : QF → Nat) (B : Nat) : Prop :=
  (∀ p : Fin 30, v.coord p < 2 ^ (729 * W33)) ∧
  (∀ q : QF, getSlot W33 (v.coord q.1) q.2.val = f q ∧ f q ≤ B)

theorem Vec30.rep_congr {{v : Vec30}} {{f g : QF → Nat}} {{B : Nat}} (hv : v.Represents f B)
    (h : ∀ q, f q = g q) : v.Represents g B :=
  ⟨hv.1, fun q => by rw [← h q]; exact hv.2 q⟩

theorem Vec30.zero_coord (p : Fin 30) : Vec30.zero.coord p = 0 := by
  {fin_cases(NK, "rfl", "p")}

theorem Vec30.zero_rep : Vec30.zero.Represents (fun _ => 0) 0 := by
  refine ⟨fun p => ?_, fun q => ?_⟩
  · rw [Vec30.zero_coord]; exact Nat.pow_pos (by omega)
  · rw [Vec30.zero_coord]; exact ⟨by unfold getSlot; simp, Nat.le_refl 0⟩

theorem Vec30.add_coord (a b : Vec30) (p : Fin 30) : (a.add b).coord p = a.coord p + b.coord p := by
  {fin_cases(NK, "rfl", "p")}

theorem Vec30.scale_coord (c : Nat) (a : Vec30) (p : Fin 30) : (a.scale c).coord p = c * a.coord p := by
  {fin_cases(NK, "rfl", "p")}

theorem Vec30.add_rep {{a b : Vec30}} {{fa fb : QF → Nat}} {{Ba Bb : Nat}}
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

theorem Vec30.scale_rep {{a : Vec30}} {{fa : QF → Nat}} {{Ba : Nat}}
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
""")
open(f"{DST}/Rubik4x4/FanoCoreB.lean", "w").write("".join(fano))

# ---------------------------------------------------------------- KernelSuperBTM35.lean
K = []
K.append(f"""import Rubik4x4.SuperOps0
import Rubik4x4.SuperOps1
import Rubik4x4.SuperOps2
import Rubik4x4.SuperCube

/-!
# Kernel-verified lower bound for the 4×4×4 supercube in BTM: `≥ 35` (Fano-plane corner quotient)

Zero `sorry`, zero `admit`, zero `native_decide`.

Proves `∃ s : LState, ReachableL s ∧ ¬ SolvableInL Metric.BTM 34 s`: some reachable position of the
4×4×4 cube with all stickers distinguishable (labelled centres) cannot be solved in `≤ 34` block turns.
It uses the `21,870`-class corner quotient `QF = Fin 30 × Fin 729` of `FanoCoreB` (fiber `H = 168`), an
exact packed-`Nat` dynamic program over canonical words of BTM cost `≤ 34`, and `lower_bound_anchored_L`
of `SuperCube`, which counts labelled states (`2 · (24!/2)²` per corner state, no colour fibre).
-/

namespace Rubik4x4.KernelSuperBTM35

open Rubik4x4 Rubik4x4.KernelSSQTM38

""")
for a in range(3):
    K.append(f"def stepA{a} (x : Vec30) : Vec30 :=\n  ⟨" + ", ".join(f"twStepS{a} x.{V[finv[a][k]]}" for k in range(NK)) + "⟩\n\n")
    K.append(f"""theorem stepA{a}_coord (x : Vec30) (k : Fin 30) :
    (stepA{a} x).coord k = twStepS{a} (x.coord (fanoStepInv {a} k)) := by
  {fin_cases(NK, "rfl")}

""")
K.append("""def stepA (a : Fin 3) : Vec30 → Vec30 :=
  match a with | ⟨0, _⟩ => stepA0 | ⟨1, _⟩ => stepA1 | ⟨2, _⟩ => stepA2

theorem stepA_rep (a : Fin 3) {x : Vec30} {f : QF → Nat} {B : Nat}
    (hx : x.Represents f B) :
    (stepA a x).Represents (fun q => f (invStepQF a q)) B := by
  match a with
""")
for a in range(3):
    K.append(f"""  | ⟨{a}, _⟩ =>
    refine ⟨fun p => ?_, fun ⟨p, t⟩ => ?_⟩
    · rw [show stepA ⟨{a}, _⟩ x = stepA{a} x from rfl, stepA{a}_coord]; exact (twStepS{a}_sound _).1
    · change getSlot W33 ((stepA{a} x).coord p) t.val = f (invStepQF {a} (p, t)) ∧ _
      rw [stepA{a}_coord, (twStepS{a}_sound _).2 t]
      exact hx.2 (invStepQF {a} (p, t))
""")
K.append("""
/-- One axis of the BTM recurrence: `q0 + step (q1 + step (q2 + step q1))`, where the block
counts of BTM give `q0 = 9·A₀ + 6·A₁` (outer layer unturned), `q1 = 3·A₀ + 12·A₁ + 1·A₂` (outer layer
turned by 1 or 3 quarters) and `q2 = 3·A₀ + 13·A₁` (outer layer turned by a half); `Aₖ` is the
availability vector at lag `k`. -/
def applyAxis (step : Vec30 → Vec30) (eb1 eb2 eb3 : Vec30) : Vec30 :=
  let q0 := (eb1.scale 9).add (eb2.scale 6)
  let q1 := (eb1.scale 3).add ((eb2.scale 12).add (eb3.scale 1))
  let q2 := (eb1.scale 3).add (eb2.scale 13)
  q0.add (step (q1.add (step (q2.add (step q1)))))

theorem btm_blockCount_vals :
    blockCount Metric.BTM 1 0 = 9 ∧ blockCount Metric.BTM 2 0 = 6 ∧
    blockCount Metric.BTM 3 0 = 0 ∧ blockCount Metric.BTM 4 0 = 0 ∧
    blockCount Metric.BTM 1 1 = 3 ∧ blockCount Metric.BTM 2 1 = 12 ∧
    blockCount Metric.BTM 3 1 = 1 ∧ blockCount Metric.BTM 4 1 = 0 ∧
    blockCount Metric.BTM 1 2 = 3 ∧ blockCount Metric.BTM 2 2 = 13 ∧
    blockCount Metric.BTM 3 2 = 0 ∧ blockCount Metric.BTM 4 2 = 0 ∧
    blockCount Metric.BTM 1 3 = 3 ∧ blockCount Metric.BTM 2 3 = 12 ∧
    blockCount Metric.BTM 3 3 = 1 ∧ blockCount Metric.BTM 4 3 = 0 := by
  decide +kernel

theorem dpEnd_btm_eq (m : Nat) (a : Fin 3) (q : QF) :
    let av := fun k q' => if k ≤ m then dpAvail Metric.BTM q0F invStepQF (m - k) a q' else 0
    let fq0 := fun q' => 9 * av 0 q' + 6 * av 1 q'
    let fq1 := fun q' => 3 * av 0 q' + (12 * av 1 q' + 1 * av 2 q')
    let fq2 := fun q' => 3 * av 0 q' + 13 * av 1 q'
    dpEnd Metric.BTM q0F invStepQF (m + 1) a q =
      fq0 q + (fq1 (invStepQF a q) + (fq2 (invStepQF a (invStepQF a q)) +
        fq1 (invStepQF a (invStepQF a (invStepQF a q))))) := by
  intro av fq0 fq1 fq2
  unfold dpEnd
  simp only [sumFin, iterateN]
  have hbc := btm_blockCount_vals
  dsimp only [fq0, fq1, fq2, av]
  rw [hbc.1, hbc.2.1, hbc.2.2.1, hbc.2.2.2.1,
      hbc.2.2.2.2.1, hbc.2.2.2.2.2.1, hbc.2.2.2.2.2.2.1, hbc.2.2.2.2.2.2.2.1,
      hbc.2.2.2.2.2.2.2.2.1, hbc.2.2.2.2.2.2.2.2.2.1, hbc.2.2.2.2.2.2.2.2.2.2.1, hbc.2.2.2.2.2.2.2.2.2.2.2.1,
      hbc.2.2.2.2.2.2.2.2.2.2.2.2.1, hbc.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
      hbc.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1, hbc.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2]
  have h0 : (1 ≤ m + 1) ↔ (0 ≤ m) := by omega
  have h1 : (2 ≤ m + 1) ↔ (1 ≤ m) := by omega
  have h2 : (3 ≤ m + 1) ↔ (2 ≤ m) := by omega
  have h3 : (4 ≤ m + 1) ↔ (3 ≤ m) := by omega
  have hs0 : m + 1 - 1 = m - 0 := by omega
  have hs1 : m + 1 - 2 = m - 1 := by omega
  have hs2 : m + 1 - 3 = m - 2 := by omega
  have hs3 : m + 1 - 4 = m - 3 := by omega
  by_cases c1 : 1 ≤ m <;> by_cases c2 : 2 ≤ m <;> by_cases c3 : 3 ≤ m <;>
    simp only [h0, h1, h2, h3, hs0, hs1, hs2, hs3, c1, c2, c3, Nat.zero_le, ↓reduceIte] <;> omega

structure State where
  b1_0 : Vec30
  b1_1 : Vec30
  b1_2 : Vec30
  b2_0 : Vec30
  b2_1 : Vec30
  b2_2 : Vec30
  b3_0 : Vec30
  b3_1 : Vec30
  b3_2 : Vec30
  tot : Vec30

def initVec : Vec30 := ⟨1, """ + ", ".join("0" for _ in range(NK - 1)) + """⟩
def initState : State :=
  ⟨initVec, initVec, initVec, Vec30.zero, Vec30.zero, Vec30.zero, Vec30.zero, Vec30.zero, Vec30.zero, initVec⟩

def runLoopGen (s0 s1 s2 : Vec30 → Vec30) : Nat → Nat → State → State
  | 0, _, st => st
  | n + 1, m, st =>
    let e0 := applyAxis s0 st.b1_0 st.b2_0 st.b3_0
    let e1 := applyAxis s1 st.b1_1 st.b2_1 st.b3_1
    let e2 := applyAxis s2 st.b1_2 st.b2_2 st.b3_2
    runLoopGen s0 s1 s2 n (m + 1)
      ⟨e1.add e2, e0.add e2, e0.add e1, st.b1_0, st.b1_1, st.b1_2, st.b2_0, st.b2_1, st.b2_2,
       st.tot.add (e0.add (e1.add e2))⟩

def runLoop (n m : Nat) (st : State) : State := runLoopGen stepA0 stepA1 stepA2 n m st

structure BState where
  b1 : Nat
  b2 : Nat
  b3 : Nat
  nw : Nat

def bStep (bs : BState) : BState :=
  let q0 := 9 * bs.b1 + 6 * bs.b2
  let q1 := 3 * bs.b1 + (12 * bs.b2 + 1 * bs.b3)
  let q2 := 3 * bs.b1 + 13 * bs.b2
  let e := q0 + (q1 + (q2 + q1))
  ⟨e + e, bs.b1, bs.b2, bs.nw + (e + (e + e))⟩

def bLoop : Nat → BState → BState
  | 0, bs => bs
  | n + 1, bs => bLoop n (bStep bs)

def bSafe : Nat → BState → Bool
  | 0, _ => true
  | n + 1, bs =>
    let bs' := bStep bs
    (bs'.b1 < 2 ^ W33) && (bs'.nw < 2 ^ W33) && bSafe n bs'

theorem bSafe_34 : bSafe 34 ⟨1, 0, 0, 1⟩ = true := by decide +kernel

def StateInv (m : Nat) (st : State) (bs : BState) : Prop :=
  let av := fun k a q => if k ≤ m then dpAvail Metric.BTM q0F invStepQF (m - k) a q else 0
  st.b1_0.Represents (av 0 0) bs.b1 ∧ st.b1_1.Represents (av 0 1) bs.b1 ∧ st.b1_2.Represents (av 0 2) bs.b1 ∧
  st.b2_0.Represents (av 1 0) bs.b2 ∧ st.b2_1.Represents (av 1 1) bs.b2 ∧ st.b2_2.Represents (av 1 2) bs.b2 ∧
  st.b3_0.Represents (av 2 0) bs.b3 ∧ st.b3_1.Represents (av 2 1) bs.b3 ∧ st.b3_2.Represents (av 2 2) bs.b3 ∧
  st.tot.Represents (dpTotal Metric.BTM q0F invStepQF m) bs.nw

theorem initVec_coord (p : Fin 30) : initVec.coord p = if p.val = 0 then 1 else 0 := by
  """ + fin_cases(NK, "rfl", "p") + """

theorem initVec_rep : initVec.Represents (fun q => if q == q0F then 1 else 0) 1 := by
  have hpow : 1 < 2 ^ (729 * W33) :=
    Nat.lt_of_lt_of_le (by omega : 1 < 2 ^ 1) (Nat.pow_le_pow_right (by omega) (by decide))
  refine ⟨fun p => ?_, fun ⟨p, t⟩ => ?_⟩
  · rw [initVec_coord]; split <;> omega
  · change getSlot W33 (initVec.coord p) t.val = (if ((p, t) : QF) == q0F then 1 else 0) ∧
      (if ((p, t) : QF) == q0F then 1 else 0) ≤ 1
    rw [initVec_coord]
    by_cases hp : p.val = 0
    · rw [if_pos hp]
      have hp0 : p = 0 := Fin.ext hp
      subst hp0
      cases ht : t.val with
      | zero =>
        have ht0 : t = 0 := Fin.ext ht
        subst ht0
        exact ⟨by decide +kernel, by decide⟩
      | succ r =>
        have htne : t ≠ 0 := fun h => by rw [h] at ht; simp at ht
        have hne : ((0, t) : QF) ≠ q0F := fun h => htne (congrArg Prod.snd h)
        have hshift : 1 >>> ((r + 1) * W33) = 0 := by
          rw [Nat.shiftRight_eq_div_pow]
          apply Nat.div_eq_of_lt
          have h1 : 1 < 2 ^ 1 := by decide
          exact Nat.lt_of_lt_of_le h1 (Nat.pow_le_pow_right (by omega) (by dsimp [W33]; omega))
        rw [beq_false_of_ne hne]
        refine ⟨?_, by simp⟩
        unfold getSlot; rw [hshift]; simp
    · have hne : ((p, t) : QF) ≠ q0F := fun h => hp (by
        have h1 : p = (0 : Fin 30) := congrArg Prod.fst h
        rw [h1]; rfl)
      rw [if_neg hp, beq_false_of_ne hne]
      exact ⟨by unfold getSlot; simp, by simp⟩

theorem initState_inv : StateInv 0 initState ⟨1, 0, 0, 1⟩ := by
  have hav0 : ∀ a : Fin 3, (fun q => if 0 ≤ 0 then dpAvail Metric.BTM q0F invStepQF (0 - 0) a q else 0) =
      (fun q => if q == q0F then 1 else 0) := fun a => by
    funext q; simp only [Nat.zero_le, ↓reduceIte, Nat.sub_zero]; unfold dpAvail; rfl
  have havK : ∀ k, 0 < k → ∀ a : Fin 3,
      (fun q => if k ≤ 0 then dpAvail Metric.BTM q0F invStepQF (0 - k) a q else 0) = (fun _ => 0) := by
    intro k hk a; funext q; simp [Nat.not_le.mpr hk]
  have htot0 : dpTotal Metric.BTM q0F invStepQF 0 = (fun q => if q == q0F then 1 else 0) := by
    funext q; unfold dpTotal sumFin; simp
  unfold StateInv initState
  dsimp only
  rw [hav0 0, hav0 1, hav0 2, havK 1 (by omega) 0, havK 1 (by omega) 1, havK 1 (by omega) 2,
      havK 2 (by omega) 0, havK 2 (by omega) 1, havK 2 (by omega) 2, htot0]
  exact ⟨initVec_rep, initVec_rep, initVec_rep,
         Vec30.zero_rep, Vec30.zero_rep, Vec30.zero_rep,
         Vec30.zero_rep, Vec30.zero_rep, Vec30.zero_rep, initVec_rep⟩

theorem applyAxis_rep (m : Nat) (a : Fin 3) (step : Vec30 → Vec30)
    (hstep : ∀ {x : Vec30} {f : QF → Nat} {B : Nat}, x.Represents f B →
      (step x).Represents (fun q => f (invStepQF a q)) B)
    (eb1 eb2 eb3 : Vec30) (bs : BState)
    (h1 : eb1.Represents (fun q => if 0 ≤ m then dpAvail Metric.BTM q0F invStepQF (m - 0) a q else 0) bs.b1)
    (h2 : eb2.Represents (fun q => if 1 ≤ m then dpAvail Metric.BTM q0F invStepQF (m - 1) a q else 0) bs.b2)
    (h3 : eb3.Represents (fun q => if 2 ≤ m then dpAvail Metric.BTM q0F invStepQF (m - 2) a q else 0) bs.b3)
    (hE : (9 * bs.b1 + 6 * bs.b2) +
          ((3 * bs.b1 + (12 * bs.b2 + 1 * bs.b3)) +
          ((3 * bs.b1 + 13 * bs.b2) + (3 * bs.b1 + (12 * bs.b2 + 1 * bs.b3)))) < 2 ^ W33) :
    (applyAxis step eb1 eb2 eb3).Represents
      (dpEnd Metric.BTM q0F invStepQF (m + 1) a)
      ((9 * bs.b1 + 6 * bs.b2) +
       ((3 * bs.b1 + (12 * bs.b2 + 1 * bs.b3)) +
       ((3 * bs.b1 + 13 * bs.b2) + (3 * bs.b1 + (12 * bs.b2 + 1 * bs.b3))))) := by
  have hq0 := Vec30.add_rep (Vec30.scale_rep 9 h1 (by omega)) (Vec30.scale_rep 6 h2 (by omega)) (by omega)
  have hq1 := Vec30.add_rep (Vec30.scale_rep 3 h1 (by omega))
    (Vec30.add_rep (Vec30.scale_rep 12 h2 (by omega)) (Vec30.scale_rep 1 h3 (by omega)) (by omega)) (by omega)
  have hq2 := Vec30.add_rep (Vec30.scale_rep 3 h1 (by omega)) (Vec30.scale_rep 13 h2 (by omega)) (by omega)
  have hs1 := hstep hq1
  have hs2 := hstep (Vec30.add_rep hq2 hs1 (by omega))
  have hs3 := hstep (Vec30.add_rep hq1 hs2 (by omega))
  have htot := Vec30.add_rep hq0 hs3 hE
  exact Vec30.rep_congr htot (fun q => (dpEnd_btm_eq m a q).symm)

theorem dpTotal_succ (m : Nat) (q : QF) :
    dpTotal Metric.BTM q0F invStepQF (m + 1) q =
      dpTotal Metric.BTM q0F invStepQF m q +
        (dpEnd Metric.BTM q0F invStepQF (m + 1) 0 q +
         (dpEnd Metric.BTM q0F invStepQF (m + 1) 1 q +
          dpEnd Metric.BTM q0F invStepQF (m + 1) 2 q)) := by
  unfold dpTotal
  simp only [sumFin]
  omega

theorem runLoopGen_inv (s0 s1 s2 : Vec30 → Vec30)
    (hs0 : ∀ {x : Vec30} {f : QF → Nat} {B : Nat}, x.Represents f B → (s0 x).Represents (fun q => f (invStepQF 0 q)) B)
    (hs1 : ∀ {x : Vec30} {f : QF → Nat} {B : Nat}, x.Represents f B → (s1 x).Represents (fun q => f (invStepQF 1 q)) B)
    (hs2 : ∀ {x : Vec30} {f : QF → Nat} {B : Nat}, x.Represents f B → (s2 x).Represents (fun q => f (invStepQF 2 q)) B) :
    ∀ (n m : Nat) (st : State) (bs : BState),
    StateInv m st bs → bSafe n bs = true →
    StateInv (m + n) (runLoopGen s0 s1 s2 n (m + 1) st) (bLoop n bs) := by
  intro n
  induction n with
  | zero => intro m st bs hinv _; exact hinv
  | succ k ih =>
    intro m st bs hinv hsafe
    unfold bSafe at hsafe
    simp only [Bool.and_eq_true, decide_eq_true_eq] at hsafe
    obtain ⟨⟨hb1_lt, hnw_lt⟩, hsafe_next⟩ := hsafe
    obtain ⟨h10, h11, h12, h20, h21, h22, h30, h31, h32, htot⟩ := hinv
    let q0 := 9 * bs.b1 + 6 * bs.b2
    let q1 := 3 * bs.b1 + (12 * bs.b2 + 1 * bs.b3)
    let q2 := 3 * bs.b1 + 13 * bs.b2
    let eB := q0 + (q1 + (q2 + q1))
    have hE_lt : eB < 2 ^ W33 := by dsimp [bStep] at hb1_lt; dsimp [eB, q0, q1, q2]; omega
    have he0 := applyAxis_rep m 0 s0 hs0 st.b1_0 st.b2_0 st.b3_0 bs h10 h20 h30 hE_lt
    have he1 := applyAxis_rep m 1 s1 hs1 st.b1_1 st.b2_1 st.b3_1 bs h11 h21 h31 hE_lt
    have he2 := applyAxis_rep m 2 s2 hs2 st.b1_2 st.b2_2 st.b3_2 bs h12 h22 h32 hE_lt
    have hnb0 := Vec30.add_rep he1 he2 (by dsimp [bStep] at hb1_lt; omega)
    have hnb1 := Vec30.add_rep he0 he2 (by dsimp [bStep] at hb1_lt; omega)
    have hnb2 := Vec30.add_rep he0 he1 (by dsimp [bStep] at hb1_lt; omega)
    have hntot : (st.tot.add ((applyAxis s0 st.b1_0 st.b2_0 st.b3_0).add
        ((applyAxis s1 st.b1_1 st.b2_1 st.b3_1).add (applyAxis s2 st.b1_2 st.b2_2 st.b3_2)))).Represents
        (dpTotal Metric.BTM q0F invStepQF (m + 1)) (bStep bs).nw := by
      dsimp [bStep] at hnw_lt ⊢
      have hsum3 := Vec30.add_rep he0 (Vec30.add_rep he1 he2 (by omega)) (by omega)
      have hadd := Vec30.add_rep htot hsum3 hnw_lt
      exact Vec30.rep_congr hadd (fun q => (dpTotal_succ m q).symm)
    have hshift : ∀ (k0 : Nat) (a : Fin 3),
        (fun q => if k0 ≤ m then dpAvail Metric.BTM q0F invStepQF (m - k0) a q else 0) =
        (fun q => if k0 + 1 ≤ m + 1 then dpAvail Metric.BTM q0F invStepQF ((m + 1) - (k0 + 1)) a q else 0) := by
      intro k0 a; funext q
      have hiff : (k0 ≤ m) ↔ (k0 + 1 ≤ m + 1) := by omega
      have hsub : m - k0 = (m + 1) - (k0 + 1) := by omega
      simp only [hiff, hsub]
    have hstep_inv : StateInv (m + 1)
        ⟨(applyAxis s1 st.b1_1 st.b2_1 st.b3_1).add (applyAxis s2 st.b1_2 st.b2_2 st.b3_2),
         (applyAxis s0 st.b1_0 st.b2_0 st.b3_0).add (applyAxis s2 st.b1_2 st.b2_2 st.b3_2),
         (applyAxis s0 st.b1_0 st.b2_0 st.b3_0).add (applyAxis s1 st.b1_1 st.b2_1 st.b3_1),
         st.b1_0, st.b1_1, st.b1_2, st.b2_0, st.b2_1, st.b2_2,
         st.tot.add ((applyAxis s0 st.b1_0 st.b2_0 st.b3_0).add
           ((applyAxis s1 st.b1_1 st.b2_1 st.b3_1).add (applyAxis s2 st.b1_2 st.b2_2 st.b3_2)))⟩ (bStep bs) := by
      unfold StateInv; dsimp only
      refine ⟨?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, hntot⟩
      · exact Vec30.rep_congr hnb0 (fun q => by
          simp only [Nat.zero_le, ↓reduceIte, Nat.sub_zero]; rw [dpAvail_succ_eq]; rfl)
      · exact Vec30.rep_congr hnb1 (fun q => by
          simp only [Nat.zero_le, ↓reduceIte, Nat.sub_zero]; rw [dpAvail_succ_eq]; rfl)
      · exact Vec30.rep_congr hnb2 (fun q => by
          simp only [Nat.zero_le, ↓reduceIte, Nat.sub_zero]; rw [dpAvail_succ_eq]; rfl)
      · rwa [← hshift 0 0]
      · rwa [← hshift 0 1]
      · rwa [← hshift 0 2]
      · rwa [← hshift 1 0]
      · rwa [← hshift 1 1]
      · rwa [← hshift 1 2]
    have hrec := ih (m + 1) _ _ hstep_inv hsafe_next
    have hadd_eq : m + (k + 1) = (m + 1) + k := by omega
    rw [hadd_eq]
    have hrl : runLoopGen s0 s1 s2 (k + 1) (m + 1) st = runLoopGen s0 s1 s2 k (m + 1 + 1)
        ⟨(applyAxis s1 st.b1_1 st.b2_1 st.b3_1).add (applyAxis s2 st.b1_2 st.b2_2 st.b3_2),
         (applyAxis s0 st.b1_0 st.b2_0 st.b3_0).add (applyAxis s2 st.b1_2 st.b2_2 st.b3_2),
         (applyAxis s0 st.b1_0 st.b2_0 st.b3_0).add (applyAxis s1 st.b1_1 st.b2_1 st.b3_1),
         st.b1_0, st.b1_1, st.b1_2, st.b2_0, st.b2_1, st.b2_2,
         st.tot.add ((applyAxis s0 st.b1_0 st.b2_0 st.b3_0).add
           ((applyAxis s1 st.b1_1 st.b2_1 st.b3_1).add (applyAxis s2 st.b1_2 st.b2_2 st.b3_2)))⟩ := rfl
    have hbl : bLoop (k + 1) bs = bLoop k (bStep bs) := rfl
    rw [hrl, hbl]
    exact hrec

theorem runLoop_inv (n m : Nat) (st : State) (bs : BState)
    (hinv : StateInv m st bs) (hsafe : bSafe n bs = true) :
    StateInv (m + n) (runLoop n (m + 1) st) (bLoop n bs) :=
  runLoopGen_inv stepA0 stepA1 stepA2 (fun h => stepA_rep 0 h) (fun h => stepA_rep 1 h) (fun h => stepA_rep 2 h) n m st bs hinv hsafe

def targetValF : Nat :=
  let st := runLoop 34 1 initState
  (st.tot.""" + V[kStar] + """ >>> (0 * W33)) &&& slotMask33

theorem targetValF_eq : targetValF = """ + Wval + """ := by
  decide +kernel

theorem dpTotal_qStar_eq :
    dpTotal Metric.BTM q0F invStepQF 34 qStarF = """ + Wval + """ := by
  have hinv := runLoop_inv 34 0 initState ⟨1, 0, 0, 1⟩ initState_inv bSafe_34
  have hq := (hinv.2.2.2.2.2.2.2.2.2.2 qStarF).1
  rw [← hq, ← targetValF_eq]
  unfold targetValF getSlot qStarF Vec30.coord
  generalize runLoop 34 1 initState = st
  rw [slotMask33_eq]
  rfl

/-! ### Fiber: the 168 corner states of the class `qStarF` -/

""")
TW = json.load(open('tower_words.json'))
def wlist(w): return "[" + ", ".join(f"({x}, {y})" for x, y in w) + "]"
def wtab(name, n, ws):
    arms = " | ".join(f"{i} => {wlist(w)}" for i, w in enumerate(ws[:-1]))
    return f"def {name} (k : Fin {n}) : List (Fin 3 × Nat) :=\n  match k.val with\n  | {arms}\n  | _ => {wlist(ws[-1])}\n\n"
def ctab(name, n, cs):
    arms = " | ".join(f"{i} => {c}" for i, c in enumerate(cs[:-1]))
    return f"def {name} (k : Fin {n}) : Nat :=\n  match k.val with\n  | {arms}\n  | _ => {cs[-1]}\n\n"
P0, P1, P2 = TW['p']
K.append(wtab("T0w", 7, TW['T0']) + wtab("T1w", 6, TW['T1']) + wtab("T2w", 4, TW['T2']))
K.append(f"def baseFw : List (Fin 3 × Nat) := {wlist(TW['base'])}\n\n")
K.append(ctab("T0code", 7, TW['T0code']) + ctab("T1code", 6, TW['T1code']) + ctab("T2code", 4, TW['T2code']))
K.append(f"def baseCode : Nat := {TW['basecode']}\n\n")
K.append("""/-- The position map with base-7 code `n` (digit `c` is the image of `c`). -/
def decodeP (n : Nat) (c : Fin 7) : Fin 7 := ⟨(n / 7 ^ c.val) % 7, Nat.mod_lt _ (by omega)⟩

def T0 (k : Fin 7) : Perm := evalCornerWordL (T0w k)
def T1 (k : Fin 6) : Perm := evalCornerWordL (T1w k)
def T2 (k : Fin 4) : Perm := evalCornerWordL (T2w k)
def baseF : Perm := evalCornerWordL baseFw

theorem T0_anc (k : Fin 7) : InAnchored (T0 k) := evalCornerWordL_inAnchored _
theorem T1_anc (k : Fin 6) : InAnchored (T1 k) := evalCornerWordL_inAnchored _
theorem T2_anc (k : Fin 4) : InAnchored (T2 k) := evalCornerWordL_inAnchored _
theorem baseF_anc : InAnchored baseF := evalCornerWordL_inAnchored _

theorem T0_fast : ∀ k : Fin 7, ∀ c : Fin 7,
    (evalCornerFast (T0w k)).1 c = decodeP (T0code k) c ∧ (evalCornerFast (T0w k)).2 c = 0 := by
  decide +kernel
theorem T1_fast : ∀ k : Fin 6, ∀ c : Fin 7,
    (evalCornerFast (T1w k)).1 c = decodeP (T1code k) c ∧ (evalCornerFast (T1w k)).2 c = 0 := by
  decide +kernel
theorem T2_fast : ∀ k : Fin 4, ∀ c : Fin 7,
    (evalCornerFast (T2w k)).1 c = decodeP (T2code k) c ∧ (evalCornerFast (T2w k)).2 c = 0 := by
  decide +kernel
theorem baseF_fast : ∀ c : Fin 7,
    (evalCornerFast baseFw).1 c = decodeP baseCode c ∧ (evalCornerFast baseFw).2 c = 0 := by
  decide +kernel

theorem T0_spec (k : Fin 7) (c : Fin 7) : cPos (T0 k) c = decodeP (T0code k) c ∧ cOri (T0 k) c = 0 := by
  unfold T0; rw [(evalCornerFast_spec _).1, (evalCornerFast_spec _).2]; exact T0_fast k c
theorem T1_spec (k : Fin 6) (c : Fin 7) : cPos (T1 k) c = decodeP (T1code k) c ∧ cOri (T1 k) c = 0 := by
  unfold T1; rw [(evalCornerFast_spec _).1, (evalCornerFast_spec _).2]; exact T1_fast k c
theorem T2_spec (k : Fin 4) (c : Fin 7) : cPos (T2 k) c = decodeP (T2code k) c ∧ cOri (T2 k) c = 0 := by
  unfold T2; rw [(evalCornerFast_spec _).1, (evalCornerFast_spec _).2]; exact T2_fast k c
theorem baseF_spec (c : Fin 7) : cPos baseF c = decodeP baseCode c ∧ cOri baseF c = 0 := by
  unfold baseF; rw [(evalCornerFast_spec _).1, (evalCornerFast_spec _).2]; exact baseF_fast c

/-- Every tower element preserves the Fano plane `lineList`. -/
theorem T_lines :
    (∀ k : Fin 7, ∀ x y z : Fin 7,
      isLineF (decodeP (T0code k) x) (decodeP (T0code k) y) (decodeP (T0code k) z) = isLineF x y z) ∧
    (∀ k : Fin 6, ∀ x y z : Fin 7,
      isLineF (decodeP (T1code k) x) (decodeP (T1code k) y) (decodeP (T1code k) z) = isLineF x y z) ∧
    (∀ k : Fin 4, ∀ x y z : Fin 7,
      isLineF (decodeP (T2code k) x) (decodeP (T2code k) y) (decodeP (T2code k) z) = isLineF x y z) := by
  decide +kernel

/-- Stabiliser chain: `T1` fixes the first base point, `T2` the first two; each level is
injective on the next base point. -/
theorem T_chain :
    (∀ k : Fin 6, decodeP (T1code k) """ + str(P0) + """ = """ + str(P0) + """) ∧
    (∀ k : Fin 4, decodeP (T2code k) """ + str(P0) + """ = """ + str(P0) + """ ∧ decodeP (T2code k) """ + str(P1) + """ = """ + str(P1) + """) ∧
    (∀ a b : Fin 7, decodeP (T0code a) """ + str(P0) + """ = decodeP (T0code b) """ + str(P0) + """ → a = b) ∧
    (∀ a b : Fin 6, decodeP (T1code a) """ + str(P1) + """ = decodeP (T1code b) """ + str(P1) + """ → a = b) ∧
    (∀ a b : Fin 4, decodeP (T2code a) """ + str(P2) + """ = decodeP (T2code b) """ + str(P2) + """ → a = b) := by
  decide +kernel

theorem baseF_lines : ∀ i : Fin 35,
    isLineF (decodeP baseCode (triA i)) (decodeP baseCode (triB i)) (decodeP baseCode (triC i)) =
      cosetTab qStarF.1 i := by
  decide +kernel

theorem encodeTw_zero : encodeTw (fun _ => negMod3 0) = qStarF.2 := by decide +kernel

def idx0 (i : Fin 168) : Fin 7 := ⟨i.val % 7, Nat.mod_lt _ (by omega)⟩
def idx1 (i : Fin 168) : Fin 6 := ⟨(i.val / 7) % 6, Nat.mod_lt _ (by omega)⟩
def idx2 (i : Fin 168) : Fin 4 := ⟨i.val / 42, by omega⟩

def elemF (i : Fin 168) : Perm := (T0 (idx0 i)).comp ((T1 (idx1 i)).comp (T2 (idx2 i)))

def cornersF (i : Fin 168) : Perm := (elemF i).comp baseF

theorem elemF_anc (i : Fin 168) : InAnchored (elemF i) :=
  inAnchored_comp (T0_anc _) (inAnchored_comp (T1_anc _) (T2_anc _))

theorem cornersF_anc (i : Fin 168) : InAnchored (cornersF i) := inAnchored_comp (elemF_anc i) baseF_anc

theorem elemF_cPos (i : Fin 168) (c : Fin 7) :
    cPos (elemF i) c = decodeP (T0code (idx0 i)) (decodeP (T1code (idx1 i)) (decodeP (T2code (idx2 i)) c)) := by
  unfold elemF
  rw [cPos_comp (T0_anc _) (inAnchored_comp (T1_anc _) (T2_anc _)), cPos_comp (T1_anc _) (T2_anc _),
      (T2_spec _ c).1, (T1_spec _ _).1, (T0_spec _ _).1]

theorem elemF_cOri (i : Fin 168) (c : Fin 7) : cOri (elemF i) c = 0 := by
  unfold elemF
  rw [cOri_comp (T0_anc _) (inAnchored_comp (T1_anc _) (T2_anc _)), cOri_comp (T1_anc _) (T2_anc _),
      (T2_spec _ c).2, (T1_spec _ _).2, (T0_spec _ _).2]
  rfl

theorem elemF_lines (i : Fin 168) (x y z : Fin 7) :
    isLineF (cPos (elemF i) x) (cPos (elemF i) y) (cPos (elemF i) z) = isLineF x y z := by
  rw [elemF_cPos, elemF_cPos, elemF_cPos, T_lines.1, T_lines.2.1, T_lines.2.2]

theorem cornersF_proj (i : Fin 168) : projF (cornersF i) = qStarF := by
  have hpos : ∀ c, cPos (cornersF i) c = cPos (elemF i) (decodeP baseCode c) := fun c => by
    unfold cornersF; rw [cPos_comp (elemF_anc i) baseF_anc, (baseF_spec c).1]
  have hori : ∀ c, cOri (cornersF i) c = 0 := fun c => by
    unfold cornersF; rw [cOri_comp (elemF_anc i) baseF_anc, elemF_cOri, (baseF_spec c).2]; rfl
  have hk : fanoIdx (cPos (cornersF i)) = qStarF.1 := fanoIdx_spec (fun j => by
    unfold lineSet; rw [hpos, hpos, hpos, elemF_lines]; exact baseF_lines j)
  have ht : encodeTw (fun c => negMod3 (cOri (cornersF i) c)) = qStarF.2 :=
    (encodeTw_ext (fun c => congrArg negMod3 (hori c))).trans encodeTw_zero
  unfold projF proj5103
  exact Prod.ext hk ht

theorem decodeP_inj_of_anc {p : Perm} (hp : InAnchored p) {n : Nat} (h : ∀ c, cPos p c = decodeP n c)
    (x y : Fin 7) (hxy : decodeP n x = decodeP n y) : x = y :=
  (anchored_corner_cyclic hp).2.1 x y (by rw [h, h]; exact hxy)

theorem cornersF_dist (i j : Fin 168)
    (heq : ∀ u : Place, isCornerPlace u = true → (cornersF i).apply u = (cornersF j).apply u) :
    i = j := by
  have hcor : ∀ c : Fin 7, cPos (cornersF i) c = cPos (cornersF j) c := fun c => by
    unfold cPos cornerPlace0; rw [heq _ (cornerSticker_isCorner c 0)]
  have hh : ∀ c : Fin 7, cPos (elemF i) c = cPos (elemF j) c := by
    intro c
    obtain ⟨x, hx⟩ := (anchored_corner_cyclic baseF_anc).2.2.1 c
    have h1 := hcor x
    unfold cornersF at h1
    rw [cPos_comp (elemF_anc i) baseF_anc, cPos_comp (elemF_anc j) baseF_anc, hx] at h1
    exact h1
  have hc := T_chain
  have inj0 : ∀ (k : Fin 7) (x y : Fin 7), decodeP (T0code k) x = decodeP (T0code k) y → x = y :=
    fun k => decodeP_inj_of_anc (T0_anc k) (fun c => (T0_spec k c).1)
  have inj1 : ∀ (k : Fin 6) (x y : Fin 7), decodeP (T1code k) x = decodeP (T1code k) y → x = y :=
    fun k => decodeP_inj_of_anc (T1_anc k) (fun c => (T1_spec k c).1)
  have h0 := hh """ + str(P0) + """
  rw [elemF_cPos, elemF_cPos, (hc.2.1 _).1, (hc.2.1 _).1, hc.1, hc.1] at h0
  have e0 : idx0 i = idx0 j := hc.2.2.1 _ _ h0
  have h1 := hh """ + str(P1) + """
  rw [elemF_cPos, elemF_cPos, (hc.2.1 _).2, (hc.2.1 _).2, e0] at h1
  have e1 : idx1 i = idx1 j := hc.2.2.2.1 _ _ (inj0 _ _ _ h1)
  have h2 := hh """ + str(P2) + """
  rw [elemF_cPos, elemF_cPos, e0, e1] at h2
  have e2 : idx2 i = idx2 j := hc.2.2.2.2 _ _ (inj1 _ _ _ (inj0 _ _ _ h2))
  have v0 := congrArg Fin.val e0
  have v1 := congrArg Fin.val e1
  have v2 := congrArg Fin.val e2
  dsimp only [idx0, idx1, idx2] at v0 v1 v2
  exact Fin.ext (by omega)

""")
K.append("""/-! ### Final kernel-verified theorem: supercube `G_BTM(4) ≥ 35` -/

theorem superbtm35_ineq :
    """ + Wval + """ < 168 * (2 * (fact 24 / 2) * (fact 24 / 2)) := by
  decide +kernel

end Rubik4x4.KernelSuperBTM35

namespace Rubik4x4

open KernelSuperBTM35

/-- **Kernel-verified lower bound for the supercube**: there is a reachable position of the 4×4×4 cube
with all stickers distinguishable (labelled centres) that cannot be solved in `≤ 34` block turns. -/
theorem lower_bound_supercube_BTM_35 :
    ∃ s : LState, ReachableL s ∧ ¬ SolvableInL Metric.BTM 34 s := by
  obtain ⟨rank0, hrank0_inj⟩ := exists_rank_dpTotal Metric.BTM q0F stepQF invStepQF
    projF invStepQF_left projF_id projF_step 34 qStarF
  let W := """ + Wval + """
  have hWeq : dpTotal Metric.BTM q0F invStepQF 34 qStarF = W := dpTotal_qStar_eq
  let rank : ∀ (cw : CanWord), IsCanonical cw = true → wordCost Metric.BTM cw ≤ 34 →
      (∃ i : Fin 168, ∀ u : Place, isCornerPlace u = true → (evalCanWord cw).apply u = (cornersF i).apply u) →
      Fin W := fun cw hcan hcost hex =>
    have hq : projF (evalCanWord cw) = qStarF := by
      obtain ⟨i, hi⟩ := hex
      rw [projF_eq_of_corner_eq hi, cornersF_proj i]
    let r := rank0 cw hcan hcost hq
    ⟨r.val, hWeq ▸ r.isLt⟩
  refine lower_bound_anchored_L Metric.BTM 34 W 168 cornersF cornersF_anc cornersF_dist rank ?_ superbtm35_ineq
  intro cw1 h1 hc1 hi1 cw2 h2 hc2 hi2 heq
  have hval : (rank cw1 h1 hc1 hi1).val = (rank cw2 h2 hc2 hi2).val := congrArg Fin.val heq
  dsimp only [rank] at hval
  exact hrank0_inj _ _ _ _ _ _ _ _ (Fin.ext hval)

end Rubik4x4
""")
open(f"{DST}/Rubik4x4/KernelSuperBTM35.lean", "w").write("".join(K))
print("ok", kStar, Wval)
