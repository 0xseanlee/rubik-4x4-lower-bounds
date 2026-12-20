import Std
namespace Blocks.Odd

def inversions (x : Nat) : List Nat → Nat
  | [] => 0
  | y::ys => (if y < x then 1 else 0) + inversions x ys

def inv : List Nat → Nat
  | [] => 0
  | x::xs => inversions x xs + inv xs

theorem equal (x : Nat) {u v : List Nat} (h : u.Perm v) :
    inversions x u = inversions x v := by
  induction h with
  | nil => rfl
  | cons a _ ih => simp [inversions,ih]
  | swap => simp only [inversions]; omega
  | trans _ _ ab bc => exact ab.trans bc

-- Pick a position, returning that element and the remaining list.
def pick {α : Type} : Nat → List α → Option (α × List α)
  | _, [] => none
  | 0, x::xs => some (x,xs)
  | i+1, x::xs => (pick i xs).map fun (y,ys) => (y,x::ys)

def arrange {α : Type} : List Nat → List α → Option (List α)
  | [], xs => some xs
  | i::is, xs => (pick i xs).bind fun (y,ys) => (arrange is ys).map (y :: ·)

theorem pick_perm {i : Nat} {xs ys : List Nat} {y : Nat} (h : pick i xs = some (y,ys))
    (hn : xs.Nodup) :
    xs.Perm (y::ys) ∧ inv xs % 2 = (inv (y::ys) + i) % 2 := by
  induction i generalizing xs ys with
  | zero =>
    cases xs with
    | nil => contradiction
    | cons x xs => simp [pick] at h; obtain ⟨rfl,rfl⟩ := h; simp
  | succ i ih =>
    cases xs with
    | nil => contradiction
    | cons x xs =>
      cases hp : pick i xs with
      | none => simp [pick,hp] at h
      | some pair =>
        obtain ⟨z,zs⟩ := pair
        simp [pick,hp] at h
        obtain ⟨rfl,rfl⟩ := h
        obtain ⟨ha,hb⟩ := List.nodup_cons.mp hn
        obtain ⟨hp',hi⟩ := ih hp hb
        have hxz : x ≠ z := by
          intro he
          exact ha (hp'.mem_iff.mpr (by simp [he]))
        refine ⟨(hp'.cons x).trans (List.Perm.swap _ _ _),?_⟩
        rw [inv, equal x hp']
        simp only [inv,inversions] at hi ⊢
        split <;> split <;> omega

def skips : List Nat → Nat
  | [] => 0
  | i::is => i + skips is

theorem perm {ns : List Nat} {xs ys : List Nat} (h : arrange ns xs = some ys)
    (hn : xs.Nodup) :
    xs.Perm ys ∧ inv xs % 2 = (inv ys + skips ns) % 2 := by
  induction ns generalizing xs ys with
  | nil => simp [arrange] at h; subst ys; simp [skips]
  | cons i ns ih =>
    cases hp : pick i xs with
    | none => simp [arrange,hp] at h
    | some q =>
      obtain ⟨x,tail⟩ := q
      cases ha : arrange ns tail with
      | none => simp [arrange,hp,ha] at h
      | some us =>
        simp [arrange,hp,ha] at h
        subst ys
        obtain ⟨hm,hi⟩ := pick_perm hp hn
        have ht := List.nodup_cons.mp (hm.nodup_iff.mp hn)
        obtain ⟨hk,hj⟩ := ih ha ht.2
        refine ⟨hm.trans (hk.cons x),?_⟩
        rw [inv,equal x hk] at hi
        rw [inv,skips]
        omega

variable {α β : Type} (f : α → β)
theorem pick_map (i : Nat) (xs : List α) :
    pick i (xs.map f) = (pick i xs).map (fun (x,u) => (f x,u.map f)) := by
  induction i generalizing xs with
  | zero => cases xs <;> rfl
  | succ i ih =>
    cases xs with
    | nil => rfl
    | cons x xs => simp only [List.map_cons,pick,ih]; cases pick i xs <;> rfl

theorem arrange_map (ns : List Nat) (xs : List α) :
    arrange ns (xs.map f) = (arrange ns xs).map (List.map f) := by
  induction ns generalizing xs with
  | nil => rfl
  | cons i ns ih =>
    simp only [arrange,pick_map]
    cases pick i xs with
    | none => rfl
    | some pair =>
      obtain ⟨x,us⟩ := pair
      simp [ih,Function.comp_def]

end Blocks.Odd
#print axioms Blocks.Odd.perm
