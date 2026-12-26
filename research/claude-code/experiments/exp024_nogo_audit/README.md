# CLAUDE_EXP_024 — Programs for the audit of Gemini's Phase VI no-go claims

Text: `verification/CLAUDE_AUDIT_006_gemini_phase6_nogo.md`.

| program | what it checks |
|---|---|
| `sos_demo.py` | exact counterexample to the moment no-go; exact toy where a weight beats every pair quotient |
| `momdeg.py` | sufficient moment order for Poisson laws (260-digit arithmetic) |
| `audit_sep.py`, `lip.py` | exact counterexample to the separable-potential bound in BTM |
| `ohfix.py` | the 8 positions fixed by all 48 symmetries |
| `dp8.py` | independent reproduction of EXP39 (OBTM) |

The programs import `model.py` from `exp022_cold_set_statistics/`.
