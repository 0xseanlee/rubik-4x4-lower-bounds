#!/bin/sh
set -eu
cd "$(dirname "$0")"
export LC_ALL=C
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
mode=${1:-quick}
if [ "$#" -gt 0 ]; then shift; fi
quick() {
    sha256sum -c --quiet QUARTER-SHA256SUMS
    python3 -B experiments/quarter/check.py
    python3 -B solver/generators.py > "$tmp/generators"
    diff -u experiments/results/generators.txt "$tmp/generators"
    python3 -B solver/bt49/tail/check.py
    python3 -B solver/bt49/tail/stickers.py
    python3 -B solver/eight/finish.py
}
lower() {
    sh experiments/quarter/verify.sh
}
upper() {
    sh solver/quarters/literal.sh
    sh solver/quarters/verify.sh
    sh solver/two/verify.sh
    sh solver/eight/verify.sh
    node solver/transfer/literal.js > "$tmp/literal"
    diff -u solver/transfer/literal.txt "$tmp/literal"
    sh solver/transfer/verify.sh 9
    sh solver/transfer/verify.sh 10
    node solver/transfer/wide.js > "$tmp/wide"
    diff -u solver/transfer/wide.txt "$tmp/wide"
}
formal() {
    sh formal/verify_quarters.sh
    sh formal/verify_transfer.sh
}
quick
case "$mode" in
    quick) ;;
    lower) lower ;;
    upper) upper ;;
    formal) formal ;;
    list) sh solver/ten/reproduce.sh "$@" ;;
    all) lower; upper; formal; sh solver/ten/reproduce.sh "$@" ;;
    *) echo 'Choose quick, lower, upper, formal, list or all' >&2; exit 2 ;;
esac
printf 'Quarter-turn verification passed (%s)\n' "$mode"
