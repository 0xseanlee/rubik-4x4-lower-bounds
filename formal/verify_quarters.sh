#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
export LEAN_PATH="$tmp"
lean --version >"$tmp/out"
python3 -B slot_certificate.py | diff -u Slots.lean -
for name in Blocks Axis Bound Action Inputs Runs Geometry Endpoint Quarter Odd FullFiber Slots Sign Generators; do
    lean -o "$tmp/$name.olean" "$name.lean" >>"$tmp/out"
done
diff -u quarters.txt "$tmp/out"
cat "$tmp/out"
