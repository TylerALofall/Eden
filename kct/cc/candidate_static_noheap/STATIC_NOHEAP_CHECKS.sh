#!/bin/bash
# Run from hypervision root: bash /path/to/kct_static_noheap_candidate/STATIC_NOHEAP_CHECKS.sh
set -u
D=$(cd "$(dirname "$0")" && pwd)
K="$D/kct_cc_static"
T=$(mktemp -d) || exit 1
ck=0
bad=0
chk() { ck=$((ck + 1)); if [ "$2" -eq 0 ]; then echo "PASS $1"; else bad=$((bad + 1)); echo "FAILED $1 (code $2)"; fi; }

sed -n 3,2254p "$D/kct_cc_static.c" | cmp -s - <(head -n 2252 layer6_m2/M2.c)
chk "P1 root property: kct_cc_static.c lines 3-2254 == M2.c lines 1-2252" $?

./layer6_m2/m2 < "$D/kct_cc_static.c" | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > "$T/a"
e="${PIPESTATUS[*]}"
[ "$e" = "0 0 0" ] && cmp -s "$T/a" "$K"
chk "P2 m2 builds kct_cc_static == shipped binary ($e)" $?

"$K" "$D/kct_cc_static.c" 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > "$T/b"
e="${PIPESTATUS[*]}"
[ "$e" = "0 0 0" ] && cmp -s "$T/b" "$K"
chk "P2 kct_cc_static self-hosts == shipped binary ($e)" $?

odd=""
for f in "$D/tests"/a*.c; do
  b=$(basename "$f" .c)
  "$K" "$f" 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 2>/dev/null | ./layer3_hex2_gen2/hex2_gen2 > "$T/$b" 2>/dev/null
  e="${PIPESTATUS[*]}"
  chmod +x "$T/$b"
  "$T/$b"; rk=$?
  if command -v gcc >/dev/null 2>&1; then
    gcc -std=c99 -O0 "$f" -o "$T/${b}_g" 2>/dev/null
    "$T/${b}_g"; rg=$?
    { [ "$e" = "0 0 0" ] && [ "$rk" = "$rg" ]; } || odd="$odd $b:$e:$rk/$rg"
  else
    [ "$e" = "0 0 0" ] || odd="$odd $b:$e"
  fi
done
[ -z "$odd" ]
chk "8 file-scope static function probes accept and match gcc ($odd )" $?

odd=""
for f in "$D/tests"/r01*.c "$D/tests"/r02*.c "$D/tests"/r03*.c; do
  b=$(basename "$f" .c)
  "$K" "$f" 3>&- < /dev/null >/dev/null 2>&1; r=$?
  [ "$r" -eq 25 ] || odd="$odd $b:$r/25"
done
for f in "$D/tests"/r04*.c "$D/tests"/r05*.c "$D/tests"/r06*.c "$D/tests"/r07*.c "$D/tests"/r08*.c; do
  b=$(basename "$f" .c)
  "$K" "$f" 3>&- < /dev/null >/dev/null 2>&1; r=$?
  [ "$r" -eq 20 ] || odd="$odd $b:$r/20"
done
[ -z "$odd" ]
chk "8 stateful/invalid static probes refused (local=25, global/invalid=20) ($odd )" $?

odd=""
for f in "$D/tests"/h0*.c "$D/tests"/h10*.c "$D/tests"/h11*.c "$D/tests"/h12*.c; do
  b=$(basename "$f" .c)
  "$K" "$f" 3>&- < /dev/null >/dev/null 2>&1; r=$?
  [ "$r" -eq 78 ] || odd="$odd $b:$r/78"
done
[ -z "$odd" ]
chk "12 heap-family refusal probes refused with rc=78 ($odd )" $?

"$K" "$D/tests/h13_string_comment_ok.c" 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 2>/dev/null | ./layer3_hex2_gen2/hex2_gen2 > "$T/h13" 2>/dev/null
e="${PIPESTATUS[*]}"
chmod +x "$T/h13"
"$T/h13"; r=$?
[ "$e" = "0 0 0" ] && [ "$r" -eq 109 ]
chk "control h13 string/comment 'malloc' passes and exits 109 ($e $r)" $?

rm -rf "$T"
echo "VERDICT checks=$ck failed=$bad"
[ "$bad" -eq 0 ]
