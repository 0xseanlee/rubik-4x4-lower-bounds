#!/bin/bash
# usage: rsswatch.sh LIMIT_KB cmd...   runs cmd, kills its process tree if total RSS exceeds LIMIT_KB
LIM=$1; shift
"$@" &
P=$!
MAX=0
while kill -0 $P 2>/dev/null; do
  R=$(ps -o rss= --ppid $P -p $P 2>/dev/null | awk '{s+=$1} END {print s+0}')
  # include grandchildren
  for c in $(pgrep -P $P); do R=$((R + $(ps -o rss= --ppid $c 2>/dev/null | awk '{s+=$1} END {print s+0}'))); done
  [ "$R" -gt "$MAX" ] && MAX=$R
  if [ "$R" -gt "$LIM" ]; then echo "RSSWATCH: killing at ${R} kB"; pkill -9 -P $P; kill -9 $P; for c in $(pgrep -P $P); do pkill -9 -P $c; done; fi
  sleep 1
done
wait $P; E=$?
echo "RSSWATCH: exit $E maxrss ${MAX} kB"
