import Literal

/-! Quarter-price transfer via the literal target F and the signed entry E.
The small finite searches and external coverage results are explicit
hypotheses. Words here act on arbitrary input states. -/
namespace Half.Transfer
open Stages
variable {X : Type} {A : Alphabet X} {F E T solved : X → Prop}
variable {S : Word A → Prop} {K C D L R : Nat}

def Within (A : Alphabet X) (F : X → Prop) (x : X) (d : Nat) :=
  ∃ w : Word A, w.length ≤ d ∧ F (play x w)

def Two (A : Alphabet X) (F : X → Prop) (K : Nat) :=
  ∀ x (w : Word A), F (play x w) → quarters w ≤ 2 → Priced F A x K

-- The label may describe a whole class of states at the same price.
-- A lifted descent must work from each state carrying a positive label.
theorem two_of_labels (label : X → Nat → Prop)
    (zero : ∀ x, label x 0 → F x)
    (step : ∀ x n, label x (n+1) → ∃ (m : Move A) (k : Nat),
      label (m.act x) k ∧ k + (if m.half then 2 else 1) ≤ n+1)
    (cover : ∀ x (w : Word A), F (play x w) → quarters w ≤ 2 →
      ∃ n, n ≤ K ∧ label x n) : Two A F K := by
  intro x w f q
  obtain ⟨n,hn,h⟩ := cover x w f q
  obtain ⟨u,c,p⟩ := Literal.descent label zero step x n h
  exact ⟨u, Nat.le_trans c hn, p⟩

-- The continuation must start at the new F endpoint when the first
-- word is replaced. Its distinguished color pair may have changed.
theorem viaLiteral (two : Two A F K)
    (cuts : ∀ x, F x → Priced E A x C)
    {x : X} (h : Within A F x 11) :
    Priced E A x (max K 19 + C) := by
  obtain ⟨w,n,f⟩ := h
  have cheap : Priced F A x (max K 19) := by
    by_cases q : quarters w ≤ 2
    · obtain ⟨u,c,e⟩ := two x w f q
      exact ⟨u,by omega,e⟩
    · exact ⟨w,by have := pay w; omega,f⟩
  obtain ⟨u,hc,e⟩ := cheap
  obtain ⟨v,hv,t⟩ := cuts _ e
  exact ⟨u ++ v,by rw [cost_app]; omega,by rw [app]; exact t⟩

-- A 16-move entrance with at most two quarters can be repriced
-- because that entry is itself in F. The replacement may need a new cut.
theorem wideEntry (sub : ∀ x, E x → F x) (two : Two A F 18)
    (cuts : ∀ x, F x → Priced E A x 10)
    {x : X} (choice : Within A F x 11 ∨ Within A E x 16) :
    Priced E A x 29 := by
  rcases choice with h | ⟨w,n,e⟩
  · exact viaLiteral two cuts h
  by_cases q : quarters w ≤ 2
  · obtain ⟨u,c,f⟩ := two x w (sub _ e) q
    obtain ⟨v,hv,t⟩ := cuts _ f
    exact ⟨u ++ v,by rw [cost_app]; omega,by rw [app]; exact t⟩
  · exact ⟨w,by have := pay w; omega,e⟩

theorem finishEntry (entry : ∀ x, Priced E A x R) (last : Last A T S L)
    (terminal : Uniform A E T S D) (finish : Finishes A T solved) :
    Solve A solved (R + max L (2 * D - 2) + 26) := by
  intro x
  obtain ⟨u,hu,e⟩ := entry x
  obtain ⟨v,s,n,p⟩ := terminal _ e
  obtain ⟨w,hw,t⟩ := tail last s n p
  obtain ⟨z,hz,h⟩ := finish _ t
  exact ⟨u ++ w ++ z,by simp only [cost_app]; omega,by simp only [app]; exact h⟩

theorem slices82 (first : Reduces A F 11) (two : Two A F 16)
    (cuts : ∀ x, F x → Priced E A x 9)
    (last : Last A T S 26) (terminal : Uniform A E T S 15)
    (finish : Finishes A T solved) : Solve A solved 82 :=
  finishEntry (R := 28) (fun x => viaLiteral two cuts (first x)) last terminal finish

theorem wide85 (first : ∀ x, Within A F x 11 ∨ Within A E x 16)
    (sub : ∀ x, E x → F x) (two : Two A F 18)
    (cuts : ∀ x, F x → Priced E A x 10)
    (last : Last A T S 27) (terminal : Uniform A E T S 16)
    (finish : Finishes A T solved) : Solve A solved 85 :=
  finishEntry (fun x => wideEntry sub two cuts (first x)) last terminal finish

