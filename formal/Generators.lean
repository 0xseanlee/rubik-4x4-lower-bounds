import Quarter
/-! Three short anchored words. The list is in playing order. -/
namespace Blocks.Quarter
open Geometry

def traceWord : Word → Point → Point
  | [], p => p
  | (a,x)::w, p => pull a x (traceWord w p)

def run (s : State) (w : Word) : State := fun p => s (traceWord w p)

def validSteps (w : Word) := w.all fun ax => decide (ax.2 ∈ gen)

theorem path_run {s : State} {n : Nat} (h : Path n s)
    (w : Word) (hw : validSteps w = true) : Path (n+w.length) (run s w) := by
  induction w generalizing s n with
  | nil => exact h
  | cons e w ih =>
    obtain ⟨a,x⟩ := e
    simp only [validSteps,List.all_cons,Bool.and_eq_true,decide_eq_true_eq] at hw
    have hh := ih (Path.next h a hw.1) hw.2
    rw [List.length_cons,← Nat.add_assoc,Nat.add_right_comm n]
    exact hh

def center : Word :=
  [(0,4),(1,1),(0,16),(1,3),(0,12),(1,1),(0,48),(1,3)]
def wing : Word :=
  [(0,4),(0,1),(1,1),(0,3),(1,3),(0,12),(1,1),(0,1),(1,3),(0,3)]
def witness : Word :=
  [(0,1),(0,1),(2,1),(1,3),(2,1),(0,1),(0,1),
   (1,3),(2,1),(0,3),(2,3),(0,3),(1,1)]

theorem allowed : validSteps center ∧ validSteps wing ∧ validSteps witness := by decide

def tri (a b c p : Point) :=
  if p = a then b else if p = b then c else if p = c then a else p

def tc := tri (2,2,0) (3,5,2) (3,2,0)
def tw (p : Point) :=
  tri (3,5,1) (5,4,2) (3,4,5) (tri (3,4,0) (4,5,2) (3,5,4) p)

set_option maxHeartbeats 18000000 in
theorem seeds :
    ∀ x y z : D, color (x,y,z) ≠ 6 →
      traceWord center (x,y,z) = tc (x,y,z) ∧ traceWord wing (x,y,z) = tw (x,y,z) := by
  decide

set_option maxHeartbeats 18000000 in
theorem witness_hit : restrict (run color witness) = target := by
  have hh : ∀ x y z : D, restrict (run color witness) (x,y,z) = target (x,y,z) := by
    decide
  funext p
  obtain ⟨x,y,z⟩ := p
  exact hh x y z

theorem nonempty : ∃ s, Path 13 s ∧ restrict s = target :=
  ⟨run color witness,path_run Path.start witness allowed.2.2,witness_hit⟩

end Blocks.Quarter
#print axioms Blocks.Quarter.seeds
#print axioms Blocks.Quarter.nonempty
