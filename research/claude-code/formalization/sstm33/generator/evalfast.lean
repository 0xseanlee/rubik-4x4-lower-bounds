def cornerStepF (st : (Fin 7 → Fin 7) × (Fin 7 → Fin 3)) (a : Fin 3) :
    (Fin 7 → Fin 7) × (Fin 7 → Fin 3) :=
  (fun c => st.1 (genCPos a c), fun c => addMod3 (st.2 (genCPos a c)) (genCOri a c))

def evalCornerFastAux (st : (Fin 7 → Fin 7) × (Fin 7 → Fin 3)) :
    List (Fin 3 × Nat) → (Fin 7 → Fin 7) × (Fin 7 → Fin 3)
  | [] => st
  | (a, k) :: rest => evalCornerFastAux (iterateN (fun s => cornerStepF s a) k st) rest

def evalCornerFast (w : List (Fin 3 × Nat)) : (Fin 7 → Fin 7) × (Fin 7 → Fin 3) :=
  evalCornerFastAux (id, fun _ => 0) w

theorem cPos_cOri_pow_layerTurn3 {p : Perm} (hp : InAnchored p) (a : Fin 3) :
    ∀ (k : Nat) (st : (Fin 7 → Fin 7) × (Fin 7 → Fin 3)),
      (∀ c, cPos p c = st.1 c) → (∀ c, cOri p c = st.2 c) →
      (∀ c, cPos (p.comp ((layerTurn a 3).pow k)) c = (iterateN (fun s => cornerStepF s a) k st).1 c) ∧
      (∀ c, cOri (p.comp ((layerTurn a 3).pow k)) c = (iterateN (fun s => cornerStepF s a) k st).2 c) := by
  intro k
  induction k generalizing p with
  | zero =>
    intro st h1 h2
    rw [Perm.pow, Perm.comp_id (inAnchored_isCanon hp)]
    exact ⟨h1, h2⟩
  | succ m ih =>
    intro st h1 h2
    have hg := layerTurn3_inAnchored a
    rw [Perm.pow, ← Perm.comp_assoc]
    apply ih (inAnchored_comp hp hg) (cornerStepF st a)
    · intro c; rw [cPos_comp hp hg, cPos_layerTurn3, h1]; rfl
    · intro c; rw [cOri_comp hp hg, cPos_layerTurn3, cOri_layerTurn3, h2]; rfl

theorem evalCornerFast_spec (w : List (Fin 3 × Nat)) :
    (∀ c, cPos (evalCornerWordL w) c = (evalCornerFast w).1 c) ∧
    (∀ c, cOri (evalCornerWordL w) c = (evalCornerFast w).2 c) := by
  have haux : ∀ (l : List (Fin 3 × Nat)) (acc : Perm) (st : (Fin 7 → Fin 7) × (Fin 7 → Fin 3)),
      InAnchored acc → (∀ c, cPos acc c = st.1 c) → (∀ c, cOri acc c = st.2 c) →
      (∀ c, cPos (l.foldl (fun a ak => a.comp ((layerTurn ak.1 3).pow ak.2)) acc) c = (evalCornerFastAux st l).1 c) ∧
      (∀ c, cOri (l.foldl (fun a ak => a.comp ((layerTurn ak.1 3).pow ak.2)) acc) c = (evalCornerFastAux st l).2 c) := by
    intro l
    induction l with
    | nil => intro acc st _ h1 h2; exact ⟨h1, h2⟩
    | cons hd tl ih =>
      intro acc st hacc h1 h2
      have hpow := cPos_cOri_pow_layerTurn3 hacc hd.1 hd.2 st h1 h2
      exact ih _ _ (inAnchored_comp hacc (inAnchored_pow (layerTurn3_inAnchored hd.1) hd.2)) hpow.1 hpow.2
  have hid : (∀ c : Fin 7, cPos Perm.id c = c) ∧ (∀ c : Fin 7, cOri Perm.id c = 0) := by decide +kernel
  exact haux w Perm.id (id, fun _ => 0) InAnchored.id hid.1 hid.2
