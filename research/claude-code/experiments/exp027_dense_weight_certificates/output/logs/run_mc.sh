#!/bin/bash
cd /tmp/claude-0/s/801774154586/scratchpad/p8
for s in 101 102 103 104 105 106 107 108 109 110; do OMP_NUM_THREADS=2 nice -n 15 ./sample_contacts sampler.bin 35 1000 $s h_1G_$s.bin; done; echo MCDONE
