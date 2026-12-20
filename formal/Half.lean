import Std

/-! Quotient search interfaces. The elements here are actual actions on
states. A half-only prefix is carried to the right across a quarter turn.
The operations named by the hypotheses have to be supplied by the
geometric and finite proofs. -/
namespace Half

abbrev Alphabet (X : Type) := (X → X) → Bool → Prop
structure Move {X : Type} (A : Alphabet X) where
  act : X → X
  half : Bool
  legal : A act half

abbrev Word {X : Type} (A : Alphabet X) := List (Move A)
variable {X : Type} {A : Alphabet X}

def play (x : X) : Word A → X
  | [] => x
  | m :: w => play (m.act x) w

def quarters : Word A → Nat
  | [] => 0
  | m :: w => if m.half then quarters w else quarters w + 1

def price : Word A → Nat
  | [] => 0
  | m :: w => (if m.half then 2 else 1) + price w

def pure (w : Word A) := ∀ m ∈ w, m.half = true

theorem app (x : X) (u v : Word A) : play x (u ++ v) = play (play x u) v := by
  induction u generalizing x with
  | nil => rfl
  | cons m u ih => rw [List.cons_append,play,play,ih]

theorem pay (w : Word A) : price w + quarters w = 2*w.length := by
  induction w with
  | nil => rfl
  | cons m w ih =>
    cases h : m.half <;> simp [price,quarters,h] <;> omega

theorem cost_app (u v : Word A) : price (u ++ v) = price u + price v := by
  induction u with
  | nil => simp [price]
  | cons m u ih => simp [price,ih,Nat.add_assoc]

-- Read the type of moves as the chosen anchored generating set.
def Cross (A : Alphabet X) (r : Nat) :=
  ∀ (h : Word A), pure h → ∀ m : Move A, m.half = false →
    ∃ u v : Word A, pure u ∧ pure v ∧ u.length ≤ r ∧
      ∀ x, m.act (play x h) = play (m.act (play x u)) v

def Exit (A : Alphabet X) (goal : X → Prop) (b : Nat) :=
  ∀ (x : X) (h : Word A), pure h → goal (play x h) →
    ∃ u : Word A, pure u ∧ u.length ≤ b ∧ goal (play x u)

variable {r b : Nat} {goal : X → Prop}

theorem shorter (cross : Cross A r) (done : Exit A goal b)
    (w h : Word A) (hh : pure h) (x : X) (hit : goal (play (play x h) w)) :
    ∃ u : Word A, u.length ≤ b + (r+1)*quarters w ∧ goal (play x u) := by
  induction w generalizing x h with
  | nil =>
    obtain ⟨u,_,hl,hu⟩ := done x h hh hit
    exact ⟨u,by simpa [quarters] using hl,hu⟩
  | cons m w ih =>
    rw [play] at hit
    cases hm : m.half with
    | true =>
      have hp : pure (h ++ [m]) := by
        intro z hz
        rcases List.mem_append.mp hz with hz | hz
        · exact hh z hz
        · rw [List.mem_singleton.mp hz,hm]
      have ht := ih (h ++ [m]) hp x (by rw [app,play,play]; exact hit)
      simpa [quarters,hm] using ht
    | false =>
      obtain ⟨u,v,_,hv,hl,he⟩ := cross h hh m hm
      rw [he x] at hit
      obtain ⟨t,ht,hs⟩ := ih v hv _ hit
      refine ⟨u ++ m::t,?_,by rw [app,play]; exact hs⟩
      simp only [List.length_append,List.length_cons,quarters,hm, Bool.false_eq_true,
        ↓reduceIte,Nat.mul_succ]
      omega

theorem save (cross : Cross A r) (done : Exit A goal b)
    {R : Nat} (gap : b+1+r < R)
    (x : X) (w : Word A) (hw : w.length ≤ R) (hit : goal (play x w)) :
    ∃ u : Word A, price u + 2 ≤ 2*R ∧ goal (play x u) := by
  by_cases hk : quarters w ≥ 2
  · exact ⟨w,by have := pay w; omega,hit⟩
  have hp : pure ([] : Word A) := by simp [pure]
  obtain ⟨u,hl,hu⟩ := shorter cross done w [] hp x hit
  have hz : (r+1)*quarters w ≤ r+1 := by
    have hh := Nat.mul_le_mul_left (r+1) (show quarters w ≤ 1 by omega)
    simpa using hh
  exact ⟨u,by have := pay u; omega,hu⟩

def Solve (A : Alphabet X) (solved : X → Prop) (n : Nat) :=
  ∀ x, ∃ w : Word A, price w ≤ n ∧ solved (play x w)

theorem compose {R U : Nat} {solved : X → Prop}
    (cross : Cross A r) (done : Exit A goal b) (gap : b+1+r < R)
    (reduce : ∀ x, ∃ w : Word A, w.length ≤ R ∧ goal (play x w))
    (finish : ∀ x, goal x → ∃ w : Word A, price w ≤ U ∧ solved (play x w)) :
    Solve A solved (2*R - 2 + U) := by
  intro x
  obtain ⟨w,hl,hw⟩ := reduce x
  obtain ⟨u,hu,h⟩ := save cross done gap x w hl hw
  obtain ⟨v,hv,hs⟩ := finish _ h
  exact ⟨u ++ v,by rw [cost_app]; omega,by rw [app]; exact hs⟩

variable {solved : X → Prop}
def Reduces (A : Alphabet X) (goal : X → Prop) (R : Nat) :=
  ∀ x, ∃ w : Word A, w.length ≤ R ∧ goal (play x w)

def Finishes (A : Alphabet X) (goal solved : X → Prop) :=
  ∀ x, goal x → ∃ w : Word A, price w ≤ 26 ∧ solved (play x w)

theorem slices (h : Cross A 12) (e : Exit A goal 14)
    (a : Reduces A goal 32) (f : Finishes A goal solved) : Solve A solved 88 :=
  compose (R:=32) (U:=26) h e (by decide) a f

theorem wide (h : Cross A 17) (e : Exit A goal 13)
    (a : Reduces A goal 32) (f : Finishes A goal solved) : Solve A solved 88 :=
  compose (R:=32) (U:=26) h e (by decide) a f

theorem blocks (h : Cross A 14) (e : Exit A goal 11)
    (a : Reduces A goal 30) (f : Finishes A goal solved) : Solve A solved 84 :=
  compose (R:=30) (U:=26) h e (by decide) a f

end Half
#print axioms Half.shorter
#print axioms Half.slices
#print axioms Half.wide
#print axioms Half.blocks
