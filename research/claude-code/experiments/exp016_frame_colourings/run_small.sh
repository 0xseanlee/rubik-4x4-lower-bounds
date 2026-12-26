#!/bin/sh
# Re-runs every quotient of the table up to 6M classes (about 10 minutes on 4 cores).
set -eu
cd "$(dirname "$0")"
g++ -O3 -march=native -fopenmp -o qdp qdp.cpp
run() { echo "## frame $1 $2 $3 : $4"; ./qdp gen_OBTM.txt 35 $1 $2 $3 "$(python3 spec.py $5 $6 $7)" 2>&1; }
run 0 0 0 uniform                   aaaaaaaa -     aaaaaa
run 0 0 0 "1 wing"                  aaaaaaaa 0:w   aaaaaa
run 0 0 0 "2 wings as a set"        aaaaaaaa 0:w,1:w aaaaaa
run 0 0 0 "one centre colour"       aaaaaaaa -     abbbbb
run 0 0 0 "opposite pair merged"    aaaaaaaa -     aabbbb
run 0 0 0 "adjacent pair merged"    aaaaaaaa -     ababbb
run 0 0 0 "corner triple"           aaaaaaaa -     ababab
run 0 0 0 "x-,x+,y- vs rest"        aaaaaaaa -     aaabbb
run 0 0 1 "opposite pair x"         aaaaaaaa -     aabbbb
run 0 0 1 "opposite pair z"         aaaaaaaa -     bbbbaa
run 0 0 0 "wing 0 x one colour"     aaaaaaaa 0:w   abbbbb
for j in 1 2 8; do run 0 0 1 "extra wing $j x one colour" aaaaaaaa $j:w abbbbb; done
run 0 0 1 "opposite pair x, corner position 0" baaaaaaa - aabbbb
run 0 0 0 "2 labelled wings x one colour" aaaaaaaa 0:v,1:w abbbbb
