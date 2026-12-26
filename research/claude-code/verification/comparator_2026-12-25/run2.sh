#!/bin/bash
# usage: run2.sh <variant dir> [extra comparator flags...]
v=$1; shift
cd /home/ubuntu/cmp/$v || exit 9
ls -d .lake 2>/dev/null && echo "WARNING pre-existing .lake"
date -u +%FT%TZ
/usr/bin/time -v lake comparator --config=comparator.json "$@" > ../$v.out 2> ../$v.err
echo "exit=$?" | tee ../$v.exit
date -u +%FT%TZ
