# BUILD.sh - written by kct_cshell turn: the compiler chain twice per script (A and B); nothing here decides
"$K" < kct/lib/kct_sub_px_edge_strength.c > /dev/null 2> px_edge_strength.source.txt; echo $? > px_edge_strength.source.rc
"$K" < unit_px_edge_strength.c > px_edge_strength_a.m1 2> px_edge_strength_a.lane.txt; echo $? > px_edge_strength_a.lane.rc
"$M" < px_edge_strength_a.m1 > px_edge_strength_a.hex2 2> px_edge_strength_a.m0.txt; echo $? > px_edge_strength_a.m0.rc
"$H" < px_edge_strength_a.hex2 > px_edge_strength_a.elf 2> px_edge_strength_a.hex2.txt; echo $? > px_edge_strength_a.hex2.rc
"$K" < unit_px_edge_strength.c > px_edge_strength_b.m1 2> px_edge_strength_b.lane.txt; echo $? > px_edge_strength_b.lane.rc
"$M" < px_edge_strength_b.m1 > px_edge_strength_b.hex2 2> px_edge_strength_b.m0.txt; echo $? > px_edge_strength_b.m0.rc
"$H" < px_edge_strength_b.hex2 > px_edge_strength_b.elf 2> px_edge_strength_b.hex2.txt; echo $? > px_edge_strength_b.hex2.rc
