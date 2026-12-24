#!/bin/bash
# run "$@" and report wall time and peak RSS (VmHWM) of the direct child, sampled every 0.2s
start=$(date +%s.%N); "$@" & pid=$!; peak=0
while kill -0 $pid 2>/dev/null; do h=$(awk '/VmHWM/{print $2}' /proc/$pid/status 2>/dev/null); [ -n "$h" ] && [ "$h" -gt "$peak" ] && peak=$h; sleep 0.2; done
wait $pid; rc=$?; end=$(date +%s.%N)
echo "rc=$rc wall=$(echo "$end - $start" | bc)s peakRSS_kB=$peak" >&2
