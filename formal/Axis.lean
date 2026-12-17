import Blocks

namespace Blocks

def neg (y : Nat) := pack (4 - dig y 0) (4 - dig y 1) (4 - dig y 2)

set_option maxHeartbeats 4000000 in
theorem descent (m : Metric) {x : Nat} (h : x < 64) (hn : x ≠ 0) :
    ∃ u y : Nat, u < 64 ∧ y ∈ moves m ∧ add u y = x ∧ cost m u + 1 = cost m x := by
  have check : (List.range 64).all (fun t =>
      t == 0 || (moves m).any (fun y =>
        let u := add t (neg y)
        decide (u < 64 ∧ add u y = t ∧ cost m u + 1 = cost m t))) = true := by
    cases m <;> decide
  have c := List.all_eq_true.mp check x (List.mem_range.mpr h)
  simp only [Bool.or_eq_true, beq_iff_eq, hn, false_or, List.any_eq_true,
    decide_eq_true_eq] at c
  obtain ⟨y,hy,hu,he,hc⟩ := c
  exact ⟨add x (neg y),y,hu,hy,he,hc⟩

-- Single-axis metric with code 0 as the origin.
def run : List Nat → Nat
  | [] => 0
  | y::w => add (run w) y

theorem lower (m : Metric) (w : List Nat) (h : ∀ y ∈ w, y ∈ moves m) :
    run w < 64 ∧ cost m (run w) ≤ w.length := by
  induction w with
  | nil => exact ⟨by decide, by simp [run,cost_zero]⟩
  | cons y w ih =>
    obtain ⟨hr,hc⟩ := ih (fun t ht => h t (List.mem_cons_of_mem _ ht))
    obtain ⟨hu,hk⟩ := cost_step m hr (h y (by simp))
    exact ⟨hu, Nat.le_trans hk (Nat.succ_le_succ hc)⟩

theorem realizes (m : Metric) (x : Nat) (h : x < 64) :
    ∃ w : List Nat, (∀ y ∈ w, y ∈ moves m) ∧ run w = x ∧ w.length = cost m x := by
  generalize he : cost m x = k
  induction k using Nat.strongRecOn generalizing x with
  | ind k ih =>
    by_cases hz : x = 0
    · subst x
      rw [cost_zero] at he
      exact ⟨[], by simp, rfl, he⟩
    obtain ⟨u,y,hu,hy,ha,hc⟩ := descent m h hz
    obtain ⟨w,hw,hr,hl⟩ := ih (cost m u) (by omega) u hu rfl
    refine ⟨y::w, ?_, by rw [run,hr,ha], by rw [List.length_cons,hl,hc,he]⟩
    intro t ht
    rcases List.mem_cons.mp ht with rfl | ht
    · exact hy
    · exact hw t ht

end Blocks

namespace Blocks

-- Project explicit contiguous layer intervals to their residue code.
-- Physical coordinates 0..3 run from negative to positive.
def allowed (m : Metric) (l h : Nat) : Bool :=
  l ≤ h && !(l == 0 && h == 3) &&
  match m with
  | .sstm => l == h
  | .obtm => (l == 0 && h ≤ 1) || (h == 3 && 2 ≤ l)
  | .btm => true

def interval (l h t : Nat) : Nat :=
  let exp := fun i => if l ≤ i ∧ i ≤ h then t else 0
  let delta := fun i => exp i + 4 - exp 0
  pack (delta 3) (delta 2) (delta 1)

def projected (m : Metric) : List Nat :=
  (List.range 4).bind fun l =>
    (List.range 4).bind fun h =>
      if allowed m l h then [1,2,3].map (interval l h) else []

theorem projected_iff (m : Metric) (x : Nat) :
    x ∈ projected m ↔ x ∈ moves m := by
  have hl : (projected m).all (fun t => decide (t ∈ moves m)) = true := by
    cases m <;> decide
  have hr : (moves m).all (fun t => decide (t ∈ projected m)) = true := by
    cases m <;> decide
  exact ⟨fun h => of_decide_eq_true (List.all_eq_true.mp hl x h),
         fun h => of_decide_eq_true (List.all_eq_true.mp hr x h)⟩

end Blocks

#print axioms Blocks.projected_iff
#print axioms Blocks.lower
#print axioms Blocks.realizes
