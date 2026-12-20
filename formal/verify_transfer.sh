#!/bin/sh
# Standalone upper implications, with no imported project build products.
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
export LEAN_PATH="$tmp"
lean --version > "$tmp/report"
for module in Half Stages Literal Transfer; do
    lean -o "$tmp/$module.olean" "$module.lean" >> "$tmp/report"
done
diff -u transfer.txt "$tmp/report"
cat "$tmp/report"
