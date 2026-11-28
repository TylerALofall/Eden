# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | GAUNTLET_CHECKS: the cutter kct_split v1 (plan step P3) - built by stage 1.5 from the trunk, judged by its tests (host bash, A-41: EYES ONLY - records exit codes, decides nothing)
# Run from the hypervision root:  bash kct/gauntlet/GAUNTLET_CHECKS.sh
K=./kct/cc/stage1_5/kct_cc
G=kct/gauntlet
T=$(mktemp -d) || exit 1
ck=0
bad=0
chk() { ck=$((ck + 1)); if [ "$2" -eq 0 ]; then echo "PASS $1"; else bad=$((bad + 1)); echo "FAILED $1 (code $2)"; fi; }
fsz() { [ "$(od -An -t u8 -j 96 -N 8 $1 | tr -d ' ')" = "$(wc -c < $1 | tr -d ' ')" ]; }
cat kct/receipts/astra_round5/tools/head.c kct/slice2/part_a_v2/kct_read.c kct/slice2/part_a_v2/kct_write.c $G/kct_split.c > $T/j.c
"$K" $T/j.c 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/ks; e="${PIPESTATUS[*]}"; chmod +x $T/ks
[ "$e" = "0 0 0" ] && fsz $T/ks; chk "kct_split = Astra's tool header + kct_read v2 + kct_write v2 + kct_split.c, built by stage 1.5 from the trunk ($e), header size == length" $?
[ "$(./kct/kct_bytes < $G/kct_split.c | grep -c 'COUNT NONASCII 0\|COUNT TRAILWS 0\|COUNT CONTROL 0')" = "3" ]; chk "kct_split.c is 7-bit, with no trailing spaces and no control bytes" $?
for t in t1_cases t2_macro_lines; do
  $T/ks < $G/tests/$t.c > $T/$t.idx; r=$?; [ $r -eq 0 ] && cmp -s $T/$t.idx $G/tests/$t.idx; chk "$t: exit $r, its index == the stored tests/$t.idx" $?
  [ "$(LC_ALL=C awk -v size=$(wc -c < $G/tests/$t.c) -f $G/tools/check_tile.awk $G/tests/$t.c $T/$t.idx | cut -d' ' -f1)" = "OK" ]; chk "$t: the records tile the file - offsets, lengths, lines, every directive record starts with # (tools/check_tile.awk)" $?
done
sed 's/^5 SPACE 87 1 /5 SPACE 88 1 /' $G/tests/t1_cases.idx > $T/b1
sed 's/^16 TYPE 183 31 11 11 /16 TYPE 183 31 10 11 /' $G/tests/t1_cases.idx > $T/b2
sed 's/^8 MACRO 105 36 /8 MACRO 104 37 /; s/^7 SPACE 104 1 /7 SPACE 104 0 /' $G/tests/t1_cases.idx > $T/b3
n=0; for b in b1 b2 b3; do LC_ALL=C awk -v size=$(wc -c < $G/tests/t1_cases.c) -f $G/tools/check_tile.awk $G/tests/t1_cases.c $T/$b | grep -q '^BAD' && n=$((n + 1)); done
[ $n -eq 3 ]; chk "the tile checker refuses three planted errors (a moved offset, a wrong line, a zero length): $n of 3" $?
gcc -std=c99 -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -O0 -c -o $T/shim.o layer6_m2/tests/shim.c 2>/dev/null && gcc -std=c99 -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -O0 -Wall -Wextra -Werror -c -o $T/j.o $T/j.c && gcc -nostdlib -static -no-pie -o $T/kg $T/shim.o $T/j.o; r=$?
[ $r -eq 0 ] && $T/kg < $G/tests/t1_cases.c | cmp -s - $T/t1_cases.idx && $T/kg < $G/tests/t2_macro_lines.c | cmp -s - $T/t2_macro_lines.idx; chk "the gcc+shim twin (A-22 test equipment) builds under -Wall -Wextra -Werror ($r) and gives the same two indexes" $?
$T/ks < $G/tests/t1_cases.c | cmp -s - $T/t1_cases.idx; chk "run twice: identical" $?
head -c 1048560 /dev/zero | tr '\000' 'x' > $T/big; $T/ks < $T/big > $T/big.idx; r=$?; [ $r -eq 1 ] && ! grep -q '^TOTAL' $T/big.idx; chk "an input of 1048560 bytes is refused: status 1, no TOTAL line (exit $r)" $?
printf '#if A\nint x;\n' > $T/unb.c; $T/ks < $T/unb.c > $T/unb.idx; r=$?; [ $r -eq 2 ] && ! grep -q '^TOTAL' $T/unb.idx; chk "an #if with no #endif is refused: status 2, no TOTAL line (exit $r)" $?
rm -rf "$T"
echo "VERDICT checks=$ck failed=$bad"
