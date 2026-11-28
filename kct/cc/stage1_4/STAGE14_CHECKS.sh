# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | STAGE14_CHECKS: kct_cc stage 1.4 - the argument door, one approved pair wide, with our own entry anchor (votes 13-A, 14-A) (host bash, A-41: EYES ONLY)
# Run from the hypervision root:  bash kct/cc/stage1_4/STAGE14_CHECKS.sh
# The stand-in pair (tests/standin/) is TEST EQUIPMENT: its approval is placed in a temporary copy of the menu, never in the trunk's.
D=kct/cc/stage1_4
K=./$D/kct_cc
S=$D/tests/standin
H=$(pwd)
T=$(mktemp -d) || exit 1
ck=0
bad=0
chk() { ck=$((ck + 1)); if [ "$2" -eq 0 ]; then echo "PASS $1"; else bad=$((bad + 1)); echo "FAILED $1 (code $2)"; fi; }
fsz() { [ "$(od -An -t u8 -j 96 -N 8 $1 | tr -d ' ')" = "$(wc -c < $1 | tr -d ' ')" ]; }
sed -n 3,2254p $D/kct_cc.c | cmp -s - <(head -n 2252 layer6_m2/M2.c); chk "P1 root property: kct_cc.c lines 3-2254 == M2.c lines 1-2252" $?
./layer6_m2/m2 < $D/kct_cc.c | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/a; e="${PIPESTATUS[*]}"; [ "$e" = "0 0 0" ] && cmp -s $T/a $D/kct_cc; chk "P2 m2 builds stage 1.4 == the shipped kct_cc ($e)" $?
"$K" $D/kct_cc.c 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/b; e="${PIPESTATUS[*]}"; [ "$e" = "0 0 0" ] && cmp -s $T/b $D/kct_cc; chk "P2 stage 1.4 builds itself == the shipped kct_cc ($e)" $?
fsz $D/kct_cc; chk "the shipped kct_cc's header size == its length" $?
cat $S/head.c $S/standin_args.c $S/driver_args.c > $T/prog.c
"$K" $T/prog.c 3>&- 5> $T/argc.m0 < /dev/null > /dev/null 2>/dev/null; r=$?; [ $r -eq 68 ]; chk "the stand-in pair in the trunk (not approved): $r (want 68)" $?
cmp -s $T/argc.m0 $S/approved_argc.m0; chk "pass 1: kct_argc's canonical text on fd 5 == tests/standin/approved_argc.m0" $?
R=$T/root
mkdir -p $R/kct && cp -r kct/menu kct/lib $R/kct/ && cp $S/approved_argc.m0 $R/kct/menu/kct_approved_argc.m0 && cp $S/kct_section_for_standin14.c $R/kct/menu/kct_master_definition_kct.c
(cd $R && "$H/$K" $T/prog.c 3>&- 6> $T/arg.m0 < /dev/null > /dev/null 2>/dev/null); r=$?; [ $r -eq 68 ]; chk "pass 2 (kct_argc approved, kct_arg not): $r (want 68)" $?
cmp -s $T/arg.m0 $S/approved_arg.m0; chk "pass 2: kct_arg's canonical text on fd 6 == tests/standin/approved_arg.m0" $?
cp $S/approved_arg.m0 $R/kct/menu/kct_approved_arg.m0
tb() { (cd $R && "$H/$K" "$1" 3>&- < /dev/null 2>/dev/null | "$H/layer5_m0/m0" | "$H/layer3_hex2_gen2/hex2_gen2" > $T/out; echo "${PIPESTATUS[*]}" > $T/e); e=$(cat $T/e); chmod +x $T/out; }
tc() { (cd $R && "$H/$K" "$1" 3>&- < /dev/null > /dev/null 2>/dev/null); echo $?; }
tb $T/prog.c; cp $T/out $T/pk; [ "$e" = "0 0 0" ]; chk "pass 3 (both approved, temporary tree): builds $e" $?
fsz $T/pk; chk "its header size == its length (the 39 + 17 bytes are right)" $?
(cd $T && exec -a probe ./pk "" "two words") > $T/ok.txt; r=$?; [ $r -eq 0 ] && cmp -s $T/ok.txt $S/expected_args.txt; chk "Astra's table, from main and three calls deep, == expected_args.txt (KCT)" $?
gcc -std=c99 -pedantic -Wall -Wextra -Werror -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -O0 -include kct/menu/kct_master_definition_sec1.c -include kct/menu/kct_master_definition_sec2.c -include kct/menu/kct_master_definition_kct.c $D/shim14.c $T/prog.c -o $T/pg 2>/dev/null; chk "the gcc witness (shim14) builds" $?
(cd $T && exec -a probe ./pg "" "two words") > $T/og.txt; r=$?; [ $r -eq 0 ] && cmp -s $T/og.txt $S/expected_args.txt && cmp -s $T/og.txt $T/ok.txt; chk "the gcc witness gives the same table, == KCT" $?
sed 's/^D2 ret=0 area=a500/D2 ret=0 area=a5a5/' $S/expected_args.txt > $T/neg.txt; cmp -s $T/ok.txt $T/neg.txt; r=$?; [ $r -ne 0 ]; chk "negative control: the empty argument's byte expected as A5 is caught" $?
printf '%s\n' 'long *sys_argp(void);' 'long main() {' '    long *p;' '    p = sys_argp();' '    return p[0];' '}' > $T/out1.c; r=$(tc $T/out1.c); [ "$r" = "68" ]; chk "sys_argp called from main: $r (want 68)" $?
sed 's/return -4105;/return -4104;/' $S/standin_args.c > $T/f.c; cat $S/head.c $T/f.c $S/driver_args.c > $T/forged.c; r=$(tc $T/forged.c); [ "$r" = "68" ]; chk "a forged kct_arg: $r (want 68)" $?
cat $S/head.c $S/standin_args.c $S/standin_args.c $S/driver_args.c > $T/twice.c; r=$(tc $T/twice.c); [ "$r" = "68" ]; chk "the pair defined twice: $r (want 68)" $?
(cd $T && ./pk) > /dev/null 2>&1; r=$?; [ $r -eq 0 ]; chk "the program runs with no arguments too (argc 1: every index past 0 refused, exit 0)" $?
(cd $R && "$H/$K" $T/prog.c 3>&- < /dev/null 2>/dev/null) > $T/pk.m0; grep -q '^\$rt_argvs %0$' $T/pk.m0 && grep -q '^:rt_argvs$' $T/pk.m0; chk "the anchor: the header's entry is \$rt_argvs and :rt_argvs is emitted" $?
A=kct/receipts/astra_round5
cat "$A/tools/head.c" kct/slice2/part_a/kct_read.c kct/slice2/part_a/kct_write.c kct/lib/kct_isspace.c "$A/atoms/kct_decimal_field.c" kct/receipts/gemini_round11/kct_fdinfo.c kct/receipts/astra_round12/kct_wc.c > $T/wc.c
./kct/cc/stage1_3/kct_cc $T/wc.c 3>&- < /dev/null > $T/wc13 2>/dev/null; "$K" $T/wc.c 3>&- < /dev/null > $T/wc14 2>/dev/null; cmp -s $T/wc13 $T/wc14; chk "the fstat door unchanged: wc v2 from stage 1.4 == from stage 1.3" $?
find kct layer6_m2 -name '*.c' -type f | LC_ALL=C sort > $T/list
same=0; diff=0; moved=""
while read f; do ./kct/cc/stage1_3/kct_cc "$f" 3>&- < /dev/null > $T/o13 2>/dev/null; e13=$?; "$K" "$f" 3>&- < /dev/null > $T/o14 2>/dev/null; e14=$?; if [ $e13 -eq 0 ] && [ $e14 -eq 0 ]; then if cmp -s $T/o13 $T/o14; then same=$((same + 1)); else diff=$((diff + 1)); fi; fi; [ $e13 -ne $e14 ] && moved="$moved $f:$e13>$e14"; done < $T/list
[ $diff -eq 0 ]; chk "P3 every trunk .c that both stages accept: stage 1.4 == stage 1.3 ($same byte-identical, $diff different)" $?
[ "$moved" = " kct/receipts/gemini_round15/kct_argc.c:68>0" ]; chk "P3 the one verdict that changes: Gemini's kct_argc.c - refused by 1.3 (no argument door there), ACCEPTED by 1.4 since K3's approval is installed ($moved )" $?
rm -rf "$T"
echo "VERDICT checks=$ck failed=$bad"
