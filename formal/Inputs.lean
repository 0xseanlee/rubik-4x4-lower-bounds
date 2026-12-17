import Action

/-! Arithmetic for the reported external computations at corner rank 123080.
    Statements are conditional. The concrete corner and cube models, the
    existence of the listed population and the counts from the two large
    dynamic programs are NOT kernel-verified here. -/
namespace Blocks

def fact : Nat → Nat
  | 0 => 1
  | n+1 => (n+1) * fact n

def population := fact 24 ^ 2 / fact 4 ^ 6

theorem population_eq :
    population = 2014391545704297545527166474649600000000 ∧
    population * fact 4 ^ 6 = fact 24 ^ 2 := by decide

def sstmCount : Nat := 1406866057621413458019483009344840466432
def btmCount : Nat := 1007574467656414230685562627103782860668

theorem sstmMargin : sstmCount < population := by decide
theorem btmMargin : btmCount < population := by decide

variable {C X : Type} {P : Projection C} [DecidableEq C]

theorem sstm32 (A : Action .sstm P X) (z : C) (xs : List X) (hs : xs.Nodup)
    (hz : ∀ x ∈ xs, A.project x = z) (hpop : population ≤ xs.length)
    (hc : ball P .sstm 32 none z = sstmCount) :
    ∃ x ∈ xs, ¬ Within A.model 32 x :=
  A.exceeds 32 z xs hs hz (by rw [hc]; exact Nat.lt_of_lt_of_le sstmMargin hpop)

theorem btm29 (A : Action .btm P X) (z : C) (xs : List X) (hs : xs.Nodup)
    (hz : ∀ x ∈ xs, A.project x = z) (hpop : population ≤ xs.length)
    (hc : ball P .btm 29 none z = btmCount) :
    ∃ x ∈ xs, ¬ Within A.model 29 x :=
  A.exceeds 29 z xs hs hz (by rw [hc]; exact Nat.lt_of_lt_of_le btmMargin hpop)

end Blocks

#print axioms Blocks.sstm32
#print axioms Blocks.btm29
