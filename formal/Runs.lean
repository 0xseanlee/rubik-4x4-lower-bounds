import Action

/-!
Normal forms for the pair of inner layers in BTM. Words are written in
last-played-first order. The argument works for arbitrary representations
of the three axis groups in which the M elements commute.
-/
namespace Blocks.Runs

abbrev M : Nat := 40 -- pack 0 2 2

theorem special : M = pack 0 2 2 ∧ cost .btm M = 1 ∧ add M M = 0 := by decide

set_option maxHeartbeats 10000000 in
theorem subadd {x y : Nat} (hx : x < 64) (hy : y < 64) :
    add x y < 64 ∧ cost .btm (add x y) ≤ cost .btm x + cost .btm y := by
  have h : (List.range 64).all (fun u => (List.range 64).all (fun v =>
      decide (add u v < 64 ∧ cost .btm (add u v) ≤ cost .btm u + cost .btm v))) = true := by
    decide
  exact of_decide_eq_true (List.all_eq_true.mp
    (List.all_eq_true.mp h x (List.mem_range.mpr hx)) y (List.mem_range.mpr hy))

structure Rep (X : Type) where
  act : Axis → Nat → X → X
  zero : ∀ a s, act a 0 s = s
  sum : ∀ a x y s, x < 64 → y < 64 → act a (add x y) s = act a y (act a x s)
  commute : ∀ a b s, act a M (act b M s) = act b M (act a M s)

variable {X : Type} (R : Rep X)

theorem involutive (a : Axis) (s : X) : R.act a M (R.act a M s) = s := by
  rw [← R.sum a M M s (by decide) (by decide), special.2.2, R.zero]

def eval : Word → X → X
  | [], s => s
  | (a,x)::w, s => R.act a x (eval w s)

theorem eval_append (u v : Word) (s : X) : eval R (u ++ v) s = eval R u (eval R v s) := by
  induction u with
  | nil => rfl
  | cons ax u ih => obtain ⟨a,x⟩ := ax; rw [List.cons_append, eval, eval, ih]

def pureM (w : Word) := ∀ e ∈ w, e.2 = M

theorem slide (a : Axis) (w : Word) (hw : pureM w) (s : X) :
    R.act a M (eval R w s) = eval R w (R.act a M s) := by
  induction w with
  | nil => rfl
  | cons bx w ih =>
    obtain ⟨b,x⟩ := bx
    have hx : x = M := hw (b,x) (by simp)
    subst x
    rw [eval, eval, R.commute, ih (fun e he => hw e (List.mem_cons_of_mem _ he))]

-- Temporarily allow zero blocks. Minimality removes them.
def valid (w : Word) := ∀ e ∈ w, e.2 < 64

theorem valid_cons {a : Axis} {x : Nat} {v : Word} :
    valid ((a,x)::v) ↔ x < 64 ∧ valid v := by simp [valid]

theorem valid_append {u v : Word} : valid (u ++ v) ↔ valid u ∧ valid v := by
  simp [valid, or_imp, forall_and]

theorem weight_append (u v : Word) :
    weight .btm (u ++ v) = weight .btm u + weight .btm v := by
  induction u with
  | nil => simp [weight]
  | cons e u ih => obtain ⟨_,x⟩ := e; simp [weight,ih,Nat.add_assoc]

-- Within a fixed length, this score strictly decreases upon swapping
-- out-of-order adjacent axes. It imposes no global ordering of axes.
def score : Word → Nat
  | [] => 0
  | (a,_)::w => a.val * w.length + score w

structure Minimal (w : Word) : Prop where
  ok : valid w
  best : ∀ v, valid v → weight .btm v ≤ weight .btm w → eval R v = eval R w →
    w.length ≤ v.length ∧ (w.length = v.length → score w ≤ score v)

private theorem minimum (P : Word → Prop) (f : Word → Nat) (h : ∃ w, P w) :
    ∃ w, P w ∧ ∀ v, P v → f w ≤ f v := by
  obtain ⟨w, hw⟩ := h
  generalize he : f w = n
  induction n using Nat.strongRecOn generalizing w with
  | ind n ih =>
    by_cases ht : ∃ v, P v ∧ f v < n
    · obtain ⟨v,hv,hlt⟩ := ht
      exact ih _ hlt v hv rfl
    · exact ⟨w,hw,fun v hv => by
        rw [he]; exact Nat.le_of_not_lt (fun hlt => ht ⟨v,hv,hlt⟩)⟩