-- Variant for a terminal bound in the full move alphabet. Only the
-- low-quarter case needs conversion. The converted word may have
-- arbitrary length since the finite Last lemma will replace it.
def Convert (A : Alphabet X) (E T : X → Prop) (S : Word A → Prop) :=
  ∀ x, E x → ∀ v : Word A, T (play x v) → quarters v ≤ 1 →
    ∃ z : Word A, S z ∧ T (play x z) ∧ quarters z ≤ 1

theorem finishUnrestricted (entry : ∀ x, Priced E A x R)
    (convert : Convert A E T S) (last : Last A T S L)
    (terminal : ∀ x, E x → Within A T x D) (finish : Finishes A T solved) :
    Solve A solved (R + max L (2 * D - 2) + 26) := by
  intro x
  obtain ⟨u,hu,e⟩ := entry x
  obtain ⟨v,n,p⟩ := terminal _ e
  have cheap : Priced T A (play x u) (max L (2 * D - 2)) := by
    by_cases q : quarters v ≤ 1
    · obtain ⟨z,s,t,h⟩ := convert _ e _ p q
      obtain ⟨w,c,y⟩ := last _ z s t h
      exact ⟨w,by omega,y⟩
    · exact ⟨v,by have := pay v; omega,p⟩
  obtain ⟨w,hw,t⟩ := cheap
  obtain ⟨z,hz,h⟩ := finish _ t
  exact ⟨u ++ w ++ z,by simp only [cost_app]; omega,by simp only [app]; exact h⟩

theorem slices82Unrestricted (first : Reduces A F 11) (two : Two A F 16)
    (cuts : ∀ x, F x → Priced E A x 9)
    (convert : Convert A E T S) (last : Last A T S 26)
    (terminal : ∀ x, E x → Within A T x 15)
    (finish : Finishes A T solved) : Solve A solved 82 :=
  finishUnrestricted (R := 28) (fun x => viaLiteral two cuts (first x))
    convert last terminal finish

theorem wide85Unrestricted (first : ∀ x, Within A F x 11 ∨ Within A E x 16)
    (sub : ∀ x, E x → F x) (two : Two A F 18)
    (cuts : ∀ x, F x → Priced E A x 10)
    (convert : Convert A E T S) (last : Last A T S 27)
    (terminal : ∀ x, E x → Within A T x 16)
    (finish : Finishes A T solved) : Solve A solved 85 :=
  finishUnrestricted (fun x => wideEntry sub two cuts (first x))
    convert last terminal finish

-- In each physical family the same interval can be turned twice
-- through a quarter turn to play its half turn.
def Halves (A : Alphabet X) :=
  ∀ m : Move A, m.half = true → ∃ q : Move A, q.half = false ∧
    ∀ x, m.act x = q.act (q.act x)

theorem expand (halves : Halves A) (w : Word A) :
    ∃ u : Word A, (∀ m ∈ u, m.half = false) ∧ u.length = price w ∧
      ∀ x, play x w = play x u := by
  induction w with
  | nil => exact ⟨[], by simp, rfl, fun _ => rfl⟩
  | cons m w ih =>
    obtain ⟨u,qu,len,eq⟩ := ih
    cases h : m.half with
    | false =>
      exact ⟨m :: u, by simpa [h] using qu, by simp [price,h,len] <;> omega,
        fun x => eq (m.act x)⟩
    | true =>
      obtain ⟨q,hq,sq⟩ := halves m h
      exact ⟨q :: q :: u, by simpa [hq] using qu, by simp [price,h,len] <;> omega,
        by intro x; simp only [play,sq,eq]⟩

theorem quarterOnly (halves : Halves A) (h : Solve A solved R) :
    ∀ x, ∃ u : Word A, (∀ m ∈ u, m.half = false) ∧
      u.length ≤ R ∧ solved (play x u) := by
  intro x
  obtain ⟨w,c,p⟩ := h x
  obtain ⟨u,q,e,t⟩ := expand halves w
  exact ⟨u,q,by rw [e]; exact c,by rw [← t]; exact p⟩

end Half.Transfer
#print axioms Half.Transfer.two_of_labels
#print axioms Half.Transfer.viaLiteral
#print axioms Half.Transfer.wideEntry
#print axioms Half.Transfer.finishEntry
#print axioms Half.Transfer.slices82
#print axioms Half.Transfer.wide85
#print axioms Half.Transfer.finishUnrestricted
#print axioms Half.Transfer.slices82Unrestricted
#print axioms Half.Transfer.wide85Unrestricted
#print axioms Half.Transfer.expand
#print axioms Half.Transfer.quarterOnly
