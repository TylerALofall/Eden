# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | STAGE13_CHECKS: kct_cc stage 1.3 - the fstat door one atom wide (votes 6-A, 8-A, 9-A), #undef of a menu word refused (10-A) (host bash, A-41: EYES ONLY)
# Run from the hypervision root:  bash kct/cc/stage1_3/STAGE13_CHECKS.sh
# The stand-in atom (tests/standin/) is TEST EQUIPMENT: its approval is placed in a temporary copy of the menu, never in the trunk's (markup M3).
D=kct/cc/stage1_3
K=./$D/kct_cc
S=$D/tests/standin
H=$(pwd)
T=$(mktemp -d) || exit 1
ck=0
bad=0
chk() { ck=$((ck + 1)); if [ "$2" -eq 0 ]; then echo "PASS $1"; else bad=$((bad + 1)); echo "FAILED $1 (code $2)"; fi; }
build() { "$1" "$2" 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/out; e="${PIPESTATUS[*]}"; chmod +x $T/out; }
code() { "$K" "$1" 3>&- < /dev/null > /dev/null 2>/dev/null; echo $?; }
sed -n 3,2254p $D/kct_cc.c | cmp -s - <(head -n 2252 layer6_m2/M2.c); chk "P1 root property: kct_cc.c lines 3-2254 == M2.c lines 1-2252" $?
./layer6_m2/m2 < $D/kct_cc.c | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/a; e="${PIPESTATUS[*]}"; [ "$e" = "0 0 0" ] && cmp -s $T/a $D/kct_cc; chk "P2 m2 builds stage 1.3 == the shipped kct_cc ($e)" $?
build $K $D/kct_cc.c; [ "$e" = "0 0 0" ] && cmp -s $T/out $D/kct_cc; chk "P2 stage 1.3 builds itself == the shipped kct_cc ($e)" $?
for q in "kct/round7/probes/probe_fstat.c 68" "$D/probes/p_undef_menu.c 69" "$D/probes/p_redef_menu.c 67"; do set -- $q; r=$(code $1); [ "$r" = "$2" ]; chk "$1 exits $r (want $2)" $?; done
build $K $D/probes/p_undef_inactive.c; $T/out; r=$?; [ "$e $r" = "0 0 0 22" ]; chk "an #undef of a menu word inside #if 0 is not acted on: $e, returns $r (want 22)" $?
build $K $D/probes/p_undef_own.c; $T/out; r=$?; [ "$e $r" = "0 0 0 4" ]; chk "a program's own word keeps #undef: $e, returns $r (want 4)" $?
build $K kct/round6/probe_m2_4097.c; $T/out; r=$?; [ "$e $r" = "0 0 0 7" ]; chk "probe_m2_4097: $e, returns $r (want 7)" $?
build $K $D/probes/p_fnv_vector.c; $T/out; r=$?; [ "$e $r" = "0 0 0 0" ]; chk "the compiler's FNV-1a 64 loop gives the published foobar value 0x85944171f73967e8: $e, returns $r" $?
mkdir $T/nowhere; (cd $T/nowhere && "$H/$D/kct_cc" "$H/kct/round6/probe_m2_4097.c" 3>&- < /dev/null > /dev/null 2> $T/w.err); r=$?; [ $r -eq 66 ] && grep -q "run it from the hypervision folder" $T/w.err; chk "run from the wrong folder: exits $r and says where to stand" $?
cat $S/head.c $S/standin_atom.c $S/main_ok.c > $T/prog_ok.c
"$K" $T/prog_ok.c 3>&- 4> $T/canon.m0 < /dev/null > /dev/null 2>/dev/null; r=$?; [ $r -eq 68 ]; chk "the stand-in in the trunk (its text is not the approved one): exits $r (want 68)" $?
cmp -s $T/canon.m0 $S/approved_standin.m0; chk "its canonical text on fd 4 == tests/standin/approved_standin.m0" $?
R=$T/root
mkdir -p $R/kct && cp -r kct/menu kct/lib $R/kct/ && cp $S/approved_standin.m0 $R/kct/menu/kct_approved_fdinfo.m0 && cp $S/kct_section_for_standin.c $R/kct/menu/kct_master_definition_kct.c
tb() { (cd $R && "$H/$D/kct_cc" "$1" 3>&- < /dev/null 2>/dev/null | "$H/layer5_m0/m0" | "$H/layer3_hex2_gen2/hex2_gen2" > $T/out; echo "${PIPESTATUS[*]}" > $T/e); e=$(cat $T/e); chmod +x $T/out; }
tc() { (cd $R && "$H/$D/kct_cc" "$1" 3>&- < /dev/null > /dev/null 2>/dev/null); echo $?; }
head -c 258 /dev/zero | tr '\000' x > $T/f258.bin
: > $T/empty.bin
{ head -c 99 /dev/zero | tr '\000' 0; printf X; } > $T/f100.bin
six() { o=""; "$1" < $T/f258.bin > $T/x; o="$o $?:$(od -An -tx1 $T/x | tr -d ' \n')"; "$1" < $T/empty.bin > $T/x; o="$o $?:$(od -An -tx1 $T/x | tr -d ' \n')"; printf X | "$1" > $T/x; o="$o $?:$(od -An -tx1 $T/x | tr -d ' \n')"; "$1" < /dev/null > $T/x; o="$o $?:$(od -An -tx1 $T/x | tr -d ' \n')"; "$1" <&- > $T/x; o="$o $?:$(od -An -tx1 $T/x | tr -d ' \n')"; { dd bs=1 skip=99 count=0 2>/dev/null; "$1" > $T/x; } < $T/f100.bin; o="$o $?:$(od -An -tx1 $T/x | tr -d ' \n')"; echo "$o"; }
want=" 0:010201000000000000 0:010000000000000000 0:020000000000000000 0:030000000000000000 109: 0:016400000000000000"
tb $T/prog_ok.c; cp $T/out $T/prog; [ "$e" = "0 0 0" ]; chk "the stand-in approved in a temporary tree: builds $e" $?
got=$(six $T/prog); [ "$got" = "$want" ]; chk "Astra's six cases (258-byte file, empty file, pipe, /dev/null, closed fd, file at 99 of 100):$got" $?
gcc -std=c99 -pedantic -Wall -Wextra -Werror -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -O0 -include kct/menu/kct_master_definition_kct.c $D/shim13.c $T/prog_ok.c -o $T/progg 2>/dev/null; r=$?; [ $r -eq 0 ] && [ "$(six $T/progg)" = "$want" ]; chk "the gcc witness (shim13) gives the same six results" $?
cat $S/head.c $S/extra.c $S/standin_atom.c $S/main_ok.c > $T/p6.c; tb $T/p6.c; cp $T/out $T/p6; [ "$e" = "0 0 0" ] && [ "$(six $T/p6)" = "$want" ]; chk "P6 the same atom after two globals and a function: accepted, same six results" $?
cat $S/head.c $S/a_p7a.c $S/main_ok.c > $T/p7a.c; r=$(tc $T/p7a.c); [ "$r" = "68" ]; chk "P7 one return value changed: $r (want 68)" $?
cat $S/head.c $S/a_p7b.c $S/main_ok.c > $T/p7b.c; r=$(tc $T/p7b.c); [ "$r" = "68" ]; chk "P7 two branches swapped: $r (want 68)" $?
cat $S/head.c $S/a_c4a.c $S/main_ok.c > $T/c4a.c; r=$(tc $T/c4a.c); [ "$r" = "68" ]; chk "C4 a sys_read inside kct_fdinfo: $r (want 68)" $?
cat $S/head.c $S/extra.c $S/a_c4b.c $S/main_ok.c > $T/c4b.c; r=$(tc $T/c4b.c); [ "$r" = "68" ]; chk "C4 a helper call inside kct_fdinfo: $r (want 68)" $?
cat $S/head.c $S/a_c4c.c $S/main_ok.c > $T/c4c.c; r=$(tc $T/c4c.c); [ "$r" = "68" ]; chk "C4 a string inside kct_fdinfo: $r (want 68)" $?
{ cat $S/head.c; echo '#define sys_fstat sys_read'; cat $S/standin_atom.c $S/main_ok.c; } > $T/mac.c; r=$(tc $T/mac.c); [ "$r" = "68" ]; chk "a macro turning the fstat call into a read: $r (want 68)" $?
cat $S/head.c $S/standin_atom.c $S/standin_atom.c $S/main_ok.c > $T/two.c; r=$(tc $T/two.c); [ "$r" = "68" ]; chk "C2 kct_fdinfo defined twice: $r (want 68)" $?
printf '%s\n' 'long sys_foo(long a);' 'long main() {' '    return sys_foo(1);' '}' > $T/c1.c; r=$(tc $T/c1.c); [ "$r" = "68" ]; chk "C1 a system label no stage makes: $r (want 68)" $?
find kct layer6_m2 -name '*.c' -type f | LC_ALL=C sort > $T/list
same=0; diff=0; moved=""
while read f; do ./kct/cc/stage1_2/kct_cc "$f" 3>&- < /dev/null > $T/o12 2>/dev/null; e12=$?; "$K" "$f" 3>&- < /dev/null > $T/o13 2>/dev/null; e13=$?; if [ $e12 -eq 0 ] && [ $e13 -eq 0 ]; then if cmp -s $T/o12 $T/o13; then same=$((same + 1)); else diff=$((diff + 1)); fi; fi; if [ $e12 -eq 0 ] && [ $e13 -ne 0 ]; then moved="$moved $f:$e13"; fi; done < $T/list
[ $diff -eq 0 ]; chk "P3 every trunk .c accepted by stage 1.2 and 1.3: $same byte-identical, $diff different" $?
[ "$moved" = " $D/probes/p_undef_menu.c:69 $D/tests/standin/kct_section_for_standin.c:67 $D/tests/standin/standin_receipt_words.c:67 kct/cc/stage1_4/tests/standin/kct_section_for_standin14.c:67 kct/cc/stage1_4/tests/standin/standin_receipt_words.c:67 kct/receipts/gemini_round15/kct_argc.c:68 kct/round7/probes/probe_fstat.c:68" ]; chk "P3 accepted by 1.2, refused by 1.3: exactly the two probes, the four stand-in receipt files (stage 1.3's and 1.4's - each a second meaning for receipt words now installed in the menu), and Gemini's kct_argc.c, which calls sys_argp - a door stage 1.3 does not make, stage 1.4's ($moved )" $?
rm -rf "$T"
echo "VERDICT checks=$ck failed=$bad"
