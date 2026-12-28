import Rubik4x4.SuperOps0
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

def stepA0 (x : Vec30) : Vec30 :=
  ⟨twStepS0 x.v10, twStepS0 x.v8, twStepS0 x.v16, twStepS0 x.v14, twStepS0 x.v22, twStepS0 x.v20, twStepS0 x.v4, twStepS0 x.v2, twStepS0 x.v17, twStepS0 x.v12, twStepS0 x.v23, twStepS0 x.v18, twStepS0 x.v5, twStepS0 x.v0, twStepS0 x.v11, twStepS0 x.v6, twStepS0 x.v21, twStepS0 x.v19, twStepS0 x.v3, twStepS0 x.v1, twStepS0 x.v9, twStepS0 x.v7, twStepS0 x.v15, twStepS0 x.v13, twStepS0 x.v26, twStepS0 x.v28, twStepS0 x.v24, twStepS0 x.v29, twStepS0 x.v25, twStepS0 x.v27⟩

theorem stepA0_coord (x : Vec30) (k : Fin 30) :
    (stepA0 x).coord k = twStepS0 (x.coord (fanoStepInv 0 k)) := by
  match k with | ⟨0, _⟩ | ⟨1, _⟩ | ⟨2, _⟩ | ⟨3, _⟩ | ⟨4, _⟩ | ⟨5, _⟩ | ⟨6, _⟩ | ⟨7, _⟩ | ⟨8, _⟩ | ⟨9, _⟩ | ⟨10, _⟩ | ⟨11, _⟩ | ⟨12, _⟩ | ⟨13, _⟩ | ⟨14, _⟩ | ⟨15, _⟩ | ⟨16, _⟩ | ⟨17, _⟩ | ⟨18, _⟩ | ⟨19, _⟩ | ⟨20, _⟩ | ⟨21, _⟩ | ⟨22, _⟩ | ⟨23, _⟩ | ⟨24, _⟩ | ⟨25, _⟩ | ⟨26, _⟩ | ⟨27, _⟩ | ⟨28, _⟩ | ⟨29, _⟩ => rfl | ⟨_ + 30, h⟩ => exact absurd h (by omega)

def stepA1 (x : Vec30) : Vec30 :=
  ⟨twStepS1 x.v10, twStepS1 x.v16, twStepS1 x.v28, twStepS1 x.v13, twStepS1 x.v25, twStepS1 x.v7, twStepS1 x.v20, twStepS1 x.v22, twStepS1 x.v21, twStepS1 x.v19, twStepS1 x.v23, twStepS1 x.v18, twStepS1 x.v29, twStepS1 x.v3, twStepS1 x.v11, twStepS1 x.v5, twStepS1 x.v9, twStepS1 x.v27, twStepS1 x.v24, twStepS1 x.v1, twStepS1 x.v17, twStepS1 x.v4, twStepS1 x.v15, twStepS1 x.v26, twStepS1 x.v14, twStepS1 x.v8, twStepS1 x.v0, twStepS1 x.v6, twStepS1 x.v2, twStepS1 x.v12⟩

theorem stepA1_coord (x : Vec30) (k : Fin 30) :
    (stepA1 x).coord k = twStepS1 (x.coord (fanoStepInv 1 k)) := by
  match k with | ⟨0, _⟩ | ⟨1, _⟩ | ⟨2, _⟩ | ⟨3, _⟩ | ⟨4, _⟩ | ⟨5, _⟩ | ⟨6, _⟩ | ⟨7, _⟩ | ⟨8, _⟩ | ⟨9, _⟩ | ⟨10, _⟩ | ⟨11, _⟩ | ⟨12, _⟩ | ⟨13, _⟩ | ⟨14, _⟩ | ⟨15, _⟩ | ⟨16, _⟩ | ⟨17, _⟩ | ⟨18, _⟩ | ⟨19, _⟩ | ⟨20, _⟩ | ⟨21, _⟩ | ⟨22, _⟩ | ⟨23, _⟩ | ⟨24, _⟩ | ⟨25, _⟩ | ⟨26, _⟩ | ⟨27, _⟩ | ⟨28, _⟩ | ⟨29, _⟩ => rfl | ⟨_ + 30, h⟩ => exact absurd h (by omega)

def stepA2 (x : Vec30) : Vec30 :=
  ⟨twStepS2 x.v10, twStepS2 x.v8, twStepS2 x.v11, twStepS2 x.v6, twStepS2 x.v9, twStepS2 x.v7, twStepS2 x.v16, twStepS2 x.v22, twStepS2 x.v17, twStepS2 x.v24, twStepS2 x.v23, twStepS2 x.v25, twStepS2 x.v5, twStepS2 x.v19, twStepS2 x.v4, twStepS2 x.v26, twStepS2 x.v18, twStepS2 x.v27, twStepS2 x.v3, twStepS2 x.v13, twStepS2 x.v2, twStepS2 x.v28, twStepS2 x.v12, twStepS2 x.v29, twStepS2 x.v14, twStepS2 x.v20, twStepS2 x.v15, twStepS2 x.v1, twStepS2 x.v21, twStepS2 x.v0⟩

