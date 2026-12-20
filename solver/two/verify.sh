#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for name in close check; do
    "${CXX:-g++}" -std=c++20 -O3 -Wall -Wextra "$name.cpp" -o "$tmp/$name"
done
python3 -B ../ten/geometry10.py >"$tmp/data"
"$tmp/close" <"$tmp/data" >"$tmp/table"
test "$(sha256sum "$tmp/table" | cut -d' ' -f1)" = 897da62aa49283f01b20e48d5d74620cdec94df3b4343701f07120fe0eac7d2d
"$tmp/check" <"$tmp/table" >"$tmp/labels"
diff -u labels.txt "$tmp/labels"
cat "$tmp/labels"
