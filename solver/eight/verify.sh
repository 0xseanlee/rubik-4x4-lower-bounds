#!/bin/sh
set -eu
cd "$(dirname "$0")"
here=$PWD
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
build() {
    name=$1
    shift
    "${CXX:-g++}" -std=c++20 -O3 -Wall -Wextra "$name.cpp" "$@" -o "$tmp/$name"
}
build paths
build replay
build peel
python3 -B fixed.py > "$tmp/geometry"
python3 -B sticker.py > "$tmp/check"
"$tmp/paths" "$tmp/w-" < "$tmp/geometry" > "$tmp/paths.log"
diff -u paths.txt "$tmp/paths.log"
"$tmp/replay" "$tmp/w-" "$tmp/price-" < "$tmp/check" > "$tmp/replay.log"
diff -u replay.txt "$tmp/replay.log"
(cd "$tmp" && sha256sum -c "$here/tables.sha256")
run() {
    "$tmp/$1" "$tmp/price-15" "$tmp/price-51" "$tmp/price-60" "$tmp/price-90" \
      "$tmp/price-102" "$tmp/price-105" > "$tmp/$1.log"
    diff -u "$1.txt" "$tmp/$1.log"
    cat "$tmp/$1.log"
}
run peel
if test "$#" -gt 0; then
    build external -pthread -I "$1/src/e014"
    run external
fi
python3 -B ../bt49/tail/check.py
python3 -B ../bt49/tail/stickers.py
python3 -B finish.py
