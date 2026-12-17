import Blocks

namespace Blocks
open Metric

def total {α : Type} (l : List α) (f : α → Nat) :=
  l.foldr (fun a n => f a + n) 0

theorem bind_length {α β : Type} (l : List α) (f : α → List β) :
    (l.bind f).length = total l (fun a => (f a).length) := by
  induction l with
  | nil => rfl
  | cons a l ih => rw [List.bind_cons, List.length_append, ih]; rfl

theorem total_const {α : Type} (l : List α) (k : Nat) :
    total l (fun _ => k) = l.length * k := by
  induction l with
  | nil => exact (Nat.zero_mul _).symm
  | cons a l ih =>
    change k + total l (fun _ => k) = _
    rw [ih, List.length_cons, Nat.succ_mul, Nat.add_comm]

-- C can be the corner projection or any state space whose transitions
-- depend only on axis and outer-layer power, and are invertible.
structure Projection (C : Type) where
  start : C
  turn : Axis → Nat → C → C
  undo : Axis → Nat → C → C
  inv : ∀ a r u, undo a r (turn a r u) = u
  rev : ∀ a r u, turn a r (undo a r u) = u

variable {C : Type} (P : Projection C) (m : Metric)

def endpoint : Word → C
  | [] => P.start
  | (a,x)::w => P.turn a (power x) (endpoint w)

variable [DecidableEq C]

-- Both recurrences include the empty word when d = 0 and z = start.
def words (d : Nat) (p : Option Axis) (z : C) : List Word :=
  (if z = P.start then [[]] else []) ++
  (axes p).bind fun a =>
    [1,2,3].bind fun k =>
      if _h : 0 < k ∧ k ≤ d then
        (List.range 4).bind fun r =>
          (fiber m k r).bind fun x =>
            (words (d-k) (some a) (P.undo a r z)).map (fun w => (a,x)::w)
      else []
termination_by d
decreasing_by omega

def ball (d : Nat) (p : Option Axis) (z : C) : Nat :=
  (if z = P.start then 1 else 0) +
  total (axes p) fun a =>
    total [1,2,3] fun k =>
      if _h : 0 < k ∧ k ≤ d then
        total (List.range 4) fun r =>
          (fiber m k r).length * ball (d-k) (some a) (P.undo a r z)
      else 0
termination_by d
decreasing_by omega

theorem count (d : Nat) (p : Option Axis) (z : C) :
    (words P m d p z).length = ball P m d p z := by
  induction d using Nat.strongRecOn generalizing p z with
  | ind d ih =>
    rw [words, ball, List.length_append]
    congr 1
    · split <;> rfl
    · rw [bind_length]
      apply congrArg (total _)
      funext a
      rw [bind_length]
      apply congrArg (total _)
      funext k
      split
      · rw [bind_length]
        apply congrArg (total _)
        funext r
        rw [bind_length]
        simp only [List.length_map, total_const, ih (d-k) (by omega)]
      · rfl

theorem mem_axes {p : Option Axis} {a : Axis} :
    a ∈ axes p ↔ some a ≠ p := by
  change Fin 3 at a
  have ha : a = 0 ∨ a = 1 ∨ a = 2 := by omega
  simp [axes, ha]

theorem mem_fiber {k r x : Nat} :
    x ∈ fiber m k r ↔ (x < 64 ∧ cost m x = k) ∧ power x = r := by
  simp [fiber, codes, and_assoc, and_comm, and_left_comm]

theorem cover {w : Word} {d : Nat} {p : Option Axis}
    (hw : legal w) (hp : front p w) (hd : weight m w ≤ d) :
    w ∈ words P m d p (endpoint P w) := by
  induction w generalizing d p with
  | nil =>
    rw [words]
    apply List.mem_append_left
    simp [endpoint]
  | cons ax w ih =>
    obtain ⟨a,x⟩ := ax
    obtain ⟨h0,hx,hf,hv⟩ := hw
    obtain ⟨h1,h3⟩ := (cost_range m x hx).resolve_left h0
    rw [weight] at hd
    rw [words, endpoint]
    apply List.mem_append_right
    apply List.mem_bind.mpr
    refine ⟨a, mem_axes.mpr hp, ?_⟩
    apply List.mem_bind.mpr
    refine ⟨cost m x, ?_, ?_⟩
    · simp only [List.mem_cons, List.not_mem_nil, or_false]; omega
    rw [dif_pos (by omega)]
    apply List.mem_bind.mpr
    refine ⟨power x, List.mem_range.mpr (Nat.mod_lt _ (by decide)), ?_⟩
    apply List.mem_bind.mpr
    refine ⟨x, (mem_fiber m).mpr ⟨⟨hx,rfl⟩,rfl⟩, ?_⟩
    rw [P.inv]
    exact List.mem_map_of_mem _ (ih hv hf (by omega))

