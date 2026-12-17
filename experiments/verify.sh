#!/bin/sh
# Run from anywhere in the checkout. Requires a C++17 compiler with uint128.
set -eu
cd "$(dirname "$0")/.."
dir=$(mktemp -d ./experiments/run.XXXXXXXX)
trap 'rm -rf "$dir"' EXIT
for src in census independent/meet; do
    "${CXX:-g++}" -std=c++17 -Wall -Wextra -O3 "experiments/$src.cpp" -o "$dir/${src##*/}"
done
"$dir/census" >"$dir/census.txt"
"$dir/meet" >"$dir/meet.txt"
"$dir/meet" --extra >"$dir/extra.txt"
for file in census meet extra; do
    diff -u "experiments/results/$file.txt" "$dir/$file.txt"
done
python3 experiments/compare.py "$dir"
