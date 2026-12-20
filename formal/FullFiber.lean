import Quarter

namespace Blocks.Quarter
open Geometry

theorem inner_keeps (s : State) : restrict (act 0 4 s) = restrict s := by
  rw [on_corners]
  change act 0 0 (restrict s) = restrict s
  exact act_zero _ _

theorem inner_inverse (s : State) : act 0 12 (act 0 4 s) = s := by
  rw [← act_sum]
  change act 0 0 s = s
  exact act_zero _ _

-- Cover the whole fiber by the even word list together with its
-- image under the inverse inner turn, without counting a sign class.
theorem full38 (c : Coloring) (xs : List State) (hs : xs.Nodup)
    (hc : ∀ x ∈ xs, (∃ n, Path n x) ∧ restrict x = target)
    (hp : population ≤ xs.length) (hn : number 36 none target = count36) :
    ∃ x, (∃ n, Path n x) ∧ restrict x = target ∧ ∀ d, Path d x → 38 ≤ d := by
  apply Classical.byContradiction
  intro h
  let ys := (enumerate 36 none target).map (action .sstm).eval
  have claim (x : State) (hr : ∃ n, Path n x) (ht : restrict x = target)
      (hsign : c.value x = false) : x ∈ ys := by
    have hex : ∃ d, Path d x ∧ d < 38 := by
      apply Classical.byContradiction
      intro hh
      exact h ⟨x,hr,ht,fun d hd => Nat.le_of_not_gt (fun hlt => hh ⟨d,hd,hlt⟩)⟩
    obtain ⟨d,hd,hl⟩ := hex
    have he := color_path c hd
    rw [hsign] at he
    change 0 = d % 2 at he
    obtain ⟨w,hw,hwc,hwp,rfl⟩ := reduce hd
    change (action .sstm).project ((action .sstm).eval w) = target at ht
    rw [(action .sstm).compatible w hw] at ht
    dsimp only [ys]
    rw [← ht]
    apply List.mem_map_of_mem
    exact covers hw (by cases w <;> simp [front]) (by omega) (by omega)
  have sub : ∀ x ∈ xs, x ∈ ys ++ ys.map (act 0 12) := by
    intro x hx
    obtain ⟨hr,ht⟩ := hc x hx
    cases he : c.value x with
    | false => exact List.mem_append_left _ (claim x hr ht he)
    | true =>
      obtain ⟨n,hw⟩ := hr
      have hg : 4 ∈ gen := by decide
      have hy := claim (act 0 4 x) ⟨n+1,Path.next hw 0 hg⟩
        ((inner_keeps _).trans ht) (by rw [c.flip hw 0 4 hg,he]; rfl)
      apply List.mem_append_right
      exact List.mem_map.mpr ⟨_,hy,inner_inverse x⟩
  have ha := pigeonhole hs sub
  rw [List.length_append,List.length_map] at ha
  dsimp only [ys] at ha
  simp only [List.length_map,counts,hn] at ha
  have : count36 + count36 < population := by decide
  omega
end Blocks.Quarter
#print axioms Blocks.Quarter.full38
