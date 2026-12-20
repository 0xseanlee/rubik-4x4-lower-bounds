import Endpoint

/-! Quarter turns of a single layer in the anchored sticker model.
    Count only spellings whose cost is congruent to the budget mod 2. -/
namespace Blocks.Quarter
open Geometry

def gen := [1,3,21,63,4,12,16,48]

theorem singles {y : Nat} (h : y ∈ gen) : y ∈ moves .sstm := by
  simp [gen] at h
  simp [moves]
  omega

def cy (v : Nat) := min (v%4) (4-v%4)
def len (x : Nat) :=
  let f := fun t => cy t + cy (dig x 0 + t) + cy (dig x 1 + t) + cy (dig x 2 + t)
  min (min (f 0) (f 1)) (min (f 2) (f 3))

def letters (k r : Nat) :=
  (List.range 64).filter fun x => len x == k && power x == r

theorem rows : [1,2,3,4].map (fun k =>
    (List.range 4).map fun r => (letters k r).length) =
    [[4,2,0,2],[6,6,4,6],[4,6,8,6],[1,2,4,2]] := by decide

theorem range {x : Nat} (h : x < 64) (hn : x ≠ 0) :
    1 ≤ len x ∧ len x ≤ 4 := by
  have hv : ∀ i : Fin 64, i.val ≠ 0 → 1 ≤ len i.val ∧ len i.val ≤ 4 := by decide
  exact hv ⟨x,h⟩ hn

set_option maxHeartbeats 4000000 in
theorem step {x y : Nat} (h : x < 64) (g : y ∈ gen) :
    len (add x y) ≤ len x + 1 ∧ len (add x y) % 2 = (len x + 1) % 2 := by
  have hv : ∀ i : Fin 64, gen.all (fun v =>
    decide (len (add i.val v) ≤ len i.val + 1 ∧
            len (add i.val v) % 2 = (len i.val + 1) % 2)) = true := by decide
  exact of_decide_eq_true (List.all_eq_true.mp (hv ⟨x,h⟩) y g)

def costQ : Word → Nat
  | [] => 0
  | (_,x)::w => len x + costQ w

theorem update {w : Word} (hw : legal w) (a : Axis) {y : Nat} (hy : y ∈ gen) :
    costQ (push w a y) ≤ costQ w + 1 ∧ costQ (push w a y) % 2 = (costQ w + 1) % 2 := by
  have h0 : len 0 = 0 := by decide
  have h1 := step (x:=0) (by decide) hy
  rw [h0] at h1
  cases w with
  | nil => simpa [costQ,push] using h1
  | cons bx w =>
    obtain ⟨b,x⟩ := bx
    have hs := step hw.2.1 hy
    by_cases e : a = b
    · by_cases h : add x y = 0
      · rw [h,h0] at hs
        simp [costQ,push,e,h]
        omega
      · simp only [costQ,push,if_pos e,if_neg h]
        omega
    · simp only [costQ,push,if_neg e]
      omega

inductive Path : Nat → State → Prop
  | start : Path 0 color
  | next {n : Nat} {s : State} (h : Path n s) (a : Axis) {y : Nat} (hy : y ∈ gen) :
      Path (n+1) (act a y s)

theorem reduce {n : Nat} {s : State} (h : Path n s) :
    ∃ w, legal w ∧ costQ w ≤ n ∧ costQ w % 2 = n % 2 ∧ (action .sstm).eval w = s := by
  induction h with
  | start => exact ⟨[],trivial,Nat.le_refl _,rfl,rfl⟩
  | @next n s h a y hy ih =>
    obtain ⟨w,hw,hd,hp,rfl⟩ := ih
    have hs := singles hy
    have hl := (push_sound .sstm hw a hs).1
    have hu := update hw a hy
    exact ⟨push w a y,hl,by omega,by omega,(action .sstm).act_push w hw a hs⟩

open Classical in
noncomputable def enumerate (d : Nat) (p : Option Axis) (z : State) : List Word :=
  (if z = projection.start ∧ d % 2 = 0 then [[]] else []) ++
  (axes p).bind fun a =>
    [1,2,3,4].bind fun k =>
      if _h : 0 < k ∧ k ≤ d then
        (List.range 4).bind fun r =>
          (letters k r).bind fun x =>
            (enumerate (d-k) (some a) (projection.undo a r z)).map (fun w => (a,x)::w)
      else []
termination_by d
decreasing_by omega

