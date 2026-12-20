import Geometry

/-! Explicit ordinary obstruction target, in the lattice coordinates.
The number of reachable completions and the actual word counts remain
external hypotheses. The hypotheses require reachable completions,
rather than arbitrary functions on the ambient lattice. -/
namespace Blocks.Geometry

def label (i : Nat) : Nat :=
  match i with
  | 2 => 3 | 3 => 5 | 4 => 2 | 5 => 4 | _ => i

def twist (i : Nat) : Nat :=
  match i with
  | 1 | 2 | 3 => 2
  | 4 | 5 | 6 => 1
  | _ => 0

-- Frame xyz at odd bit sum and xzy at even bit sum. It is its own inverse.
def frame (i axis : Nat) : Nat :=
  if axis == 0 || (i/4 + (i/2)%2 + i%2)%2 == 1 then axis else 3-axis

def sourceAxis (i axis : Nat) :=
  frame (label i) ((frame i axis + twist i)%3)

def target (p : Point) : Nat :=
  if !isCorner p || color p == 6 then 6 else
  let i := 4*(p.1.val/3) + 2*(p.2.1.val/3) + p.2.2.val/3
  let a := sourceAxis i (color p / 2)
  2*a + (label i / (2^(2-a))) % 2

def seven := [1,2,3,4,5,6,7]
def permNumber :=
  (seven.map fun i => (seven.filter fun j => i < j && label j < label i).length *
    fact (7-i)).foldl Nat.add 0

def digits := ([1,2,3,4,5,6].map (fun i => sourceAxis i 0))
theorem target_number : permNumber = 168 ∧ digits = [2,1,1,1,1,2] ∧
    permNumber * 729 + digits.foldl (fun n x => 3*n+x) 0 = 123080 := by decide

def legalPosition (m : Metric) (u : State) :=
  ∃ d, Within (action m).model d u

def completion (m : Metric) (u : State) :=
  legalPosition m u ∧ restrict u = target

open Classical in
theorem cube_sstm (xs : List State) (hd : xs.Nodup)
    (hc : ∀ x ∈ xs, completion .sstm x)
    (hp : population ≤ xs.length)
    (hn : ball projection .sstm 32 none target = sstmCount) :
    ∃ x, legalPosition .sstm x ∧ ¬Within (action .sstm).model 32 x := by
  obtain ⟨x,hx,h⟩ := sstm32 (action .sstm) target xs hd
    (fun u hu => (hc u hu).2) hp hn
  exact ⟨x,(hc _ hx).1,h⟩

open Classical in
theorem cube_btm (xs : List State) (hd : xs.Nodup)
    (hc : ∀ x ∈ xs, completion .btm x)
    (hp : population ≤ xs.length)
    (hn : ball projection .btm 29 none target = btmCount) :
    ∃ x, legalPosition .btm x ∧ ¬Within (action .btm).model 29 x := by
  obtain ⟨x,hx,h⟩ := btm29 (action .btm) target xs hd
    (fun u hu => (hc u hu).2) hp hn
  exact ⟨x,(hc _ hx).1,h⟩
end Blocks.Geometry

#print axioms Blocks.Geometry.target_number
#print axioms Blocks.Geometry.cube_sstm
#print axioms Blocks.Geometry.cube_btm
