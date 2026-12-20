#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
python3 -B literal.py >"$tmp/first"
diff -u literal.txt "$tmp/first"
"${CXX:-g++}" -std=c++20 -Wall -Wextra -O3 -DLITERAL alternate.cpp -o "$tmp/second"
"$tmp/second" >"$tmp/log"
diff -u literal.txt "$tmp/log"
cat "$tmp/log"
