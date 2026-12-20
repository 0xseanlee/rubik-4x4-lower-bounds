# Equitable partition for the SSQTM recurrence

[quotient.cpp](quotient.cpp) proposes classes of pairs (u,i), a corner
state with a distinguished axis, by coordinate permutations and a sign
reflection followed by restoring the anchor. Correctness is independent
of this proposal. For every one of the 11,022,480 pairs the program
checks agreement within its class of the solved indicator, class of the
half-turn successor, unordered pair of quarter-turn successor classes,
and unordered pair of classes obtained by changing the axis. Multiplicity
is retained. Every table has equal coefficients at powers 1 and 3.
Induction in the displayed recurrence therefore gives identical values
on each class, starting with the solved indicator. The 232,212 classes suffice. For a
complete word the total is independent of the distinguished axis.
Aggregates weight each class by its size and divide by three, accounting
for all three axes per state. There is no further division by a symmetry
factor.