theorem stepA2_coord (x : Vec30) (k : Fin 30) :
    (stepA2 x).coord k = twStepS2 (x.coord (fanoStepInv 2 k)) := by
  match k with | ⟨0, _⟩ | ⟨1, _⟩ | ⟨2, _⟩ | ⟨3, _⟩ | ⟨4, _⟩ | ⟨5, _⟩ | ⟨6, _⟩ | ⟨7, _⟩ | ⟨8, _⟩ | ⟨9, _⟩ | ⟨10, _⟩ | ⟨11, _⟩ | ⟨12, _⟩ | ⟨13, _⟩ | ⟨14, _⟩ | ⟨15, _⟩ | ⟨16, _⟩ | ⟨17, _⟩ | ⟨18, _⟩ | ⟨19, _⟩ | ⟨20, _⟩ | ⟨21, _⟩ | ⟨22, _⟩ | ⟨23, _⟩ | ⟨24, _⟩ | ⟨25, _⟩ | ⟨26, _⟩ | ⟨27, _⟩ | ⟨28, _⟩ | ⟨29, _⟩ => rfl | ⟨_ + 30, h⟩ => exact absurd h (by omega)

def stepA (a : Fin 3) : Vec30 → Vec30 :=
  match a with | ⟨0, _⟩ => stepA0 | ⟨1, _⟩ => stepA1 | ⟨2, _⟩ => stepA2

theorem stepA_rep (a : Fin 3) {x : Vec30} {f : QF → Nat} {B : Nat}
    (hx : x.Represents f B) :
    (stepA a x).Represents (fun q => f (invStepQF a q)) B := by
  match a with
  | ⟨0, _⟩ =>
    refine ⟨fun p => ?_, fun ⟨p, t⟩ => ?_⟩
    · rw [show stepA ⟨0, _⟩ x = stepA0 x from rfl, stepA0_coord]; exact (twStepS0_sound _).1
    · change getSlot W33 ((stepA0 x).coord p) t.val = f (invStepQF 0 (p, t)) ∧ _
      rw [stepA0_coord, (twStepS0_sound _).2 t]
      exact hx.2 (invStepQF 0 (p, t))
  | ⟨1, _⟩ =>
    refine ⟨fun p => ?_, fun ⟨p, t⟩ => ?_⟩
    · rw [show stepA ⟨1, _⟩ x = stepA1 x from rfl, stepA1_coord]; exact (twStepS1_sound _).1
    · change getSlot W33 ((stepA1 x).coord p) t.val = f (invStepQF 1 (p, t)) ∧ _
      rw [stepA1_coord, (twStepS1_sound _).2 t]
      exact hx.2 (invStepQF 1 (p, t))
  | ⟨2, _⟩ =>
    refine ⟨fun p => ?_, fun ⟨p, t⟩ => ?_⟩
    · rw [show stepA ⟨2, _⟩ x = stepA2 x from rfl, stepA2_coord]; exact (twStepS2_sound _).1
    · change getSlot W33 ((stepA2 x).coord p) t.val = f (invStepQF 2 (p, t)) ∧ _
      rw [stepA2_coord, (twStepS2_sound _).2 t]
      exact hx.2 (invStepQF 2 (p, t))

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

def initVec : Vec30 := ⟨1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0⟩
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
  match p with | ⟨0, _⟩ | ⟨1, _⟩ | ⟨2, _⟩ | ⟨3, _⟩ | ⟨4, _⟩ | ⟨5, _⟩ | ⟨6, _⟩ | ⟨7, _⟩ | ⟨8, _⟩ | ⟨9, _⟩ | ⟨10, _⟩ | ⟨11, _⟩ | ⟨12, _⟩ | ⟨13, _⟩ | ⟨14, _⟩ | ⟨15, _⟩ | ⟨16, _⟩ | ⟨17, _⟩ | ⟨18, _⟩ | ⟨19, _⟩ | ⟨20, _⟩ | ⟨21, _⟩ | ⟨22, _⟩ | ⟨23, _⟩ | ⟨24, _⟩ | ⟨25, _⟩ | ⟨26, _⟩ | ⟨27, _⟩ | ⟨28, _⟩ | ⟨29, _⟩ => rfl | ⟨_ + 30, h⟩ => exact absurd h (by omega)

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
  (st.tot.v28 >>> (0 * W33)) &&& slotMask33

theorem targetValF_eq : targetValF = 26823674900014164399100605000254188194288288581696 := by
  decide +kernel

