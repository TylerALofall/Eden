# NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.2l | the offset-0 address fix, installed - checks (run from the hypervision root)
# A-41 host tools: gcc, clang (the diverse builders and the behavior oracle, with shim), cmp, od, sha256sum, wc, grep.
# Predictions written before the run: M2.c == M2.c.txt; cc0 and m2 each rebuild m2 from M2.c (fixed point, sha 3d94ac02...);
# each of the five outside builders' m2 compiles M2.c to exactly m2; t1-t42 by m2 == gcc + shim in exit code and output,
# 42 of 42 (t42 exits 42); the old m2 and the new m2 give byte-identical output on t1-t41; t42 by the old m2 does NOT exit 42;
# m2 has exactly 6 syscall byte pairs (the prelude). The last line is one VERDICT.
export LC_ALL=C
S=${TMPDIR:-/tmp}/verify62l_$$; rm -rf "$S"; mkdir -p "$S"
M2=./layer6_m2/m2; OLD=./layer6_m2/m2_before_offset0_fix; CC0=./layer6_m2/cc0; M0=./layer5_m0/m0; HX=./layer3_hex2_gen2/hex2_gen2; SHIM=./layer6_m2/tests/shim.c
n=0; bad=0
ck() { n=$((n+1)); if [ "$2" = "$3" ]; then echo "PASS 62l.$n $1 [$2]"; else echo "FAIL 62l.$n $1 [got $2, want $3]"; bad=$((bad+1)); fi; }
echo "m2 sha256 $(sha256sum < $M2 | cut -d' ' -f1) / M2.c sha256 $(sha256sum < layer6_m2/M2.c | cut -d' ' -f1)"
cmp -s layer6_m2/M2.c layer6_m2/M2.c.txt; ck "M2.c == M2.c.txt" $? 0
$CC0 < layer6_m2/M2.c | $M0 | $HX | cmp -s - $M2; ck "m2 rebuilt by cc0 + m0 + hex2-gen2 == m2" $? 0
$M2 < layer6_m2/M2.c | $M0 | $HX | cmp -s - $M2; ck "fixed point: m2 rebuilds itself" $? 0
for b in "gcc -O0" "gcc -O2" "clang -O0" "clang -O2" "gcc -O2 -fsanitize=undefined -fsanitize-trap=all"; do
  set -- $b; x=; [ "$1" = clang ] && x=-Wno-strict-prototypes; nm=$(echo "$b" | tr -c 'a-zA-Z0-9\n' _)
  $1 -std=c99 -pedantic -Wall -Wextra -Werror -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static $x "${@:2}" -o "$S/G_$nm" $SHIM layer6_m2/M2.c 2> "$S/e"; e=$?
  "$S/G_$nm" < layer6_m2/M2.c | $M0 | $HX | cmp -s - $M2; ck "DDC [$b]: build exit / its m2 == m2" "$e/$?" "0/0"; done
same=0; for i in $(seq 1 42); do t=layer6_m2/tests/c/t$i.c
  rm -f "$S/g" "$S/m"; gcc -std=c99 -pedantic -Wall -Wextra -Werror -Wno-sign-compare -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -o "$S/g" $SHIM $t 2> /dev/null || { echo "  gcc refused t$i"; continue; }
  "$S/g" < /dev/null > "$S/g.out" 2>&1; ge=$?
  $M2 < $t | $M0 | $HX > "$S/m"; chmod +x "$S/m"; "$S/m" < /dev/null > "$S/m.out" 2>&1; me=$?
  [ "$ge" = "$me" ] && cmp -s "$S/g.out" "$S/m.out" && same=$((same+1)); done
ck "t1-t42: m2 == gcc + shim (exit code and output)" "$same" 42
$M2 < layer6_m2/tests/c/t42.c | $M0 | $HX > "$S/m"; chmod +x "$S/m"; "$S/m"; ck "t42 by m2 exits" $? 42
$OLD < layer6_m2/tests/c/t42.c | $M0 | $HX > "$S/o"; chmod +x "$S/o"; "$S/o"; r=$?; [ $r -ne 42 ] && r=not42; ck "t42 by the old m2 (the defect shows)" "$r" not42
d=0; for i in $(seq 1 41); do t=layer6_m2/tests/c/t$i.c; $OLD < $t > "$S/a" 2> /dev/null; $M2 < $t > "$S/b" 2> /dev/null; cmp -s "$S/a" "$S/b" || d=$((d+1)); done
ck "t1-t41: old m2 and new m2 give byte-identical output (files differing)" "$d" 0
ck "m2 syscall byte pairs (0f 05)" "$(od -An -v -tx1 $M2 | tr -d '\n' | grep -o ' 0f 05' | wc -l)" 6
rm -rf "$S"
echo "VERDICT checks=$n failed=$bad"
[ $bad -eq 0 ]
