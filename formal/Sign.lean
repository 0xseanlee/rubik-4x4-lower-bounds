import Slots
import FullFiber

namespace Blocks.Quarter
open Geometry Odd

-- Carry the ordered color tuples as natural numbers. Only distinctness
-- at solved and equivariance are needed. The encoding need not be
-- injective outside the reachable tuples.
def readSlot (s : State) (u : List Point) :=
  u.foldr (fun p n => 8*n + s p) 1

def ids (s : State) := slots.map (readSlot s)

set_option maxRecDepth 4096 in
set_option maxHeartbeats 3000000 in
theorem distinct : (ids color).Nodup := by decide

set_option maxRecDepth 4096 in
set_option maxHeartbeats 24000000 in
theorem motions (a : Axis) (y : Nat) (hy : y ∈ gen) :
    arrange (indices a y) slots = some (slots.map (List.map (pull a y))) ∧
    skips (indices a y) % 2 = 1 := by
  have hc : ∀ i : Axis, gen.all (fun j => decide (
      arrange (indices i j) slots = some (slots.map (List.map (pull i j))) ∧
      skips (indices i j) % 2 = 1)) = true := by decide
  exact of_decide_eq_true (List.all_eq_true.mp (hc a) y hy)

theorem lookup (s : State) (a : Axis) (y : Nat) (u : List Point) :
    readSlot s (u.map (pull a y)) = readSlot (act a y s) u := by
  induction u with
  | nil => rfl
  | cons p u ih =>
    change 8*readSlot s (u.map (pull a y)) + s (pull a y p) =
      8*readSlot (act a y s) u + s (pull a y p)
    rw [ih]

theorem signed (s : State) (hs : (ids s).Nodup) (a : Axis) (y : Nat) (hy : y ∈ gen) :
    (ids (act a y s)).Nodup ∧ inv (ids s) % 2 = (inv (ids (act a y s)) + 1) % 2 := by
  obtain ⟨ht,hp⟩ := motions a y hy
  have ha : arrange (indices a y) (ids s) = some (ids (act a y s)) := by
    unfold ids
    rw [arrange_map,ht]
    simp only [Option.map,List.map_map]
    have hf : (readSlot s) ∘ List.map (pull a y) = readSlot (act a y s) := by
      funext u
      exact lookup s a y u
    rw [hf]
  obtain ⟨hm,he⟩ := perm ha hs
  exact ⟨hm.nodup_iff.mp hs,by omega⟩

theorem reachable_ids {s : State} {d : Nat} (h : Path d s) : (ids s).Nodup := by
  induction h with
  | start => exact distinct
  | @next _ s _ a y hy ih => exact (signed s ih a y hy).1

def sign (s : State) : Bool := inv (ids s) % 2 != inv (ids color) % 2

theorem flipAux (x y z : Nat) (h : x%2 = (y+1)%2) :
    (y%2 != z%2) = !(x%2 != z%2) := by
  apply Bool.eq_iff_iff.mpr
  simp
  omega

def coloring : Coloring where
  value := sign
  start := by simp [sign]
  flip := by
    intro s d h a y hy
    have hh := (signed s (reachable_ids h) a y hy).2
    exact flipAux _ _ _ hh

theorem concrete38 (xs : List State) (hs : xs.Nodup)
    (hc : ∀ x ∈ xs, (∃ n, Path n x) ∧ restrict x = target)
    (hp : population ≤ xs.length) (hn : number 36 none target = count36) :
    ∃ x, (∃ n, Path n x) ∧ restrict x = target ∧ ∀ d, Path d x → 38 ≤ d :=
  full38 coloring xs hs hc hp hn

end Blocks.Quarter
#print axioms Blocks.Quarter.motions
#print axioms Blocks.Quarter.coloring
#print axioms Blocks.Quarter.concrete38