theorem listed {w : Word} {d : Nat} {p : Option Axis} {z : C}
    (h : w ∈ words P m d p z) :
    legal w ∧ front p w ∧ weight m w ≤ d ∧ endpoint P w = z := by
  induction d using Nat.strongRecOn generalizing p w z with
  | ind d ih =>
    rw [words] at h
    rcases List.mem_append.mp h with h | h
    · split at h
      · simp only [List.mem_singleton] at h
        subst w
        exact ⟨trivial,trivial,Nat.zero_le _, Eq.symm ‹z = P.start›⟩
      · contradiction
    obtain ⟨a,ha,h⟩ := List.mem_bind.mp h
    obtain ⟨k,_,h⟩ := List.mem_bind.mp h
    split at h
    · obtain ⟨r,_,h⟩ := List.mem_bind.mp h
      obtain ⟨x,hx,h⟩ := List.mem_bind.mp h
      obtain ⟨w',hw,rfl⟩ := List.mem_map.mp h
      obtain ⟨⟨hx,hk⟩,hr⟩ := (mem_fiber m).mp hx
      obtain ⟨hl,hf,hd,hz⟩ := ih (d-k) (by omega) hw
      have hx0 : x ≠ 0 := by
        intro he
        rw [he,cost_zero] at hk
        omega
      refine ⟨⟨hx0,hx,hf,hl⟩, mem_axes.mp ha, ?_, ?_⟩
      · rw [weight]; omega
      · rw [endpoint, hr, hz, P.rev]
    · contradiction

-- A graph and its relation to legal words. Lift is a *local* hypothesis:
-- one edge out of a represented state is some single allowed generator
-- in that representative's frame.
variable {X : Type}

structure Model (m : Metric) (P : Projection C) (X : Type) where
  edge : X → X → Prop
  eval : Word → X
  project : X → C
  lift : ∀ (w : Word) (x : X), legal w → edge (eval w) x →
      ∃ (a : Axis) (y : Nat), y ∈ moves m ∧ eval (push w a y) = x
  compatible : ∀ (w : Word), legal w → project (eval w) = endpoint P w

inductive Within {m : Metric} {P : Projection C} (G : Model m P X) : Nat → X → Prop
  | start (d : Nat) : Within G d (G.eval [])
  | step {d : Nat} {x y : X} : Within G d x → G.edge x y → Within G (d+1) y

variable {m P} (G : Model m P X)

omit [DecidableEq C] in
theorem normalize {d : Nat} {x : X} (h : Within G d x) :
    ∃ w : Word, legal w ∧ weight m w ≤ d ∧ G.eval w = x := by
  induction h with
  | start d => exact ⟨[], trivial, Nat.zero_le _, rfl⟩
  | step _ he ih =>
    obtain ⟨w,hw,hd,rfl⟩ := ih
    obtain ⟨a,y,hy,heq⟩ := G.lift w _ hw he
    obtain ⟨hl,hle⟩ := push_sound m hw a hy
    exact ⟨push w a y,hl,by omega,heq⟩

theorem reachable {d : Nat} {x : X} (h : Within G d x) :
    x ∈ (words P m d none (G.project x)).map G.eval := by
  obtain ⟨w, hw, hd, rfl⟩ := normalize G h
  rw [G.compatible w hw]
  apply List.mem_map_of_mem
  exact cover P m hw (by cases w <;> simp [front]) hd

open Classical in
theorem pigeonhole {xs ys : List X} (hs : xs.Nodup) (h : ∀ x ∈ xs, x ∈ ys) :
    xs.length ≤ ys.length := by
  induction xs generalizing ys with
  | nil => exact Nat.zero_le _
  | cons x xs ih =>
    obtain ⟨hn,hs⟩ := List.nodup_cons.mp hs
    have hx := h x (by simp)
    have hsub : ∀ a ∈ xs, a ∈ ys.erase x := by
      intro a ha
      have hne : a ≠ x := by intro he; subst a; exact hn ha
      exact (List.mem_erase_of_ne hne).mpr (h a (List.mem_cons_of_mem _ ha))
    have hle := ih hs hsub
    rw [List.length_erase_of_mem hx] at hle
    have hpos : 0 < ys.length := by cases ys <;> simp_all
    rw [List.length_cons]
    omega

theorem obstruction (d : Nat) (z : C) (xs : List X) (hs : xs.Nodup)
    (hz : ∀ x ∈ xs, G.project x = z) (hlt : ball P m d none z < xs.length) :
    ∃ x ∈ xs, ¬ Within G d x := by
  apply Classical.byContradiction; intro h
  have hin : ∀ x ∈ xs, x ∈ (words P m d none z).map G.eval := by
    intro x hx
    have hr : Within G d x := Classical.byContradiction (fun hn => h ⟨x,hx,hn⟩)
    have ht := reachable G hr
    rwa [hz x hx] at ht
  have hle := pigeonhole hs hin
  rw [List.length_map, count] at hle
  exact Nat.not_lt_of_le hle hlt

end Blocks

#print axioms Blocks.count
#print axioms Blocks.listed
#print axioms Blocks.obstruction
