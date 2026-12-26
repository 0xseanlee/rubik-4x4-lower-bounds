# Subgroups H = T of the twist group (trivial permutation part) with index 5040*3^(6-d) < BOUND:
# one T per S_7-orbit of d-dimensional subspaces of K.  Same output format as subgroups.g.
Read("common.g");
out := OUTFILE; PrintTo(out, ""); n := 0;
row := g -> JoinStringsWithSeparator(List(toRD(g),String)," ");
V := GF(3)^6; A := Group(List(GeneratorsOfGroup(Q), g-> List(pc, b-> vec(b^g))));
for dT in [0..6] do
  if 5040*3^(6-dT) < BOUND then
    S := List(AsList(Subspaces(V,dT)), s-> Immutable(TriangulizedMat(BasisVectors(Basis(s)))));
    if dT=0 then reps := [[]]; else reps := List(OrbitsDomain(A, S, OnSubspacesByCanonicalBasis), o->o[1]); fi;
    Print("dim ", dT, ": ", Length(reps), " orbits\n");
    for B in reps do
      H := Subgroup(C, Concatenation([One(C)], List(B, elt))); n := n+1; N := Normalizer(C,H);
      AppendTo(out, "H P1|1,t", dT, ",c1/1,orbit", n, " index ", Index(C,H), "\n");
      for g in SmallGeneratingSet(H) do AppendTo(out, row(g), "\n"); od;
      for g in SmallGeneratingSet(N) do AppendTo(out, "N ", row(g), "\n"); od;
    od;
  fi;
od;
Print("candidates ", n, "\n"); QUIT;
