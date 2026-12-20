import Inputs
import Runs

/-! A sticker at a cubie center is displaced one extra unit in the
normal direction. Each coordinate is one of -4,-3,-1,1,3,4, in order.
Use all 216 triples as an ambient lattice and leave unused slots blank.
The graph is already in the anchored frame. -/
namespace Blocks.Geometry
abbrev D := Fin 6
abbrev Point := D × D × D
abbrev State := Point → Nat

def neg (x : D) : D := ⟨5-x.val,by omega⟩
def inner (x : D) : Bool := x == 2 || x == 3

def color (p : Point) : Nat :=
  let (x,y,z) := p
  let endPt := fun t : D => t == 0 || t == 5
  if (endPt x).toNat + (endPt y).toNat + (endPt z).toNat != 1 then 6
  else if x == 0 then 0 else if x == 5 then 1
  else if y == 0 then 2 else if y == 5 then 3
  else if z == 0 then 4 else 5

def isCorner (p : Point) : Bool :=
  !(inner p.1 || inner p.2.1 || inner p.2.2)

def restrict (s : State) : State := fun p => if isCorner p then s p else 6

-- Pull back by a right-handed positive quarter turn to read the source.
def plane (r : Nat) (u v : D) : D × D :=
  match r % 4 with
  | 0 => (u,v)
  | 1 => (v,neg u)
  | 2 => (neg u,neg v)
  | _ => (neg v,u)

def rot (a : Axis) (r : Nat) (p : Point) : Point :=
  let (x,y,z) := p
  if a == 0 then (x,plane r y z)
  else if a == 1 then
    let (w,u) := plane r z x
    (u,y,w)
  else
    let (u,v) := plane r x y
    (u,v,z)

def coord (a : Axis) (p : Point) : D :=
  if a == 0 then p.1 else if a == 1 then p.2.1 else p.2.2

def amount (x : Nat) (i : D) : Nat :=
  if i == 2 then dig x 2 else if i == 3 then dig x 1
  else if i.val ≥ 4 then dig x 0 else 0

def pull (a : Axis) (x : Nat) (p : Point) := rot a (amount x (coord a p)) p
def act (a : Axis) (x : Nat) (s : State) : State := fun p => s (pull a x p)

theorem amount_lt (x : Nat) (i : D) : amount x i < 4 := by
  unfold amount dig
  repeat
    first | omega | split

theorem get0 (a b c : Nat) : dig (pack a b c) 0 = a%4 := by
  unfold dig pack; simp; omega
theorem get1 (a b c : Nat) : dig (pack a b c) 1 = b%4 := by
  unfold dig pack; simp; omega
theorem get2 (a b c : Nat) : dig (pack a b c) 2 = c%4 := by
  unfold dig pack
  have h : a%4+4*(b%4)<16 := by omega
  rw [show 4^2 = 16 by rfl,Nat.add_mul_div_left _ _ (by decide : 0 < 16),
      Nat.div_eq_of_lt h, Nat.zero_add,Nat.mod_mod]

theorem dig_add (x y : Nat) (j : Nat) (hj : j ≤ 2) :
    dig (add x y) j = (dig x j + dig y j) % 4 := by
  have h : j = 0 ∨ j = 1 ∨ j = 2 := by omega
  rcases h with rfl | rfl | rfl <;> simp only [add,get0,get1,get2]

theorem amount_add (x y : Nat) (i : D) :
    amount (add x y) i = (amount x i + amount y i) % 4 := by
  unfold amount
  repeat
    first | rfl | exact dig_add x y _ (by decide) | split

theorem axes3 : ∀ a : Axis, a = 0 ∨ a = 1 ∨ a = 2 := by decide

theorem axis_fixed (a : Axis) (r : Nat) (p : Point) :
    coord a (rot a r p) = coord a p := by
  simp only [coord,rot]
  rcases axes3 a with rfl|rfl|rfl <;> rfl

