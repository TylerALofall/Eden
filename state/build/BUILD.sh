# BUILD.sh - written by kct_cshell turn: the compiler chain twice per script (A and B); nothing here decides
"$K" < kct/lib/kct_sub_caliper.c > /dev/null 2> caliper.source.txt; echo $? > caliper.source.rc
"$K" < unit_caliper.c > caliper_a.m1 2> caliper_a.lane.txt; echo $? > caliper_a.lane.rc
"$M" < caliper_a.m1 > caliper_a.hex2 2> caliper_a.m0.txt; echo $? > caliper_a.m0.rc
"$H" < caliper_a.hex2 > caliper_a.elf 2> caliper_a.hex2.txt; echo $? > caliper_a.hex2.rc
"$K" < unit_caliper.c > caliper_b.m1 2> caliper_b.lane.txt; echo $? > caliper_b.lane.rc
"$M" < caliper_b.m1 > caliper_b.hex2 2> caliper_b.m0.txt; echo $? > caliper_b.m0.rc
"$H" < caliper_b.hex2 > caliper_b.elf 2> caliper_b.hex2.txt; echo $? > caliper_b.hex2.rc
"$K" < kct/lib/kct_sub_lamp_glow.c > /dev/null 2> lamp_glow.source.txt; echo $? > lamp_glow.source.rc
"$K" < unit_lamp_glow.c > lamp_glow_a.m1 2> lamp_glow_a.lane.txt; echo $? > lamp_glow_a.lane.rc
"$M" < lamp_glow_a.m1 > lamp_glow_a.hex2 2> lamp_glow_a.m0.txt; echo $? > lamp_glow_a.m0.rc
"$H" < lamp_glow_a.hex2 > lamp_glow_a.elf 2> lamp_glow_a.hex2.txt; echo $? > lamp_glow_a.hex2.rc
"$K" < unit_lamp_glow.c > lamp_glow_b.m1 2> lamp_glow_b.lane.txt; echo $? > lamp_glow_b.lane.rc
"$M" < lamp_glow_b.m1 > lamp_glow_b.hex2 2> lamp_glow_b.m0.txt; echo $? > lamp_glow_b.m0.rc
"$H" < lamp_glow_b.hex2 > lamp_glow_b.elf 2> lamp_glow_b.hex2.txt; echo $? > lamp_glow_b.hex2.rc
