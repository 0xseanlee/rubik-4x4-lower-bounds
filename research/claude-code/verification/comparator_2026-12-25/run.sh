#!/bin/bash
# usage: run.sh <variant dir>
cd /home/ubuntu/cmp/$1 || exit 9
ls -d .lake 2>/dev/null && echo "WARNING pre-existing .lake"
date -u +%FT%TZ
/usr/bin/time -v lake comparator --config=comparator.json --paranoid > ../$1.out 2> ../$1.err
echo "exit=$?" | tee ../$1.exit
date -u +%FT%TZ
