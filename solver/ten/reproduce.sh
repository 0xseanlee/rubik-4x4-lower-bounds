#!/bin/sh
set -eu
cd "$(dirname "$0")"
here=$PWD
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
if [ "$#" -eq 0 ]; then
    base=https://raw.githubusercontent.com/rawcache/gn4x4/ede374f48e0bb4963eb4aec4aebf6c094d097a7d/bt/bt50
    for path in third_party/4x4x4-obtm-54-research/research/phase1/full_orbit_index.cpp artifacts/E017/cube3d_tables/r54/bt_moves_r54_cube3d.txt; do
        mkdir -p "$tmp/bt/$(dirname "$path")"
        curl --fail --location --retry 2 "$base/$path" -o "$tmp/bt/$path"
    done
    curl --fail --location --retry 2 https://github.com/rawcache/gn4x4/releases/download/bt50-v1.0/bt50_zenodo_v1.tar -o "$tmp/data.tar"
elif [ "$#" -eq 2 ]; then
    ln -s "$1" "$tmp/bt"
    ln -s "$2" "$tmp/data.tar"
else
    echo "Expected no arguments or absolute paths to bt50 and the archive" >&2
    exit 2
fi
(cd "$tmp" && sha256sum -c "$here/inputs.sha256")
sh verify.sh "$tmp/bt" "$tmp/data.tar"
