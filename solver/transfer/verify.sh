#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
limit=${1:-9}
python3 -B variants.py "$limit" "$tmp/src"
for i in paths replay peel; do
    "${CXX:-g++}" -std=c++20 -O3 -Wall -Wextra "$tmp/src/$i.cpp" -o "$tmp/$i"
done
python3 -B ../eight/fixed.py > "$tmp/moves"
python3 -B "$tmp/src/sticker.py" > "$tmp/sticker"
"$tmp/paths" "$tmp/w-" < "$tmp/moves" > "$tmp/paths.txt"
diff -u "paths$limit.txt" "$tmp/paths.txt"
"$tmp/replay" "$tmp/w-" "$tmp/c-" < "$tmp/sticker" > "$tmp/replay.txt"
cat "$tmp/replay.txt"
run_filter() {
    "$tmp/$1" "$tmp/c-15" "$tmp/c-51" "$tmp/c-60" "$tmp/c-90" "$tmp/c-102" "$tmp/c-105" > "$tmp/$1.txt"
    cat "$tmp/$1.txt"
}
run_filter peel
diff -u "replay$limit.txt" "$tmp/replay.txt"
diff -u "peel$limit.txt" "$tmp/peel.txt"
if test "$#" -gt 1; then
    "${CXX:-g++}" -std=c++20 -pthread -O3 -I "$2/src/e014" "$tmp/src/external.cpp" -o "$tmp/external"
    run_filter external
fi
