# Lean checks for the conditional quarter-turn upper bounds

From the repository root, run `sh formal/verify_transfer.sh`. This
standalone replay needs the official Lean 4.12.0 Linux build, POSIX
shell and diff. The toolchain file selects that Lean version with
elan. Four modules compile from source in dependency order, using
a temporary directory for build products. The script checks the
version line and every reported axiom against [transfer.txt](transfer.txt).
Only `propext` and `Quot.sound` occur in those reports.

## Meaning of the conclusions

[Half.lean](Half.lean) takes an alphabet A of actions on a type X.
For the cube application, X consists of legal states with proper
frame changes free. Use the indicated interval family for A. Each
word acts on a specified input via `play`. A half turn costs two
and a quarter turn costs one. `Solve A solved n` means that **every**
input has a word of price at most n taking it to the solved set.

[Transfer.lean](Transfer.lean) also proves `Half.Transfer.quarterOnly`.
If each legal half turn acts as the square of a legal quarter turn,
the weighted conclusion yields a word with only quarter turns and
the same length bound. Physically the square uses the same interval.
The theorem `expand` preserves the action on every initial state.

## Assumptions and stage boundaries

Here F is the literal first-stage target, E is the admissible signed
entry and T is legal 3×3 collapse. These predicates, the state type
and the legal actions are parameters. The external finish premise
`Finishes` is a 26-quarter solution from every T. At the terminal
stage, S denotes the allowed H3 words. In the stated application
H3 permits all halves of the family and the outer quarters on the
two nondistinguished axes. [Stages.lean](Stages.lean) defines
`Uniform` for a length guarantee from every E and `Last` for the
finite shortening lemma when at most one quarter occurs in S.

[Literal.lean](Literal.lean) proves `Half.Literal.blocks75`.
Its cover hypothesis combines the first-stage list and earlier
coverage with the checked price or exceptional profile of each row.
Its remaining inputs are the two-quarter shortening to F at price
13, signed entry from every F at price 8, terminal shortening at
price 23, terminal coverage from every E by a price-23 word or a
stage word of length at most 14, and the 26-quarter finish. It
derives the price sum 15 + 8 + 26 + 26.

The following declarations are in `Half.Transfer`.

| Result | First-stage premise | Two-quarter price to F | Price F to E | H3 length from E | Last price | Total |
|---|---|---:|---:|---:|---:|---:|
| `slices82` | F within 11 SSTM | 16 | 9 | 15 | 26 | 19 + 9 + 28 + 26 |
| `wide85` | F within 11 OBTM or E within 16 OBTM | 18 | 10 | 16 | 27 | 29 + 30 + 26 |

The first-stage premise is universal over inputs. In the outer-block
case the chosen alternative may depend on the input. `wide85` also
uses E ⊆ F. When the entrance to E has at most two quarter turns,
`wideEntry` uses this inclusion and the shortening lemma, then
applies the cut guarantee at the new endpoint. The certificate
hypothesis `Two` applies with any number of halves. The lemma
`two_of_labels` derives it from coverage by bounded labels, a
target test at label zero and cost descent at each positive label.
For both rows, whenever a prefix changes, the proof selects the
continuation from the actual resulting state.

`slices82Unrestricted` and `wide85Unrestricted` permit the same
terminal length limits in the full physical alphabet under an
additional conversion premise. `Convert` requires that for each
E-to-T word with at most one quarter, the same input admits a word
in S reaching T with at most one quarter. Here S may be taken to
allow quarters on any outer face since `Last` is needed only in
that case. The converted word has no required length bound. The
one-quarter shortening lemma is applied to it. The physical
justification of this conversion, including wing parity and the
interpretation of complementary outer blocks, is external to Lean.

The proofs check word composition, endpoint changes, descent and
price implications. Neither the large enumerations nor the external
4×4 coverage claims nor the 3×3 diameter theorem are certified by
these modules. All remain explicit inputs to the application.
