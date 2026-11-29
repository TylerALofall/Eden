# BUILD.sh - written by kct_cshell turn: the compiler chain twice per script (A and B); nothing here decides
"$K" < kct/lib/kct_sub_px_peak_decay.c > /dev/null 2> px_peak_decay.source.txt; echo $? > px_peak_decay.source.rc
"$K" < unit_px_peak_decay.c > px_peak_decay_a.m1 2> px_peak_decay_a.lane.txt; echo $? > px_peak_decay_a.lane.rc
"$M" < px_peak_decay_a.m1 > px_peak_decay_a.hex2 2> px_peak_decay_a.m0.txt; echo $? > px_peak_decay_a.m0.rc
"$H" < px_peak_decay_a.hex2 > px_peak_decay_a.elf 2> px_peak_decay_a.hex2.txt; echo $? > px_peak_decay_a.hex2.rc
"$K" < unit_px_peak_decay.c > px_peak_decay_b.m1 2> px_peak_decay_b.lane.txt; echo $? > px_peak_decay_b.lane.rc
"$M" < px_peak_decay_b.m1 > px_peak_decay_b.hex2 2> px_peak_decay_b.m0.txt; echo $? > px_peak_decay_b.m0.rc
"$H" < px_peak_decay_b.hex2 > px_peak_decay_b.elf 2> px_peak_decay_b.hex2.txt; echo $? > px_peak_decay_b.hex2.rc
