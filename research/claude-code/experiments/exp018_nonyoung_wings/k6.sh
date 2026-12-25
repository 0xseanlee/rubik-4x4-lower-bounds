#!/bin/bash
G=gen_OBTM.txt; W="0 1 2 4 16 20"
run(){ echo "$1 $(OMP_NUM_THREADS=1 ./qwing $G 35 0 0 0 "$W" "$2" 2>/dev/null | grep -o 'classes [0-9]* reached\|min/mean [0-9.]*\|RATIO.*' | tr '\n' ' ')"; }
run "PGL25(6pat)" "1 2 3 4 0 5;0 2 4 1 3 5;5 4 2 3 1 0" > k6_a.txt &
run "S5xS1(6pat)" "1 0 2 3 4 5;1 2 3 4 0 5" > k6_b.txt &
wait
run "S2wrS3(15pat,dedges)" "1 0 2 3 4 5;2 3 0 1 4 5;2 3 4 5 0 1" > k6_c.txt &
run "S4xS2(15pat)" "1 0 2 3 4 5;1 2 3 0 4 5;0 1 2 3 5 4" > k6_d.txt &
wait
cat k6_?.txt > k6_all.txt
