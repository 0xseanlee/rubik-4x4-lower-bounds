import Half

/-! Reprice a two-part reduction. After a changed entrance the second
    stage must use its uniform guarantee, not the original pairing. -/
namespace Half.Stages
variable {X : Type} {A : Alphabet X} {E T solved : X → Prop}
variable {J L D R : Nat} {S : Word A → Prop}

def Priced (T : X → Prop) (A : Alphabet X) (x : X) (n : Nat) :=
  ∃ w : Word A, price w ≤ n ∧ T (play x w)

def Enter (A : Alphabet X) (E : X → Prop) (J : Nat) :=
  ∀ (x : X) (u : Word A), E (play x u) → quarters u ≤ 1 →
    Priced E A x (2*J-1)

def Last (A : Alphabet X) (T : X → Prop) (S : Word A → Prop) (L : Nat) :=
  ∀ (x : X) (v : Word A), S v → T (play x v) → quarters v ≤ 1 →
    Priced T A x L

def Uniform (A : Alphabet X) (E T : X → Prop) (S : Word A → Prop) (D : Nat) :=
  ∀ x, E x → ∃ v : Word A, S v ∧ v.length ≤ D ∧ T (play x v)

def Split (A : Alphabet X) (E T : X → Prop) (S : Word A → Prop)
    (budgets : Nat → Nat → Prop) :=
  ∀ x, ∃ a b, budgets a b ∧ ∃ u v : Word A, u.length ≤ a ∧ v.length ≤ b ∧
    E (play x u) ∧ S v ∧ T (play (play x u) v)

theorem tail (last : Last A T S L) {x : X} {v : Word A} {b : Nat}
    (s : S v) (cost : v.length ≤ b) (endp : T (play x v)) :
    Priced T A x (max L (2*b-2)) := by
  by_cases h : quarters v ≤ 1
  · obtain ⟨w,hw,t⟩ := last x v s endp h
    exact ⟨w,by omega,t⟩
  · exact ⟨v,by have := pay v; omega,endp⟩

theorem paired {B : Nat → Nat → Prop}
    (entry : Enter A E J) (last : Last A T S L) (all : Uniform A E T S D)
    (pairs : Split A E T S B) (finish : Finishes A T solved)
    (fallback : (2*J-1) + max L (2*D-2) ≤ R)
    (orig : ∀ a b, B a b → (2*a-2) + max L (2*b-2) ≤ R) :
    Solve A solved (R+26) := by
  intro x
  obtain ⟨a,b,hab,u,v,hu,hv,hit,s,t⟩ := pairs x
  have hcost : Priced T A x R := by
    by_cases h : quarters u ≤ 1
    · obtain ⟨w,hw,he⟩ := entry x u hit h
      obtain ⟨y,hy,ly,ty⟩ := all _ he
      obtain ⟨z,hz,tz⟩ := tail last hy ly ty
      exact ⟨w++z,by rw [cost_app]; omega,by rw [app]; exact tz⟩
    · obtain ⟨z,hz,tz⟩ := tail last s hv t
      have := orig a b hab
      exact ⟨u++z,by rw [cost_app]; have := pay u; omega,by rw [app]; exact tz⟩
  obtain ⟨w,hw,tw⟩ := hcost
  obtain ⟨y,hy,sy⟩ := finish _ tw
  exact ⟨w++y,by rw [cost_app]; omega,by rw [app]; exact sy⟩

theorem blocks (entry : Enter A E 12) (last : Last A T S 23) (all : Uniform A E T S 15)
    (pairs : Split A E T S (fun a b => (a=15 ∧ b=15) ∨ (a=16 ∧ b=14)))
    (finish : Finishes A T solved) : Solve A solved 82 :=
  paired (R:=56) entry last all pairs finish (by decide) (by intro a b h; omega)

theorem slices (entry : Enter A E 9) (last : Last A T S 26) (all : Uniform A E T S 15)
    (pairs : Split A E T S (fun a b => a=17 ∧ b=15))
    (finish : Finishes A T solved) : Solve A solved 86 :=
  paired (R:=60) entry last all pairs finish (by decide) (by intro a b h; omega)

theorem wide (entry : Enter A E 15) (last : Last A T S 27) (all : Uniform A E T S 16)
    (pairs : Split A E T S (fun a b => (a=16 ∧ b=16) ∨ (a=17 ∧ b=15)))
    (finish : Finishes A T solved) : Solve A solved 86 :=
  paired (R:=60) entry last all pairs finish (by decide) (by intro a b h; omega)

end Half.Stages
#print axioms Half.Stages.blocks
#print axioms Half.Stages.slices
#print axioms Half.Stages.wide
