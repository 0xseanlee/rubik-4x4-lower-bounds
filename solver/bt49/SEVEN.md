# Signed cuts and legal stage entry

Use [Seth's corrected definitions](README.md), §§4–8, and require
the even partner permutation at entry. In our coordinates 0 through
3 the distinguished axis of the standard entry is x. Choose LOW as
the 12-slot orbit of one wing under all half turns and the outer
quarter turns about y and z. The other choice complements the cut.
At entry, the centers of each color axis are on its own two faces.
The positive x color occupies one of 12 allowed four-subsets.
They are the orbit of the solved x color under those same moves.
The other two positive colors may each occupy any four-subset of
their own eight slots. This agrees with the cited 29400 center keys.
In fact 12·70²·2/4 = 29400, accounting for the pairing parity bit
and the four diagonal changes of color frame. Each diagonal relabeling
fixes the parity bit and acts freely on these center choices. See
also the direct orbit check in [projection.py](../quarters/projection.py)
for the smaller subgroup. For a lower bound on entry it suffices that
these center conditions are necessary.

For the wings use the pairing of slots by identical home edge.
An admissible cut selects one endpoint of every pair. Order each
pair with its selected endpoint first and concatenate the 12 blocks.
Block order is immaterial to parity. The bit of the cut is the
sign of this list relative to the analogous solved LOW-first list.
A permutation of slots toggles the bit by its sign. Complementing
the cut preserves the bit. Thus there are 1024 bit-zero cuts up to
complement. In an entry frame the cut must be LOW and have bit zero,
and the wing permutation must be even. These suffice: the bit is
the sign of the permutation pairing HIGH edges to LOW edges, so even
wing parity also implies an even number of interchanged home sides,
as in Seth's Bridge 1. Whole rotations have even wing parity.
