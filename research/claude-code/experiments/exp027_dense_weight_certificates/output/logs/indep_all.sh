#!/bin/bash
cd /home/user/rubik-4x4-lower-bounds/research/claude-code/experiments/exp027_dense_weight_certificates
O=/tmp/claude-0/s/801774154586/scratchpad/p8/out2
printf '%s\n' "cw dd" "cw cc" "cw wc1" "cw wc2" "dd dd" "dd cc" "dd wc2" "cc cc" "cc wc1" "cc wc2" "wc1 wc1" "wc2 wc2" | OMP_NUM_THREADS=1 OPENBLAS_NUM_THREADS=1 xargs -P 2 -L 1 python3 indep_check.py $O
echo INDEPDONE
