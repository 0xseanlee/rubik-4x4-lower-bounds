# All subgroups H of C = 3^6:S_7 of index < BOUND, up to conjugacy (possibly with repetitions):
#  P  : one representative per class of subgroups of S_7 (twist-free copy Q);
#  T  : H meet K, one P-invariant subspace per orbit of N_Q(P);
#  H/T: one complement of K/T in KP/T per class.
# Output blocks: "H <name> index i", generator lines of H, then "N" lines (generators of N_C(H)).
Read("common.g");
out := OUTFILE; PrintTo(out, "");
ccs := ConjugacyClassesSubgroups(Q); n := 0; nsub := 0;
row := g -> JoinStringsWithSeparator(List(toRD(g),String)," ");
if not IsBound(PARTS) then PARTS:=1; PART:=0; fi;       # split the classes of P over PARTS processes
Print("orders of P: ", List(ccs, c->Size(Representative(c))), "\n");
for ci in Filtered([1..Length(ccs)], i-> i mod PARTS = PART) do
  P := Representative(ccs[ci]); gP := SmallGeneratingSet(P);
  if IsBound(SKIPTRIVIAL) and Size(P)=1 then Print("trivial P skipped (its indices are 5040*3^k)\n"); continue; fi;
  if Length(gP)=0 then M := GModuleByMats([], 6, GF(3)); else
    M := GModuleByMats(List(gP, g-> List(pc, b-> vec(b^g))), GF(3)); fi;
  all := MTX.BasesSubmodules(M); nsub := nsub + Length(all);
  if ci=1 then Print("subspaces for trivial P: ", Length(all), " (expected 56632)\n"); fi;
  NP := Normalizer(Q,P); gN := GeneratorsOfGroup(NP);
  A := Group(Concatenation([IdentityMat(6,GF(3))], List(gN, g-> List(pc, b-> vec(b^g)))));
  for dT in [0..6] do
    if Index(Q,P)*3^(6-dT) < BOUND then
      if dT=0 then reps := [[]]; else
        S := Set(List(Filtered(all, B->Length(B)=dT), B-> Immutable(TriangulizedMat(B))));
        reps := List(OrbitsDomain(A, S, OnSubspacesByCanonicalBasis), o->o[1]); fi;
      GP := ClosureGroup(K,P);
      for B in reps do
        T := Subgroup(C, Concatenation([One(C)], List(B, elt)));
        hom := NaturalHomomorphismByNormalSubgroup(GP,T);
        comps := ComplementClassesRepresentatives(Image(hom), Image(hom,K));
        for cj in [1..Length(comps)] do
          H := PreImage(hom, comps[cj]); n := n+1; N := Normalizer(C,H);
          AppendTo(out, "H P", ci, "|", Size(P), ",t", dT, ",c", cj, "/", Length(comps), " index ", Index(C,H), "\n");
          for g in SmallGeneratingSet(H) do AppendTo(out, row(g), "\n"); od;
          for g in SmallGeneratingSet(N) do AppendTo(out, "N ", row(g), "\n"); od;
        od;
      od;
    fi;
  od;
od;
Print("classes of P: ", Length(ccs), "  submodules: ", nsub, "  candidates ", n, "\n"); QUIT;