theorem plane_sum (r t : Nat) (u v : D) :
    plane r (plane t u v).1 (plane t u v).2 = plane ((r+t)%4) u v := by
  have rr : r%4=0 ∨ r%4=1 ∨ r%4=2 ∨ r%4=3 := by omega
  have tt : t%4=0 ∨ t%4=1 ∨ t%4=2 ∨ t%4=3 := by omega
  have nn : ∀ x : D, neg (neg x) = x := by decide
  rw [Nat.add_mod]
  rcases rr with h|h|h|h <;> rcases tt with k|k|k|k <;>
    simp [plane,h,k,nn]

theorem rot_sum (a : Axis) (r t : Nat) (p : Point) :
    rot a r (rot a t p) = rot a ((r+t)%4) p := by
  have h := axes3 a
  rcases h with rfl|rfl|rfl <;> simp [rot,plane_sum]

theorem act_sum (a : Axis) (x y : Nat) (s : State) :
    act a (add x y) s = act a y (act a x s) := by
  funext p
  simp only [act,pull,axis_fixed,amount_add,rot_sum]

theorem act_zero (a : Axis) (s : State) : act a 0 s = s := by
  have h : ∀ i, amount 0 i = 0 := by decide
  funext p
  simp only [act,pull,h,rot]
  rcases axes3 a with rfl|rfl|rfl <;> rfl

theorem corner_keep (a : Axis) (r : Nat) (p : Point) :
    isCorner (rot a r p) = isCorner p := by
  have h : ∀ i, inner (neg i) = inner i := by decide
  have rr : r%4=0 ∨ r%4=1 ∨ r%4=2 ∨ r%4=3 := by omega
  rcases axes3 a with rfl|rfl|rfl <;> rcases rr with h1|h1|h1|h1 <;>
    simp [rot,plane,h1,isCorner,h,Bool.or_assoc,Bool.or_comm,Bool.or_left_comm]

theorem small_amount (i : D) (hi : inner i = false) (x : Nat) :
    amount x i = amount (power x % 4) i := by
  unfold amount
  have h2 : (i == 2) = false := by simp_all [inner]
  have h3 : (i == 3) = false := by simp_all [inner]
  simp [h2,h3,power,dig]

theorem on_corners (a : Axis) (x : Nat) (s : State) :
    restrict (act a x s) = act a (power x % 4) (restrict s) := by
  funext p
  simp only [restrict,act,pull,corner_keep]
  by_cases h : isCorner p = true
  · have hi : inner (coord a p) = false := by
      rcases axes3 a with rfl|rfl|rfl <;> simp_all [coord,isCorner]
    rw [small_amount _ hi x]
  · simp [h]

theorem complement (t : Nat) :
    add (t%4) ((4-t%4)%4) = 0 ∧ add ((4-t%4)%4) (t%4) = 0 := by
  have h : t%4=0 ∨ t%4=1 ∨ t%4=2 ∨ t%4=3 := by omega
  rcases h with h|h|h|h <;> rw [h] <;> decide

def projection : Projection State where
  start := restrict color
  turn a r := act a (r%4)
  undo a r := act a ((4-r%4)%4)
  inv a r s := by change act a ((4-r%4)%4) (act a (r%4) s) = s; rw [← act_sum,(complement r).1,act_zero]
  rev a r s := by change act a (r%4) (act a ((4-r%4)%4) s) = s; rw [← act_sum,(complement r).2,act_zero]

def action (m : Metric) : Action m projection State where
  solved := color
  edge s t := ∃ (a : Axis) (y : Nat), y ∈ moves m ∧ act a y s = t
  act := act
  project := restrict
  root := rfl
  generated _ _ h := h
  zero := act_zero
  sum a x y s _ _ := act_sum a x y s
  corner a x s _ := on_corners a x s

-- A half turn on the middle pair preserves all three absolute coordinates.
set_option maxHeartbeats 6000000 in
theorem middle :
    ∀ (a b : Axis) (x y z : D),
      pull a Runs.M (pull b Runs.M (x,y,z)) =
        pull b Runs.M (pull a Runs.M (x,y,z)) := by decide

def rep : Runs.Rep State where
  act := act
  zero := act_zero
  sum a x y s _ _ := act_sum a x y s
  commute a b s := by
    funext p
    obtain ⟨x,y,z⟩ := p
    exact congrArg s (middle b a x y z)

end Blocks.Geometry
#print axioms Blocks.Geometry.action
#print axioms Blocks.Geometry.rep
