#!/bin/sh
set -eu
cd "$(dirname "$0")"
[ "$#" -eq 2 ] || { echo 'Expected absolute paths to bt50 and data.tar'; exit 2; }
bt=$1
archive=$2
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
test "$(sha256sum "$archive" | cut -d' ' -f1)" = 62afa30993ab3e08e517a43747df7ad21aead5fefa0697184cfdc2603f2b5d52
tar -xOf "$archive" ./phase1/bt_max_layer_ids.bin > "$tmp/ids"
tar -xOf "$archive" ./certs/bt10_certs.bin > "$tmp/certs"
python3 -B geometry10.py > "$tmp/input"
tail -54 "$tmp/input" | cmp - "$bt/artifacts/E017/cube3d_tables/r54/bt_moves_r54_cube3d.txt"
for name in index price referee; do
    "${CXX:-g++}" -O3 -mbmi2 -mpopcnt -std=c++20 -I "$bt/third_party/4x4x4-obtm-54-research/research/phase1" \
        "$name.cpp" -o "$tmp/$name"
done
"$tmp/index" "$tmp/ids" "$tmp/reps" <"$tmp/input" > "$tmp/a"
diff -u index.txt "$tmp/a"
"$tmp/price" "$tmp/ids" "$tmp/reps" "$tmp/certs" "$tmp/words10" <"$tmp/input" > "$tmp/b"
diff -u price.txt "$tmp/b"
"$tmp/referee" "$tmp/ids" "$tmp/reps" "$tmp/words10" > "$tmp/c"
diff -u referee.txt "$tmp/c"
here=$PWD
(cd "$tmp" && sha256sum -c "$here/hashes.sha256")
cat "$tmp/a" "$tmp/b" "$tmp/c"
python3 -B ../two/exception.py "$tmp/reps" "$tmp/words10" > "$tmp/profiles"
diff -u ../two/exception.txt "$tmp/profiles"
cat "$tmp/profiles"