theorem minimize (w : Word) (hw : valid w) :
    ∃ v, Minimal R v ∧ weight .btm v ≤ weight .btm w ∧ eval R v = eval R w := by
  let P := fun v => valid v ∧ weight .btm v ≤ weight .btm w ∧ eval R v = eval R w
  obtain ⟨u,hu,hmin⟩ := minimum P List.length ⟨w,hw,Nat.le_refl _,rfl⟩
  obtain ⟨v,⟨hv,hvu⟩,hbest⟩ := minimum (fun v => P v ∧ v.length = u.length) score
    ⟨u,hu,rfl⟩
  refine ⟨v,⟨hv.1,?_⟩,hv.2⟩
  intro t ht hc he
  have hp : P t := ⟨ht,Nat.le_trans hc hv.2.1,he.trans hv.2.2⟩
  exact ⟨by rw [hvu]; exact hmin t hp,fun hl => hbest t ⟨hp,hl.symm.trans hvu⟩⟩

variable {R}

theorem Minimal.tail {a : Axis} {x : Nat} {w : Word} (h : Minimal R ((a,x)::w)) :
    Minimal R w := by
  obtain ⟨hx,hw⟩ := valid_cons.mp h.ok
  refine ⟨hw,?_⟩
  intro v hv hc he
  have hh := h.best ((a,x)::v) (valid_cons.mpr ⟨hx,hv⟩)
    (by simp [weight,hc]) (by funext s; rw [eval,eval,he])
  simp only [List.length_cons,score] at hh
  refine ⟨by omega,fun hl => ?_⟩
  rw [hl] at hh
  omega

theorem Minimal.suffix (u v : Word) (h : Minimal R (u ++ v)) : Minimal R v := by
  induction u with
  | nil => exact h
  | cons e u ih => obtain ⟨a,x⟩ := e; exact ih h.tail

theorem Minimal.nonzero {a : Axis} {x : Nat} {v : Word} (h : Minimal R ((a,x)::v)) :
    x ≠ 0 := by
  intro he
  subst x
  have hh := h.best v h.tail.ok (by simp [weight,cost_zero]) (by funext s; rw [eval,R.zero])
  exact Nat.not_succ_le_self _ hh.1

-- A pair of adjacent blocks on one axis could be merged.
theorem Minimal.different {a b : Axis} {x y : Nat} {v : Word}
    (h : Minimal R ((a,x)::(b,y)::v)) : a ≠ b := by
  intro he
  subst b
  obtain ⟨hx,ht⟩ := valid_cons.mp h.ok
  obtain ⟨hy,hv⟩ := valid_cons.mp ht
  obtain ⟨hz,hk⟩ := subadd hy hx
  have hh := h.best ((a,add y x)::v) (valid_cons.mpr ⟨hz,hv⟩)
    (by simp only [weight]; omega)
    (by funext s; simp only [eval,R.sum a y x _ hy hx])
  exact Nat.not_succ_le_self _ hh.1

theorem Minimal.legal_word {w : Word} (h : Minimal R w) : legal w := by
  induction w with
  | nil => trivial
  | cons e w ih =>
    obtain ⟨a,x⟩ := e
    refine ⟨h.nonzero,(valid_cons.mp h.ok).1,?_,ih h.tail⟩
    cases w with
    | nil => trivial
    | cons e v =>
      obtain ⟨b,y⟩ := e
      exact fun he => h.different (Option.some.inj he.symm)

-- In a bracketed segment of the form (a,x) t (b,y), if every member
-- of t is M and at least one bracket is M, the two axes must differ.
-- This enforces both pairwise distinct axes within M runs and exclusion
-- of each neighboring non-M axis, even at the far end of a run.
def separated (w : Word) := ∀ (u t v : Word) (a b : Axis) (x y : Nat),
  w = u ++ ((a,x) :: (t ++ ((b,y)::v))) → pureM t → (x = M ∨ y = M) → a ≠ b

