import Stages

/-! Composition with an adaptive distinguished axis. The labels and
    the two global coverage propositions enter as hypotheses. -/
namespace Half.Literal
open Stages
variable {X : Type} {A : Alphabet X} {F E T solved : X → Prop}

-- A label is an upper bound once each positive label has a descent.
theorem descent (label : X → Nat → Prop)
    (zero : ∀ x, label x 0 → F x)
    (step : ∀ x n, label x (n+1) → ∃ (m : Move A) (k : Nat),
      label (m.act x) k ∧ k + (if m.half then 2 else 1) ≤ n+1)
    (x : X) (n : Nat) (h : label x n) : Priced F A x n := by
  induction n using Nat.strongRecOn generalizing x with
  | ind n ih =>
    cases n with
    | zero => exact ⟨[],by simp [price],zero _ h⟩
    | succ n =>
      obtain ⟨m,k,hk,le⟩ := step x n h
      have lt : k < n+1 := by split at le <;> omega
      obtain ⟨w,c,r⟩ := ih k lt _ hk
      exact ⟨m::w,by rw [price]; omega,r⟩

def Short (A : Alphabet X) (F : X → Prop) (x : X) :=
  ∃ w : Word A, w.length ≤ 9 ∧ F (play x w)

theorem adaptive
    (profile : X → Fin 3 → List Nat)
    (cover : ∀ x i, Short A F x ∨ Priced F A x 15 ∨
      (profile x i = [2,3,3] ∧ ∃ j, profile x j = [2,2,4]))
    (two : ∀ x (w : Word A), F (play x w) → quarters w ≤ 2 → Priced F A x 13)
    (x : X) : Priced F A x 15 := by
  have alt : Short A F x ∨ Priced F A x 15 := by
    rcases cover x 0 with h | h | ⟨_,j,hj⟩
    · exact .inl h
    · exact .inr h
    rcases cover x j with h | h | ⟨e,_⟩
    · exact .inl h
    · exact .inr h
    rw [hj] at e
    contradiction
  rcases alt with ⟨w,h,t⟩ | done
  · by_cases few : quarters w ≤ 2
    · obtain ⟨u,c,y⟩ := two x w t few
      exact ⟨u,by omega,y⟩
    · exact ⟨w,by have := pay w; omega,t⟩
  · exact done

theorem blocks75
    (profile : X → Fin 3 → List Nat)
    (cover : ∀ x i, Short A F x ∨ Priced F A x 15 ∨
      (profile x i = [2,3,3] ∧ ∃ j, profile x j = [2,2,4]))
    (two : ∀ x (w : Word A), F (play x w) → quarters w ≤ 2 → Priced F A x 13)
    (cuts : ∀ x, F x → Priced E A x 8)
    (S : Word A → Prop)
    (last : Last A T S 23)
    (reach : ∀ x, E x → Priced T A x 23 ∨
      ∃ w : Word A, S w ∧ w.length ≤ 14 ∧ T (play x w))
    (finish : Finishes A T solved) : Solve A solved 75 := by
  intro x
  obtain ⟨u,hu,f⟩ := adaptive profile cover two x
  obtain ⟨v,hv,e⟩ := cuts _ f
  have t : Priced T A (play (play x u) v) 26 := by
    rcases reach _ e with ⟨w,c,p⟩ | ⟨w,s,b,p⟩
    · exact ⟨w,by omega,p⟩
    · exact tail last s b p
  obtain ⟨w,hw,y⟩ := t
  obtain ⟨z,hz,hit⟩ := finish _ y
  exact ⟨u++v++w++z,by simp only [cost_app]; omega,by simp only [app]; exact hit⟩
end Half.Literal
#print axioms Half.Literal.descent
#print axioms Half.Literal.adaptive
#print axioms Half.Literal.blocks75
