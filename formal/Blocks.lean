import Std

/-! A cover for the 4×4×4 cube modulo rotations.
    Only the connection to the physical puzzle and its population are hypotheses.
    No native evaluation is used in proofs. -/
namespace Blocks

inductive Metric where | sstm | obtm | btm

-- A code 0..63 stores the three layer exponents relative to the fourth,
-- least significant digit first, in the positive sense about a common axis.
def dig (x i : Nat) := x / (4 ^ i) % 4
def pack (a b c : Nat) := a % 4 + 4 * (b % 4) + 16 * (c % 4)
def add (x y : Nat) := pack (dig x 0 + dig y 0) (dig x 1 + dig y 1) (dig x 2 + dig y 2)

def moves (m : Metric) : List Nat :=
  -- outer layers, then either each inner layer or the two-layer prefix
  [1,2,3,21,42,63] ++ match m with
    | .sstm => [4,8,12,16,32,48]
    | .obtm => [5,10,15]
    | .btm => [4,8,12,16,32,48,5,10,15,20,40,60]

def mismatch (a b : Nat) := if a = b then 0 else 1

def cost (m : Metric) (x : Nat) : Nat :=
  let a := dig x 0
  let b := dig x 1
  let c := dig x 2
  match m with
  | .sstm =>
    let wt := fun t => mismatch a t + mismatch b t + mismatch c t + mismatch 0 t
    min (min (wt 0) (wt 1)) (min (wt 2) (wt 3))
  | .obtm => mismatch a b + mismatch b c + mismatch c 0
  | .btm =>
    -- Cyclic first differences. A contiguous interval turn modifies two
    -- differences by opposite amounts. The cost formula is checked below.
    let n := mismatch a b + mismatch b c + mismatch c 0 + mismatch 0 a
    if n = 0 then 0 else if n ≤ 2 then 1 else if n = 3 then 2 else
      if a = c ∨ (a + c) % 4 = b ∨ b = 0 then 2 else 3

def codes (m : Metric) (k : Nat) := (List.range 64).filter (fun x => cost m x == k)

theorem block_census (m : Metric) :
    ((codes m 1).length, (codes m 2).length, (codes m 3).length) =
    match m with | .sstm => (12,45,6) | .obtm => (9,27,27) | .btm => (18,43,2) := by
  cases m <;> decide

-- Corner-puzzle exponent. The fourth (negative outer) layer is fixed.
def power (x : Nat) := dig x 0
def fiber (m : Metric) (k r : Nat) :=
  (codes m k).filter (fun x => power x == r)

def rows (m : Metric) := (List.range 4).map fun r =>
    ((fiber m 1 r).length, (fiber m 2 r).length, (fiber m 3 r).length)

theorem corner_census (m : Metric) : rows m = match m with
    | .sstm => [(6,9,0),(2,12,2),(2,12,2),(2,12,2)]
    | .obtm => [(0,9,6),(3,6,7),(3,6,7),(3,6,7)]
    | .btm => [(9,6,0),(3,12,1),(3,13,0),(3,12,1)] := by
  cases m <;> decide

theorem cost_zero (m : Metric) : cost m 0 = 0 := by cases m <;> decide

theorem cost_range (m : Metric) (x : Nat) (h : x < 64) :
    x = 0 ∨ (1 ≤ cost m x ∧ cost m x ≤ 3) := by
  have check : (List.range 64).all (fun t =>
      decide (t = 0 ∨ (1 ≤ cost m t ∧ cost m t ≤ 3))) = true := by cases m <;> decide
  exact of_decide_eq_true (List.all_eq_true.mp check x (List.mem_range.mpr h))

set_option maxHeartbeats 4000000 in
theorem cost_step (m : Metric) {x y : Nat} (h : x < 64) (g : y ∈ moves m) :
    add x y < 64 ∧ cost m (add x y) ≤ cost m x + 1 := by
  have check : (List.range 64).all (fun t => (moves m).all (fun u =>
      decide (add t u < 64 ∧ cost m (add t u) ≤ cost m t + 1))) = true := by
    cases m <;> decide
  exact of_decide_eq_true (List.all_eq_true.mp
    (List.all_eq_true.mp check x (List.mem_range.mpr h)) y g)

abbrev Axis := Fin 3
abbrev Word := List (Axis × Nat)
def axes (p : Option Axis) := ([0,1,2] : List Axis).filter (fun a => some a != p)
theorem axes_count (p : Option Axis) :
    (axes p).length = if p = none then 3 else 2 := by
  cases p with
  | none => decide
  | some a =>
    change Fin 3 at a
    have : a = 0 ∨ a = 1 ∨ a = 2 := by omega
    rcases this with rfl | rfl | rfl <;> decide

def front (p : Option Axis) (w : Word) : Prop :=
  match w with | [] => True | (a,_)::_ => some a ≠ p

def legal : Word → Prop
  | [] => True
  | (a,x)::w => x ≠ 0 ∧ x < 64 ∧ front (some a) w ∧ legal w

def weight (m : Metric) : Word → Nat
  | [] => 0
  | (_,x)::w => cost m x + weight m w

def push (w : Word) (a : Axis) (y : Nat) : Word :=
  match w with
  | [] => [(a,add 0 y)]
  | (b,x)::v =>
    if a = b then
      if add x y = 0 then v else (a,add x y)::v
    else (a,add 0 y)::w

theorem push_sound (m : Metric) {w : Word} (h : legal w) (a : Axis)
    {y : Nat} (g : y ∈ moves m) :
    legal (push w a y) ∧ weight m (push w a y) ≤ weight m w + 1 := by
  have hz : add 0 y ≠ 0 := by
    have c : (moves m).all (fun u => add 0 u != 0) = true := by cases m <;> decide
    simpa using List.all_eq_true.mp c y g
  obtain ⟨hy, hy'⟩ := cost_step m (x := 0) (by decide) g
  rw [cost_zero] at hy'
  cases w with
  | nil => exact ⟨⟨hz, hy, trivial, trivial⟩, by simp [push, weight, hy']⟩
  | cons s v =>
    obtain ⟨b,x⟩ := s
    by_cases hab : a = b
    · subst b
      obtain ⟨_, hx, hf, hv⟩ := h
      obtain ⟨hu, hu'⟩ := cost_step m hx g
      by_cases hu0 : add x y = 0
      · simp only [push, ite_true, if_pos hu0, weight]
        exact ⟨hv, by omega⟩
      · simp only [push, ite_true, if_neg hu0, weight]
        exact ⟨⟨hu0, hu, hf, hv⟩, by omega⟩
    · simp only [push, if_neg hab, weight]
      exact ⟨⟨hz, hy, by simp [front, Ne.symm hab], h⟩, by omega⟩

end Blocks

#print axioms Blocks.corner_census
#print axioms Blocks.cost_step