theorem dpTotal_qStar_eq :
    dpTotal Metric.BTM q0F invStepQF 34 qStarF = 26823674900014164399100605000254188194288288581696 := by
  have hinv := runLoop_inv 34 0 initState ⟨1, 0, 0, 1⟩ initState_inv bSafe_34
  have hq := (hinv.2.2.2.2.2.2.2.2.2.2 qStarF).1
  rw [← hq, ← targetValF_eq]
  unfold targetValF getSlot qStarF Vec30.coord
  generalize runLoop 34 1 initState = st
  rw [slotMask33_eq]
  rfl

/-! ### Fiber: the 168 corner states of the class `qStarF` -/

def T0w (k : Fin 7) : List (Fin 3 × Nat) :=
  match k.val with
  | 0 => [] | 1 => [(1, 2), (2, 2)] | 2 => [(0, 1), (2, 2), (0, 1), (2, 2)] | 3 => [(0, 2), (2, 2)] | 4 => [(0, 1), (2, 2), (0, 3)] | 5 => [(2, 2), (0, 3), (2, 2), (0, 3)]
  | _ => [(2, 2), (1, 2)]

def T1w (k : Fin 6) : List (Fin 3 × Nat) :=
  match k.val with
  | 0 => [] | 1 => [(1, 2), (0, 3), (1, 2), (0, 3)] | 2 => [(0, 2), (1, 2)] | 3 => [(0, 1), (1, 2), (0, 3)] | 4 => [(0, 2), (1, 2), (0, 1), (1, 2), (0, 3)]
  | _ => [(1, 2), (0, 2)]

def T2w (k : Fin 4) : List (Fin 3 × Nat) :=
  match k.val with
  | 0 => [] | 1 => [(0, 2), (2, 2), (0, 1), (2, 2), (0, 3), (2, 2), (0, 2)] | 2 => [(2, 1), (1, 2), (2, 1), (1, 2), (2, 2), (0, 2), (2, 1), (1, 2), (2, 3)]
  | _ => [(1, 2), (0, 3), (1, 2), (0, 1), (1, 2)]

def baseFw : List (Fin 3 × Nat) := [(1, 3), (2, 2), (1, 1), (0, 2), (1, 2), (2, 2), (1, 1), (2, 2), (1, 1)]

def T0code (k : Fin 7) : Nat :=
  match k.val with
  | 0 => 800667 | 1 => 46887 | 2 => 480111 | 3 => 74343 | 4 => 790773 | 5 => 402351
  | _ => 190959

def T1code (k : Fin 6) : Nat :=
  match k.val with
  | 0 => 800667 | 1 => 670383 | 2 => 165543 | 3 => 323085 | 4 => 513555
  | _ => 425607

def T2code (k : Fin 4) : Nat :=
  match k.val with
  | 0 => 800667 | 1 => 699531 | 2 => 398475
  | _ => 297339

def baseCode : Nat := 444045

/-- The position map with base-7 code `n` (digit `c` is the image of `c`). -/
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
    (∀ k : Fin 6, decodeP (T1code k) 0 = 0) ∧
    (∀ k : Fin 4, decodeP (T2code k) 0 = 0 ∧ decodeP (T2code k) 1 = 1) ∧
    (∀ a b : Fin 7, decodeP (T0code a) 0 = decodeP (T0code b) 0 → a = b) ∧
    (∀ a b : Fin 6, decodeP (T1code a) 1 = decodeP (T1code b) 1 → a = b) ∧
    (∀ a b : Fin 4, decodeP (T2code a) 2 = decodeP (T2code b) 2 → a = b) := by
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
  have h0 := hh 0
  rw [elemF_cPos, elemF_cPos, (hc.2.1 _).1, (hc.2.1 _).1, hc.1, hc.1] at h0
  have e0 : idx0 i = idx0 j := hc.2.2.1 _ _ h0
  have h1 := hh 1
  rw [elemF_cPos, elemF_cPos, (hc.2.1 _).2, (hc.2.1 _).2, e0] at h1
  have e1 : idx1 i = idx1 j := hc.2.2.2.1 _ _ (inj0 _ _ _ h1)
  have h2 := hh 2
  rw [elemF_cPos, elemF_cPos, e0, e1] at h2
  have e2 : idx2 i = idx2 j := hc.2.2.2.2 _ _ (inj1 _ _ _ (inj0 _ _ _ h2))
  have v0 := congrArg Fin.val e0
  have v1 := congrArg Fin.val e1
  have v2 := congrArg Fin.val e2
  dsimp only [idx0, idx1, idx2] at v0 v1 v2
  exact Fin.ext (by omega)

/-! ### Final kernel-verified theorem: supercube `G_BTM(4) ≥ 35` -/

theorem superbtm35_ineq :
    26823674900014164399100605000254188194288288581696 < 168 * (2 * (fact 24 / 2) * (fact 24 / 2)) := by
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
  let W := 26823674900014164399100605000254188194288288581696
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
