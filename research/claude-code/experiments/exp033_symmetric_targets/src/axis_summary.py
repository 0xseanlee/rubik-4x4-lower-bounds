import json
P=json.load(open('jyj_pats.json')); low=json.load(open('jyj_low.json'))
print('409 centre-axis patterns of the 1340 contact-free positions J*Y*J (both J-parts nontrivial). Relative density of the words of cost <= 35 on the pattern: meet in the middle, 6e7 first parts x 1.2e6 second parts, one standard error.')
for d,e,p,n,w in low: print('%.4f +- %.4f %s positions %d words %.3e'%(d,e,p,n,w))
