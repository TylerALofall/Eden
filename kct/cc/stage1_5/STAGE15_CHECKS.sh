# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | STAGE15_CHECKS: kct_cc stage 1.5 - no dead code (the Architect's rule; design note N1 N2 N4 and ADDENDA 1-4, review 16-B) (host bash, A-41: EYES ONLY)
# Run from the hypervision root:  bash kct/cc/stage1_5/STAGE15_CHECKS.sh
# Every program here is built from the trunk with the installed approvals; stage 1.4 is the comparison.
D=kct/cc/stage1_5
K=./$D/kct_cc
K4=./kct/cc/stage1_4/kct_cc
P=$D/tests
G=kct/receipts/gemini_round15
X=kct/cc/stage1_4/tests/standin
B=kct/receipts/astra_round11/R18_Astra_Blind
T=$(mktemp -d) || exit 1
ck=0
bad=0
chk() { ck=$((ck + 1)); if [ "$2" -eq 0 ]; then echo "PASS $1"; else bad=$((bad + 1)); echo "FAILED $1 (code $2)"; fi; }
fsz() { [ "$(od -An -t u8 -j 96 -N 8 $1 | tr -d ' ')" = "$(wc -c < $1 | tr -d ' ')" ]; }
sz() { wc -c < $1 | tr -d ' '; }
bld() { "$1" "$2" 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > "$3"; e="${PIPESTATUS[*]}"; chmod +x "$3"; }
tc() { "$K" "$1" 3>&- < /dev/null > /dev/null 2>/dev/null; echo $?; }
sed -n 3,2254p $D/kct_cc.c | cmp -s - <(head -n 2252 layer6_m2/M2.c); chk "P1 root property: kct_cc.c lines 3-2254 == M2.c lines 1-2252" $?
./layer6_m2/m2 < $D/kct_cc.c | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/a; e="${PIPESTATUS[*]}"; [ "$e" = "0 0 0" ] && cmp -s $T/a $D/kct_cc; chk "P2 m2 builds stage 1.5 == the shipped kct_cc ($e)" $?
bld $K $D/kct_cc.c $T/b; [ "$e" = "0 0 0" ] && cmp -s $T/b $D/kct_cc; chk "P2 stage 1.5 builds itself == the shipped kct_cc ($e)" $?
fsz $D/kct_cc; chk "the shipped kct_cc's header size == its length" $?
"$K" $D/kct_cc.c 3>&- < /dev/null > $T/s15.m0 2>/dev/null; "$K4" $D/kct_cc.c 3>&- < /dev/null > $T/s14.m0 2>/dev/null; cmp -s $T/s14.m0 $T/s15.m0; chk "P3 kct_cc.c calls all five helpers and has no door: stage 1.5's M0 == stage 1.4's, byte for byte" $?
bld $K $P/none.c $T/n5; e5=$e; bld $K4 $P/none.c $T/n4; $T/n5; r=$?; "$K" $P/none.c 3>&- < /dev/null 2>/dev/null > $T/n5.m0; [ "$e5" = "0 0 0" ] && fsz $T/n5 && [ $(( $(sz $T/n4) - $(sz $T/n5) )) -eq 107 ] && [ $r -eq 3 ] && ! grep -q '^:sys_' $T/n5.m0; chk "N2 a program that calls no helper: builds, header == length, 107 bytes smaller than 1.4's (all five blanked), exit 3 as before, no helper label left" $?
bld $K $P/hello.c $T/h5; e5=$e; bld $K4 $P/hello.c $T/h4; o=$($T/h5); r=$?; [ "$e5" = "0 0 0" ] && fsz $T/h5 && [ $(( $(sz $T/h4) - $(sz $T/h5) )) -eq 82 ] && [ $r -eq 0 ] && [ "$o" = "hello" ]; chk "N2 a program that calls only sys_write: 82 bytes smaller (107 - 25), prints hello, header == length" $?
bld $K $P/rwx.c $T/x5; e5=$e; bld $K4 $P/rwx.c $T/x4; o=$(printf abc | $T/x5); r=$?; [ "$e5" = "0 0 0" ] && fsz $T/x5 && [ $(( $(sz $T/x4) - $(sz $T/x5) )) -eq 42 ] && [ $r -eq 9 ] && [ "$o" = "abc" ]; chk "N2 read, write and exit called: 42 bytes smaller (open 25 + close 17), copies abc, exit 9, header == length" $?
cat $B/head.c kct/receipts/gemini_round11/kct_fdinfo.c $B/driver.c > $T/fd.c
"$K" $T/fd.c 3>&- 4> $T/fd4.m0 < /dev/null 2>/dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/fd; e="${PIPESTATUS[*]}"; chmod +x $T/fd; [ "$e" = "0 0 0" ] && fsz $T/fd; chk "Astra's fdinfo driver + Gemini's installed kct_fdinfo build from the trunk ($e), header == length" $?
cmp -s $T/fd4.m0 kct/menu/kct_approved_fdinfo.m0 && cmp -s $T/fd4.m0 kct/round11/approval_candidate/kct_approved_fdinfo.m0; chk "P6 fd 4 == the STORED pre-1.5 approved text (kct/menu and the round 11 candidate), byte for byte" $?
bash $B/run.sh $T/fd $T/r11 > /dev/null 2>&1; chk "Astra's 11 blind cases pass on the stage 1.5 build" $?
cat $X/head.c $G/kct_argc.c $G/kct_arg.c $X/driver_args.c > $T/arg.c
"$K" $T/arg.c 3>&- 5> $T/fd5.m0 6> $T/fd6.m0 < /dev/null 2>/dev/null > $T/arg.m0; e1=$?; ./layer5_m0/m0 < $T/arg.m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/pk; e="$e1 ${PIPESTATUS[*]}"; chmod +x $T/pk; [ "$e" = "0 0 0" ] && fsz $T/pk; chk "Gemini's installed argument pair + Astra's table driver build from the trunk ($e), header == length" $?
cmp -s $T/fd5.m0 kct/menu/kct_approved_argc.m0 && cmp -s $T/fd5.m0 kct/round15/approval_candidate/kct_approved_argc.m0 && cmp -s $T/fd6.m0 kct/menu/kct_approved_arg.m0 && cmp -s $T/fd6.m0 kct/round15/approval_candidate/kct_approved_arg.m0; chk "P6 fd 5 and fd 6 == the STORED pre-1.5 approved texts (kct/menu and the round 15 candidates), byte for byte" $?
(cd $T && exec -a probe ./pk "" "two words") > $T/ok.txt; r=$?; (cd $T && ./pk) > /dev/null 2>&1; r0=$?; [ $r -eq 0 ] && [ $r0 -eq 0 ] && cmp -s $T/ok.txt $X/expected_args.txt; chk "P5 Astra's table, from main and three calls deep == expected_args.txt; with no arguments exit 0" $?
[ "$(grep -c '^\$rt_start %0$' $T/arg.m0)" = "1" ] && [ "$(grep -c '^:rt_start$' $T/arg.m0)" = "1" ] && [ "$(grep -A1 '^:rt_start$' $T/arg.m0 | tail -1)" = "31 ed" ] && ! grep -q rt_argvs $T/arg.m0; chk "N1 one entry: the header names \$rt_start, the one :rt_start begins with 31 ed (zero rbp), no second entry anywhere" $?
sed 's/^D2 ret=0 area=a500/D2 ret=0 area=a5a5/' $X/expected_args.txt > $T/neg.txt; cmp -s $T/ok.txt $T/neg.txt; r=$?; [ $r -ne 0 ]; chk "negative control: the empty argument's byte expected as A5 is caught" $?
printf '%s\n' 'long *sys_argp(void);' 'long main() {' '    long *p;' '    p = sys_argp();' '    return p[0];' '}' > $T/out1.c; r=$(tc $T/out1.c); [ "$r" = "68" ]; chk "sys_argp called from main: $r (want 68)" $?
sed 's/return -4105;/return -4104;/' $G/kct_arg.c > $T/f.c; cat $X/head.c $G/kct_argc.c $T/f.c $X/driver_args.c > $T/forged.c; "$K" $T/forged.c 3>&- 5> $T/ff5.m0 < /dev/null > /dev/null 2>/dev/null; r=$?; [ $r -eq 68 ] && cmp -s $T/ff5.m0 kct/menu/kct_approved_argc.m0; chk "a forged kct_arg: $r (want 68), kct_argc's approved text still on fd 5 - the check order unchanged" $?
cat $X/head.c $G/kct_argc.c $G/kct_arg.c $G/kct_arg.c $X/driver_args.c > $T/twice.c; r=$(tc $T/twice.c); [ "$r" = "68" ]; chk "kct_arg defined twice: $r (want 68)" $?
printf '%s\n' 'long sys_foo(long a);' 'long main() {' '    return sys_foo(1);' '}' > $T/c1.c; printf '%s\n' 'long sys_exit_group(long a);' 'long main() {' '    return sys_exit_group(1);' '}' > $T/c1b.c; r=$(tc $T/c1.c); r2=$(tc $T/c1b.c); [ "$r $r2" = "68 68" ]; chk "C1 a system label no stage makes: $r; a longer name that starts with a helper's (sys_exit_group): $r2 - whole labels only (Gemini's note) (want 68 68)" $?
r1=$(tc kct/round7/probes/probe_fstat.c); r2=$(tc kct/cc/stage1_3/probes/p_undef_menu.c); r3=$(tc kct/cc/stage1_3/probes/p_redef_menu.c); [ "$r1 $r2 $r3" = "68 69 67" ]; chk "the old refusals stand: probe_fstat $r1, #undef of a menu word $r2, a second meaning $r3 (want 68 69 67)" $?
find kct layer6_m2 -name '*.c' -type f | LC_ALL=C sort > $T/list
stub=$(printf ':rt_argvs\n31 ed\ncall_rel32 @fn_main\nmov_rdi_rax\nmov_eax_imm32 %%60\nsyscall\n')
same=0; front=0; door=0; moved=""; odd=""
while read f; do "$K4" "$f" 3>&- < /dev/null > $T/o14 2>/dev/null; e4=$?; "$K" "$f" 3>&- < /dev/null > $T/o15 2>/dev/null; e5=$?; [ $e4 -ne $e5 ] && moved="$moved $f:$e4>$e5"; if [ $e4 -eq 0 ] && [ $e5 -eq 0 ]; then if cmp -s $T/o14 $T/o15; then same=$((same + 1)); else fe=$(( $(grep -b -m1 '^:sys_exit$' $T/o14 | cut -d: -f1) + 78 )); if grep -q -e '^:fn_kct_argc$' -e '^:fn_kct_arg$' $T/o15; then door=$((door + 1)); l5=$(sz $T/o15); [ "$(tail -c +$((l5 + 1)) $T/o14)" = "$stub" ] || odd="$odd $f(tail)"; head -c $l5 $T/o14 > $T/o14h; mv $T/o14h $T/o14; else front=$((front + 1)); [ $(sz $T/o14) -eq $(sz $T/o15) ] || odd="$odd $f(length)"; n=$(cmp -l $T/o14 $T/o15 | awk '$3 != 40 && ($3 < 60 || $3 > 71) {n++} END {print n+0}'); [ "$n" = "0" ] || odd="$odd $f(byte)"; fi; n=$(cmp -l $T/o14 $T/o15 | awk -v fe=$fe '$1 > fe {n++} END {print n+0}'); [ "$n" = "0" ] || odd="$odd $f(outside)"; fi; fi; done < $T/list
[ -z "$moved" ]; chk "P3 every trunk .c gets the same verdict from stage 1.4 and 1.5 ($moved )" $?
[ -z "$odd" ]; chk "P3 every output both accept: $same byte-identical; $front differ only inside the fixed front, by spaces (blanked helpers) and size digits; $door with the argument door differ only there and by 1.4's 74-character stub at the end ($odd )" $?
rm -rf "$T"
echo "VERDICT checks=$ck failed=$bad"
