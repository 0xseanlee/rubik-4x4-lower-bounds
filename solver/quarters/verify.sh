#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
build() {
    "${CXX:-g++}" -std=c++20 -O3 -Wall -Wextra "$1.cpp" -o "$tmp/$1"
}
build entry
build alternate
build scan
python3 -B entry.py >"$tmp/start"
"$tmp/entry" <"$tmp/start" >"$tmp/first"
diff -u entry.txt "$tmp/first"
"$tmp/alternate" >"$tmp/second"
diff -u entry.txt "$tmp/second"
python3 -B projection.py >"$tmp/projection"
"$tmp/scan" <"$tmp/projection" >"$tmp/third"
diff -u induced.txt "$tmp/third"
if test "$#" -gt 0; then
    build reference
    "$tmp/reference" "$1" >"$tmp/fourth"
    diff -u induced.txt "$tmp/fourth"
    echo "Matched independent search on Seth's regenerated tables."
fi
echo "Passed entry and induced graph checks."
