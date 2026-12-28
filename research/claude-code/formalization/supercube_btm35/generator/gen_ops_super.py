# Generate Rubik4x4/SuperOps{a}.lean: the twist-step operators of Q5103Ops{a}.lean re-packed
# for slot width W33 (the slot-level masks bm*, the index maps f and their specs are reused).
import re, sys
SRC, DST, W = sys.argv[1], sys.argv[2], int(sys.argv[3])
S = 729
def spec(bm): return sum(((1 << W) - 1) << (i * W) for i in range(S) if (bm >> i) & 1)
for a in range(3):
    src = open(f"{SRC}/Rubik4x4/Q5103Ops{a}.lean").read()
    bms = {m.group(1): int(m.group(2), 16) for m in re.finditer(r"def (op_\d_\d_bm\d) : Nat := 0x([0-9a-f]+)", src)}
    ops = sorted(set(re.findall(r"theorem (op_\d_\d)_sound", src)))
    out = [f"import Rubik4x4.Q5103Ops{a}", "import Rubik4x4.FanoCoreB", "",
           "/-!", f"# Twist-step operators for axis {a}, packed with slot width `W33`",
           "", "Zero `sorry`, zero `admit`, zero `native_decide`.",
           f"The slot-level masks `op_{a}_*_bm*`, index maps `op_{a}_*_f` and their specifications are those of",
           f"`Q5103Ops{a}`; only the bit-level masks and shift amounts depend on the slot width.", "-/", "",
           "namespace Rubik4x4.KernelSuperBTM35", "open Rubik4x4 Rubik4x4.KernelSSQTM38", ""]
    comp = []
    for op in ops:
        m = re.search(rf"theorem {op}_sound[\s\S]*?exact (eval_shift5|eval_shift2_rl) \(W := W5103\) \(S := 729\) (\([^)]*\)(?: \([^)]*\))?)", src)
        kind, dpart = m.group(1), m.group(2)
        s = "s" + op  # sop_a_i
        if kind == "eval_shift5":
            d = int(re.search(r"\(d := (\d+)\)", dpart).group(1))
            ms = [spec(bms[f"{op}_bm{i}"]) for i in range(5)]
            for i in range(5): out.append(f"def {s}_m{i} : Nat := 0x{ms[i]:x}")
            out.append(f"def {s} (x : Nat) : Nat :=\n  ((x &&& {s}_m0) >>> {2*d*W}) + ((x &&& {s}_m1) >>> {d*W}) + (x &&& {s}_m2) + ((x &&& {s}_m3) <<< {d*W}) + ((x &&& {s}_m4) <<< {2*d*W})")
            for i in range(5):
                out.append(f"theorem {s}_hm{i} : {s}_m{i} = specMaskFast W33 729 (bitPred {op}_bm{i}) := by decide +kernel")
            out.append(f"""theorem {s}_sound (x : Nat) :
    {s} x < 2 ^ (729 * W33) ∧
    ∀ j, j < 729 → getSlot W33 ({s} x) j = getSlot W33 x ({op}_f j) := by
  exact eval_shift5 (W := W33) (S := 729) (d := {d}) (by decide)
    (bitPred {op}_bm0) (bitPred {op}_bm1) (bitPred {op}_bm2) (bitPred {op}_bm3) (bitPred {op}_bm4)
    {op}_f {s}_hm0 {s}_hm1 {s}_hm2 {s}_hm3 {s}_hm4
    (fun i hi h => {op}_hb3 ⟨i, hi⟩ h) (fun i hi h => {op}_hb4 ⟨i, hi⟩ h) {op}_hspec x
""")
        else:
            d0 = int(re.search(r"\(d0 := (\d+)\)", dpart).group(1)); d1 = int(re.search(r"\(d1 := (\d+)\)", dpart).group(1))
            ms = [spec(bms[f"{op}_bm{i}"]) for i in range(2)]
            for i in range(2): out.append(f"def {s}_m{i} : Nat := 0x{ms[i]:x}")
            out.append(f"def {s} (x : Nat) : Nat :=\n  ((x &&& {s}_m0) >>> {d0*W}) + ((x &&& {s}_m1) <<< {d1*W})")
            for i in range(2):
                out.append(f"theorem {s}_hm{i} : {s}_m{i} = specMaskFast W33 729 (bitPred {op}_bm{i}) := by decide +kernel")
            out.append(f"""theorem {s}_sound (x : Nat) :
    {s} x < 2 ^ (729 * W33) ∧
    ∀ j, j < 729 → getSlot W33 ({s} x) j = getSlot W33 x ({op}_f j) := by
  have h := eval_shift2_rl (W := W33) (S := 729) (d0 := {d0}) (d1 := {d1}) (by decide)
    (bitPred {op}_bm0) (bitPred {op}_bm1) {op}_f {s}_hm0 {s}_hm1
    (fun i hi h => {op}_hb1 ⟨i, hi⟩ h) {op}_hspec x
  exact h
""")
    # twStep composition: copy from source
    tw = re.search(rf"def twStep{a} \(x : Nat\) : Nat := (.*)", src).group(1)
    stw = re.sub(r"op_", "sop_", tw)
    out.append(f"def twStepS{a} (x : Nat) : Nat := {stw}\n")
    # soundness: mirror the source proof with renamed lemmas
    proof = re.search(rf"(theorem twStep{a}_sound[\s\S]*?)\n\n", src + "\n\n").group(1)
    proof = proof.replace(f"twStep{a}_sound", f"twStepS{a}_sound").replace(f"twStep{a} x", f"twStepS{a} x").replace("W5103", "W33")
    proof = re.sub(r"\bop_(\d_\d)_sound", r"sop_\1_sound", proof).replace(f"unfold twStep{a}", f"unfold twStepS{a}")
    out.append(proof + "\n")
    out.append("end Rubik4x4.KernelSuperBTM35\n")
    open(f"{DST}/Rubik4x4/SuperOps{a}.lean", "w").write("\n".join(out))
    print(a, ops, len("\n".join(out)))