theorem Minimal.separated_word {w : Word} (h : Minimal R w) : separated w := by
  intro u t v a b x y he ht hm hab
  subst b
  subst w
  have hs := h.suffix u _
  obtain ⟨hx,hrest⟩ := valid_cons.mp hs.ok
  obtain ⟨htv,hrest⟩ := valid_append.mp hrest
  obtain ⟨hy,hv⟩ := valid_cons.mp hrest
  obtain ⟨hz,hk⟩ := subadd hy hx
  rcases hm with rfl | rfl
  · -- Commute the left M across t and merge with the right bracket.
    have hh := hs.best (t ++ ((a,add y M)::v))
      (valid_append.mpr ⟨htv,valid_cons.mpr ⟨hz,hv⟩⟩)
      (by simp only [weight,weight_append]; omega)
      (by
        funext s
        simp only [eval_append,eval,R.sum a y M _ hy hx,slide R a t ht])
    simp only [List.length_append,List.length_cons] at hh
    omega
  · -- Commute the right M across t and merge with the left bracket.
    have hh := hs.best ((a,add M x)::(t ++ v))
      (valid_cons.mpr ⟨hz,valid_append.mpr ⟨htv,hv⟩⟩)
      (by simp only [weight,weight_append]; omega)
      (by
        funext s
        simp only [eval_append,eval,R.sum a M x _ hy hx,slide R a t ht])
    simp only [List.length_append,List.length_cons] at hh
    omega

-- Consecutive M blocks occur in strictly increasing axis order.
def ordered (w : Word) := ∀ (u v : Word) (a b : Axis),
  w = u ++ ((a,M)::(b,M)::v) → a.val < b.val

theorem Minimal.ordered_word {w : Word} (h : Minimal R w) : ordered w := by
  intro u v a b he
  subst w
  have hs := h.suffix u _
  have hne : a.val ≠ b.val := fun eq => hs.different (Fin.ext eq)
  have hh := hs.best ((b,M)::(a,M)::v)
    (valid_cons.mpr ⟨by decide,valid_cons.mpr ⟨by decide,hs.tail.tail.ok⟩⟩)
    (Nat.le_refl _)
    (by funext s; exact R.commute b a _)
  have hc := hh.2 rfl
  simp only [score,List.length_cons,Nat.mul_succ] at hc
  omega

-- The transformation is preserved on all input states simultaneously.
theorem normal (R : Rep X) (w : Word) (hw : valid w) :
    ∃ v, legal v ∧ separated v ∧ ordered v ∧
      weight .btm v ≤ weight .btm w ∧ eval R v = eval R w := by
  obtain ⟨v,h,hc,he⟩ := minimize R w hw
  exact ⟨v,h.legal_word,h.separated_word,h.ordered_word,hc,he⟩

theorem valid_of_legal {w : Word} (hw : legal w) : valid w := by
  induction w with
  | nil => simp [valid]
  | cons ax w ih =>
    obtain ⟨a,x⟩ := ax
    exact valid_cons.mpr ⟨hw.2.1,ih hw.2.2.2⟩

variable {C : Type} {P : Projection C} (A : Action .btm P X)

theorem agree_eval (R : Rep X) (ha : R.act = A.act) (w : Word) :
    eval R w A.solved = A.eval w := by
  induction w with
  | nil => rfl
  | cons ax w ih =>
    obtain ⟨a,x⟩ := ax
    rw [eval,Action.eval,ha,ih]

-- Coverage of the restricted words for an anchored action satisfying
-- the residue laws in Rep. The geometric laws remain external inputs.
theorem from_path (R : Rep X) (ha : R.act = A.act) {d : Nat} {s : X}
    (h : Within A.model d s) :
    ∃ v, legal v ∧ separated v ∧ ordered v ∧ weight .btm v ≤ d ∧ A.eval v = s := by
  obtain ⟨w,hw,hd,he⟩ := normalize A.model h
  obtain ⟨v,hv,hs,ho,hc,hr⟩ := normal R w (valid_of_legal hw)
  refine ⟨v,hv,hs,ho,Nat.le_trans hc hd,?_⟩
  rw [← agree_eval A R ha v,hr,agree_eval A R ha w]
  exact he

end Blocks.Runs

#print axioms Blocks.Runs.normal
#print axioms Blocks.Runs.from_path
