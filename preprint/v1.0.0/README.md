# Candidate Lower Bounds and Conditional Upper Bounds on God's Number of the 4×4×4 Rubik's Cube

Chi-Hsuan Lee · Independent Researcher · 1.0.0 · 22 December 2026
Reserved DOI 10.5281/zenodo.25519972. Preprint prepared for author review.

Read paper.pdf first, then SUPPLEMENTARY.pdf for the target, multiplicities and stage assumptions. AUDIT.md distinguishes fresh runs from inherited evidence. The record concerns the ordinary visible cube up to proper rotations and maximum solving distance.

The lower-bound candidates are 33 SSTM, 30 BTM and 38 SSQTM. The upper bounds of 75 BQTM, 82 SSQTM and 85 OBQTM require external coverage and the finite checks described in the supplement. No priority or exact value is asserted.

Extract research-materials.zip first. Then extract verification.zip beside paper.tex to restore verification/ and follow REPRODUCIBILITY.md. The logs directory records this release review. The public source snapshot is https://github.com/0xseanlee/rubik-4x4-lower-bounds/tree/20f0fffc54a3a291a94f3f358d5bc8684c63ca84

The article uses XeLaTeX and BibTeX. Run sh build.sh from a working copy with P052, DejaVu Sans, DejaVu Sans Mono and Noto Serif CJK TC. The Chinese abstract also appears in the paper. Metadata is a review copy. Check identity, rights and the actual publication date before depositing.

For the full kit, run python3 zenodo_draft.py --offline before extracting research-materials.zip. With a local token at ~/.config/zenodo/token (mode 600), run python3 zenodo_draft.py to inspect the draft. Only --upload sends the two PDFs and research-materials.zip. Review the draft and rights separately. The tool has no publish action.