open Classical in
noncomputable def number (d : Nat) (p : Option Axis) (z : State) : Nat :=
  (if z = projection.start ∧ d % 2 = 0 then 1 else 0) +
  total (axes p) fun a =>
    total [1,2,3,4] fun k =>
      if _h : 0 < k ∧ k ≤ d then
        total (List.range 4) fun r =>
          (letters k r).length * number (d-k) (some a) (projection.undo a r z)
      else 0
termination_by d
decreasing_by omega

theorem counts (d : Nat) (p : Option Axis) (z : State) :
    (enumerate d p z).length = number d p z := by
  induction d using Nat.strongRecOn generalizing p z with
  | ind d ih =>
    rw [enumerate,number,List.length_append]
    congr 1
    · split <;> rfl
    · rw [bind_length]
      apply congrArg (total _)
      funext a
      rw [bind_length]
      apply congrArg (total _)
      funext k
      split
      · rw [bind_length]
        apply congrArg (total _)
        funext r
        rw [bind_length]
        simp only [List.length_map,total_const,ih (d-k) (by omega)]
      · rfl

theorem covers {w : Word} {d : Nat} {p : Option Axis}
    (hw : legal w) (hp : front p w) (hd : costQ w ≤ d) (he : costQ w % 2 = d % 2) :
    w ∈ enumerate d p (endpoint projection w) := by
  induction w generalizing d p with
  | nil =>
    rw [enumerate]
    apply List.mem_append_left
    simp [endpoint,←he,costQ]
  | cons ax w ih =>
    obtain ⟨a,x⟩ := ax
    obtain ⟨h0,hx,hf,hv⟩ := hw
    have hr := range hx h0
    rw [costQ] at hd he
    rw [enumerate,endpoint]
    apply List.mem_append_right
    apply List.mem_bind.mpr
    refine ⟨a,mem_axes.mpr hp,?_⟩
    apply List.mem_bind.mpr
    refine ⟨len x,?_,?_⟩
    · simp only [List.mem_cons,List.not_mem_nil,or_false]; omega
    rw [dif_pos (by omega)]
    apply List.mem_bind.mpr
    refine ⟨power x,List.mem_range.mpr (Nat.mod_lt _ (by decide)),?_⟩
    apply List.mem_bind.mpr
    refine ⟨x,by simp [letters,hx],?_⟩
    rw [projection.inv]
    apply List.mem_map_of_mem
    exact ih hv hf (by omega) (by omega)

def count36 := 516558309204839324658795491559030915072

structure Coloring where
  value : State → Bool
  start : value color = false
  flip : ∀ {s : State} {d : Nat}, Path d s → ∀ a : Axis, ∀ y ∈ gen,
    value (act a y s) = !value s

theorem color_path (c : Coloring) {s : State} {n : Nat} (h : Path n s) :
    (c.value s).toNat = n % 2 := by
  induction h with
  | start => rw [c.start]; rfl
  | @next n s h a y hy ih =>
    rw [c.flip h a y hy]
    cases hh : c.value s <;> rw [hh] at ih <;> simp at * <;> omega

theorem obstruction38 (c : Coloring) (xs : List State) (hs : xs.Nodup)
    (hc : ∀ x ∈ xs, (∃ n, Path n x) ∧ restrict x = target ∧ c.value x = false)
    (hp : population / 2 ≤ xs.length) (hn : number 36 none target = count36) :
    ∃ x, (∃ n, Path n x) ∧ ∀ d, Path d x → 38 ≤ d := by
  apply Classical.byContradiction
  intro h
  have hin : ∀ x ∈ xs, x ∈ (enumerate 36 none target).map (action .sstm).eval := by
    intro x hx
    obtain ⟨hr,ht,hsign⟩ := hc x hx
    have hex : ∃ d, Path d x ∧ d < 38 := by
      apply Classical.byContradiction
      intro hh
      exact h ⟨x,hr,fun d hd => Nat.le_of_not_gt (fun hlt => hh ⟨d,hd,hlt⟩)⟩
    obtain ⟨d,hd,hl⟩ := hex
    have he := color_path c hd
    rw [hsign] at he
    change 0 = d % 2 at he
    obtain ⟨w,hw,hwc,hwp,rfl⟩ := reduce hd
    change (action .sstm).project ((action .sstm).eval w) = target at ht
    rw [(action .sstm).compatible w hw] at ht
    rw [← ht]
    apply List.mem_map_of_mem
    exact covers hw (by cases w <;> simp [front]) (by omega) (by omega)
  have ha := pigeonhole hs hin
  rw [List.length_map,counts,hn] at ha
  have : count36 < population / 2 := by decide
  omega

end Blocks.Quarter
#print axioms Blocks.Quarter.rows
#print axioms Blocks.Quarter.reduce
#print axioms Blocks.Quarter.obstruction38
