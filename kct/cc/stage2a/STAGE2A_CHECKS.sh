# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | STAGE2A_CHECKS: kct_cc stage 2A - function-like macros inside #if (C99 6.10.3), a CANDIDATE beside the installed compiler (design note kct/cc/stage2a/STAGE2A_DESIGN_NOTE.txt) (host bash, A-41: EYES ONLY)
# Run from the hypervision root:  bash kct/cc/stage2a/STAGE2A_CHECKS.sh
# Stage 1.5 is the reference; GNU cpp (gcc -E) is the outside oracle - its check reports NOT RUN on a bench without gcc.
D=kct/cc/stage2a
K=./$D/kct_cc
K5=./kct/cc/stage1_5/kct_cc
P=$D/tests
E=$P/EXPECTED.txt
T=$(mktemp -d) || exit 1
ck=0
bad=0
chk() { ck=$((ck + 1)); if [ "$2" -eq 0 ]; then echo "PASS $1"; else bad=$((bad + 1)); echo "FAILED $1 (code $2)"; fi; }
want() { grep "^$1 |" $E | sed -E 's/^[^|]*\| (exit|refused) ([0-9]+) .*/\2/'; }
sed -n 3,2254p $D/kct_cc.c | cmp -s - <(head -n 2252 layer6_m2/M2.c); chk "P1 root property: kct_cc.c lines 3-2254 == M2.c lines 1-2252" $?
./layer6_m2/m2 < $D/kct_cc.c | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/a; e="${PIPESTATUS[*]}"; [ "$e" = "0 0 0" ] && cmp -s $T/a $D/kct_cc; chk "P2 m2 builds stage 2A == the shipped kct_cc ($e)" $?
"$K" $D/kct_cc.c 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/b; e="${PIPESTATUS[*]}"; [ "$e" = "0 0 0" ] && cmp -s $T/b $D/kct_cc; chk "P2 stage 2A builds itself == the shipped kct_cc ($e)" $?
[ "$(od -An -t u8 -j 96 -N 8 $D/kct_cc | tr -d ' ')" = "$(wc -c < $D/kct_cc | tr -d ' ')" ]; chk "the shipped kct_cc's header size == its length" $?
n=0; odd=""
for f in $P/p*.c; do b=$(basename $f .c); w=$(want $b); "$K" $f 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 2>/dev/null | ./layer3_hex2_gen2/hex2_gen2 > $T/$b 2>/dev/null; e="${PIPESTATUS[*]}"; chmod +x $T/$b; $T/$b; r=$?; n=$((n + 1)); { [ "$e" = "0 0 0" ] && [ "$r" = "$w" ]; } || odd="$odd $b:$e:$r/$w"; done
[ -z "$odd" ]; chk "P5 the $n accepted probes build and exit with GCC's codes (EXPECTED.txt) ($odd )" $?
if command -v gcc > /dev/null 2>&1; then
  n=0; odd=""
  for f in $P/p*.c; do b=$(basename $f .c); "$K" $f 3>&- < /dev/null > $T/$b.k 2>/dev/null; SOURCE_DATE_EPOCH=0 gcc -E -P -undef -nostdinc -std=c99 -ffreestanding -funsigned-char -D__x86_64__=1 -D__LP64__=1 $f > $T/$b.i 2>/dev/null; "$K5" $T/$b.i 3>&- < /dev/null > $T/$b.g 2>/dev/null; n=$((n + 1)); cmp -s $T/$b.k $T/$b.g || odd="$odd $b"; done
  [ -z "$odd" ]; chk "O2 the $n accepted probes: stage 2A's M0 == stage 1.5 compiling GNU cpp's output, byte for byte ($odd )" $?
else
  echo "NOT RUN O2 (no gcc on this bench): stage 2A's M0 == stage 1.5 compiling GNU cpp's output"
fi
n=0; odd=""
for f in $P/r*.c $P/k*.c; do b=$(basename $f .c); w=$(want $b); "$K" $f 3>&- < /dev/null > /dev/null 2>&1; r=$?; n=$((n + 1)); [ "$r" = "$w" ] || odd="$odd $b:$r/$w"; done
[ -z "$odd" ]; chk "P5 the $n refusal probes: each refused with its own code - 70-77 new, 41 kept in code text, 45 kept ($odd )" $?
sed 's/^p09_rescan_f29 | exit 11 /p09_rescan_f29 | exit 12 /' $E > $T/neg.txt; w=$(grep '^p09_rescan_f29 |' $T/neg.txt | sed -E 's/^[^|]*\| exit ([0-9]+) .*/\1/'); "$K" $P/p09_rescan_f29.c 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 2>/dev/null | ./layer3_hex2_gen2/hex2_gen2 > $T/neg 2>/dev/null; chmod +x $T/neg; $T/neg; r=$?; [ "$r" != "$w" ]; chk "negative control: f(2)(9) checked against a wrong expectation (12) is caught (got $r)" $?
find kct layer6_m2 -name '*.c' -type f ! -path "$P/*" | LC_ALL=C sort > $T/list
same=0; moved=""; diffm=""
while read f; do "$K5" "$f" 3>&- < /dev/null > $T/o5 2>/dev/null; a=$?; "$K" "$f" 3>&- < /dev/null > $T/o2 2>/dev/null; b=$?; [ $a -ne $b ] && moved="$moved $f:$a>$b"; if [ $a -eq 0 ] && [ $b -eq 0 ]; then cmp -s $T/o5 $T/o2 && same=$((same + 1)) || diffm="$diffm $f"; fi; done < $T/list
[ -z "$moved" ] && [ -z "$diffm" ]; chk "P3 every trunk .c outside the 2A probes: the same verdict from stage 1.5 and 2A; $same both accept, byte-identical M0 ($moved$diffm )" $?
odd=""
while read -r w f want kind; do "$K" kct/cc/tests/never/$f > $T/nv 2>/dev/null 3>&- < /dev/null; got=$?; if [ "$kind" = WATCH ] && [ $got -eq 0 ]; then ./layer5_m0/m0 < $T/nv > /dev/null 2>&1; m=$?; [ $m -ne 0 ] && got=$((100 + m)); fi; [ "$got" = "$want" ] || odd="$odd $f:$got/$want"; done < <(grep '^row ' kct/cc/tests/never/NEVER_CHECKS.sh)
[ -z "$odd" ]; chk "P4 every NEVER and WATCH row with stage 2A gives the guard's own code - n01 n03 n04 still 41 ($odd )" $?
rm -rf "$T"
echo "VERDICT checks=$ck failed=$bad"
