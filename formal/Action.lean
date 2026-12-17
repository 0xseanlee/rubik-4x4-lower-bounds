import Bound

namespace Blocks

-- The frame in this model is chosen by fixing a single corner.
-- Only single-axis identities and single-move coverage are required.
structure Action {C : Type} (m : Metric) (P : Projection C) (X : Type) where
  solved : X
  edge : X → X → Prop
  act : Axis → Nat → X → X
  project : X → C
  root : project solved = P.start
  generated : ∀ s t, edge s t → ∃ (a : Axis) (y : Nat), y ∈ moves m ∧ act a y s = t
  zero : ∀ a s, act a 0 s = s
  sum : ∀ a x y s, x < 64 → y ∈ moves m →
    act a (add x y) s = act a y (act a x s)
  corner : ∀ a x s, x < 64 → project (act a x s) = P.turn a (power x) (project s)

namespace Action
variable {C X : Type} {m : Metric} {P : Projection C} (A : Action m P X)

def eval : Word → X
  | [] => A.solved
  | (a,x)::w => A.act a x (eval w)

theorem act_push (w : Word) (hw : legal w) (a : Axis) {y : Nat} (hy : y ∈ moves m) :
    A.eval (push w a y) = A.act a y (A.eval w) := by
  have h0 : ∀ s, A.act a (add 0 y) s = A.act a y s := by
    intro s
    rw [A.sum a 0 y s (by decide) hy, A.zero]
  cases w with
  | nil => exact h0 _
  | cons ax w =>
    obtain ⟨b,x⟩ := ax
    by_cases hab : a = b
    · subst b
      have hs := A.sum a x y (A.eval w) hw.2.1 hy
      by_cases hz : add x y = 0
      · rw [hz,A.zero] at hs
        simp only [push,ite_true,if_pos hz]; exact hs
      · simp only [push,ite_true,if_neg hz]; exact hs
    · simp only [push,if_neg hab]; exact h0 _

theorem compatible (w : Word) (hw : legal w) :
    A.project (A.eval w) = endpoint P w := by
  induction w with
  | nil => exact A.root
  | cons ax w ih =>
    obtain ⟨a,x⟩ := ax
    rw [eval,endpoint,A.corner a x _ hw.2.1,ih hw.2.2.2]

def model : Model m P X where
  edge := A.edge
  eval := A.eval
  project := A.project
  lift := by
    intro w x hw he
    obtain ⟨a,y,hy,ha⟩ := A.generated _ _ he
    exact ⟨a,y,hy,(A.act_push w hw a hy).trans ha⟩
  compatible := A.compatible

theorem exceeds [DecidableEq C] (d : Nat) (z : C) (xs : List X) (hs : xs.Nodup)
    (hz : ∀ x ∈ xs, A.project x = z) (hlt : ball P m d none z < xs.length) :
    ∃ x ∈ xs, ¬ Within A.model d x :=
  obstruction A.model d z xs hs hz hlt

end Action
end Blocks

#print axioms Blocks.Action.exceeds
