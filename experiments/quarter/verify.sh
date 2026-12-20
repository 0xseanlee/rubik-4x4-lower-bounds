#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
dir=$(mktemp -d ./experiments/run.XXXXXXXX)
trap 'rm -rf "$dir"' EXIT
for src in runs/quotient quarter/split; do
    "${CXX:-g++}" -std=c++17 -O3 -Wall -Wextra "experiments/$src.cpp" -o "$dir/${src#*/}"
done
"$dir/quotient" > "$dir/graph"
python3 experiments/quarter/even.py < "$dir/graph" > "$dir/even.txt"
"$dir/split" > "$dir/split-quarter.txt"
diff -u experiments/results/even.txt "$dir/even.txt"
diff -u experiments/results/split-quarter.txt "$dir/split-quarter.txt"
python3 -B experiments/quarter/check.py "$dir"
