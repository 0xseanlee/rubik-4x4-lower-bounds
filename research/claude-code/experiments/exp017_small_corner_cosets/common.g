# Enumerates subgroups H of the anchored corner group C = 3^6 : S_7 with pi(H) = P (one P per
# conjugacy class of subgroups of S_7), H meet K = T (every P-invariant subspace T of the twist group K),
# and H/T a complement of K/T in (K P)/T (one per class).  Writes those of index < BOUND.
pt := function(p,o) return 3*p+o+1; end;
mk := function(r,d) local pm,img,p,o; pm:=[]; for p in [0..6] do pm[r[p+1]+1]:=p; od; img:=[];
  for p in [0..6] do for o in [0..2] do img[pt(p,o)]:=pt(pm[p+1],(o+d[pm[p+1]+1]) mod 3); od; od; return PermList(img); end;
toRD := function(g) local r,d,p,q,pp; r:=[]; d:=[];
  for p in [0..6] do q:=pt(p,0)^g; pp:=QuoInt(q-1,3); r[pp+1]:=p; d[pp+1]:=(q-1) mod 3; od; return Concatenation(r,d); end;
z7 := [0,0,0,0,0,0,0];
Q := Group(mk([1,0,2,3,4,5,6],z7), mk([6,0,1,2,3,4,5],z7));
twv := function(i) local v; v:=[0,0,0,0,0,0,0]; v[i+1]:=1; v[7]:=2; return v; end;
tw := List([0..5], i->mk([0..6], twv(i)));
K := Group(tw); C := ClosureGroup(K,Q);
Print("size C ", Size(C), " K ", Size(K), " Q ", Size(Q), "\n");
pc := Pcgs(K);
vec := x -> List(ExponentsOfPcElement(pc,x), e->e*One(GF(3)));
elt := v -> Product([1..6], i-> pc[i]^IntFFE(v[i]));
