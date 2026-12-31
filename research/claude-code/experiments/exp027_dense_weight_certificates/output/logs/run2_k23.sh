#!/bin/bash
# all contact products of degree 1, 2, 3 (types sorted); each result file is written once
cd /tmp/claude-0/s/801774154586/scratchpad/p8
T=(cw dd cc wc1 wc2)
for a in 0 1 2 3 4; do f=out2/D35_${T[a]}.txt; [ -s $f ] || ./kdp2 types.bin 35 ${T[a]} > $f; done
for a in 0 1 2 3 4; do for b in $(seq $a 4); do f=out2/D35_${T[a]}_${T[b]}.txt; [ -s $f ] || ./kdp2 types.bin 35 ${T[a]} ${T[b]} > $f; done; done
echo "k2 done $(date -u)"
for a in 1 2 0 3 4; do for b in 1 2 0 3 4; do for c in 1 2 0 3 4; do
 [ $a -le $b ] && [ $b -le $c ] || continue
 f=out2/D35_${T[a]}_${T[b]}_${T[c]}.txt; [ -s $f ] && continue
 ./kdp2 types.bin 35 ${T[a]} ${T[b]} ${T[c]} > $f.tmp && mv $f.tmp $f; echo "$f $(tail -1 $f) $(date -u +%H:%M:%S)"
done; done; done
echo ALLDONE
