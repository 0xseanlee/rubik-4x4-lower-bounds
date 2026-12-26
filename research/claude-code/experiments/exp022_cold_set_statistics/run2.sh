cd /tmp/claude-0/s/801774154586/scratchpad/p7
for i in 1 2 3 4 5; do ./mcF 100000000 $((200+i)) 0 35 energy_D35.bin o t2_w$i.f32 -0.75 >> t2.log 2>&1; ./mcF 100000000 $((300+i)) 1 35 energy_D35.bin o t2_u$i.f32 -0.75 >> t2.log 2>&1; done; echo done >> t2.log
