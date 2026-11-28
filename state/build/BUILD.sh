# BUILD.sh - written by kct_cshell turn: the compiler chain twice per script (A and B); nothing here decides
"$K" < unit_fixture_steady.c > fixture_steady_a.m1 2> fixture_steady_a.lane.txt; echo $? > fixture_steady_a.lane.rc
"$M" < fixture_steady_a.m1 > fixture_steady_a.hex2 2> fixture_steady_a.m0.txt; echo $? > fixture_steady_a.m0.rc
"$H" < fixture_steady_a.hex2 > fixture_steady_a.elf 2> fixture_steady_a.hex2.txt; echo $? > fixture_steady_a.hex2.rc
"$K" < unit_fixture_steady.c > fixture_steady_b.m1 2> fixture_steady_b.lane.txt; echo $? > fixture_steady_b.lane.rc
"$M" < fixture_steady_b.m1 > fixture_steady_b.hex2 2> fixture_steady_b.m0.txt; echo $? > fixture_steady_b.m0.rc
"$H" < fixture_steady_b.hex2 > fixture_steady_b.elf 2> fixture_steady_b.hex2.txt; echo $? > fixture_steady_b.hex2.rc
"$K" < unit_fixture_broken.c > fixture_broken_a.m1 2> fixture_broken_a.lane.txt; echo $? > fixture_broken_a.lane.rc
"$M" < fixture_broken_a.m1 > fixture_broken_a.hex2 2> fixture_broken_a.m0.txt; echo $? > fixture_broken_a.m0.rc
"$H" < fixture_broken_a.hex2 > fixture_broken_a.elf 2> fixture_broken_a.hex2.txt; echo $? > fixture_broken_a.hex2.rc
"$K" < unit_fixture_broken.c > fixture_broken_b.m1 2> fixture_broken_b.lane.txt; echo $? > fixture_broken_b.lane.rc
"$M" < fixture_broken_b.m1 > fixture_broken_b.hex2 2> fixture_broken_b.m0.txt; echo $? > fixture_broken_b.m0.rc
"$H" < fixture_broken_b.hex2 > fixture_broken_b.elf 2> fixture_broken_b.hex2.txt; echo $? > fixture_broken_b.hex2.rc
