# Rigorous per-element lower bound on canonical words of cost <=35 reaching g, d(g)=d:
# geodesic v (last axis a) followed by p r_xy p^-1 with p's first axis != a  (exactly 2/3 of A_m by symmetry),
# or by r alone with first axis != a (4 of the 6 ordered pairs). Distinct (p,r) give distinct words.
s=[0,9,27,27];D=35
E=[0]*(D+1)
for n in range(1,D+1):
    tot=s[n] if n<=3 else 0
    for j in (1,2,3):
        if n-j>=1: tot+=s[j]*2*E[n-j]
    E[n]=tot
A=[1]+[3*E[n] for n in range(1,D+1)]
def S(d):
    M=(35-d-6)//2
    if M<0: return 1
    return 4+ (4*sum(A[m] for m in range(1,M+1)))//3   # 2*(2/3)A_m, exact since 3|A_m for m>=1
Fix=162*264539520*459270
Tq=264539520*459270
for d in (4,5,7,8,9,10,11): print("d=%2d  S(d) >= %d  (%.3e)"%(d,S(d),S(d)))
# octant-rigid lifts: W ~ G_cor, the lift of each sigma-fixed corner state is sigma-fixed with d = corner distance
dist={4:2,5:2,7:1,8:18,9:46,10:82,11:10}   # Gemini EXP26A distribution of the 161 non-identity fixed corner states
tot=sum(c*S(d) for d,c in dist.items())
print("sum over the 161 non-identity W-lifts: %.4e"%tot)
print("Fix\\{e}: Burnside 3(|Fix|-1) = %.4e ; uniform share 2.2571|Fix| = %.4e ; slack = %.4e"%(3*(Fix-1),2.2571142498*Fix,(3-2.2571142498)*Fix))
print("T_q* (|T|=%d): slack (3-2.2571)|T| = %.4e ; one W-lift at d=10: %.4e = %.2f%% of slack"%(Tq,(3-2.2571142498)*Tq,S(10),100*S(10)/((3-2.2571142498)*Tq)))
