# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | forward header checks (test equipment, host bash, A-41): the predictions of kct/lib/LIB_FORWARD_1.txt; every build redone fresh; portable - each check prints what it got and what it wants; the last line is one VERDICT
# Run:  cd hypervision && bash kct/lib/FORWARD1_CHECKS.sh
set -u
export LC_ALL=C
T=${TMPDIR:-/tmp}/kct_forward1_checks
rm -rf "${T:?}" && mkdir -p "$T"
n=0; bad=0
chk() { n=$((n+1)); if [ "$2" = "$3" ]; then echo "PASS F$n $1 [$2]"; else echo "FAIL F$n $1 [got $2, want $3]"; bad=$((bad+1)); fi; }
GCC="gcc -std=c99 -pedantic -Wall -Wextra -Werror -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -O0"
M2=./layer6_m2/m2; M0=./layer5_m0/m0; HX=./layer3_hex2_gen2/hex2_gen2
HT=kct/lib/KCT_HEADERS.txt
m2b() { $M2 < "$1" > "$T/b.m0" && $M0 < "$T/b.m0" > "$T/b.hex2" && $HX < "$T/b.hex2" > "$T/b.bin"; }

# the record and the log
h=$(head -n 35 kct/lib/LIB_FORWARD_1.txt | sha256sum | cut -d' ' -f1)
grep -F -q "kct/lib/LIB_FORWARD_1.txt sha256 $h - logged before any file" hypervision_log_body.txt
chk "record unchanged above its PREDICT log line (sha256 of its first 35 lines is in the log)" "$?" 0
gcc -std=c99 -pedantic -Wall -Wextra -Werror -O2 -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -o "$T/fnvchain" tools/fnvchain.c
"$T/fnvchain" < hypervision_log_body.txt | cmp -s - hypervision_log.txt
chk "log chain verifies (fnvchain, cmp exit)" "$?" 0

# W6 the header table's shape
for hd in $(awk '$1=="HEADER" {print $3}' $HT); do
  fw=$(awk -v h="$hd" '$1=="FORWARD" && $2==h {print $3}' $HT)
  ours=$(awk -v h="$hd" '$1=="OURS" && $2==h {for (i=3; i<=NF; i++) print $i}' $HT)
  intab=0; for f in $ours; do grep -v '^#' kct/lib/KCT_TABLE.txt | awk '{print $3}' | grep -q -x "$f" && intab=$((intab+1)); done
  chk "W6 $hd: HEADER / REJECTED / FORWARD lines, forward file exists, OURS files that are KCT_TABLE lines" "$(awk -v h="$hd" '$1=="HEADER" && $3==h' $HT | wc -l)/$(awk -v h="$hd" '$1=="REJECTED" && $2==h' $HT | wc -l)/$(awk -v h="$hd" '$1=="FORWARD" && $2==h' $HT | wc -l)/$([ -f "$fw" ] && echo yes)/$intab" "1/2/1/yes/$(echo $ours | wc -w)"

  # W1 the forward file alone
  [ "$(./kct/kct_bytes < "$fw" | awk '$1=="COUNT" && $3!=0' | wc -l)" = 0 ] && [ "$(grep -c '^[[:space:]]*#' "$fw")" = 0 ]; a=$?
  { cat "$fw"; printf '\nlong main() { return 0; }\n'; } > "$T/alone.c"; m2b "$T/alone.c"; b=$?
  chk "W1 $fw: kct_bytes clean and no # line (exit) / gate alone with the harness (exit)" "$a/$b" "0/0"

  # W2 each declaration agrees with its definition
  ok=0; for f in $ours; do { cat "$fw"; cat "$f"; } > "$T/one.c"; $GCC -c -o "$T/one.o" "$T/one.c" 2> "$T/w" && [ ! -s "$T/w" ] && ok=$((ok+1)); done
  chk "W2 $fw in front of each of its .c files: gcc -Werror builds with 0 warnings" "$ok" "$(echo $ours | wc -w)"
  { cat "$fw"; for f in $ours; do cat "$f"; done; printf '\nlong main() { return 0; }\n'; } > "$T/all.c"
  m2b "$T/all.c"; a=$?; $GCC -o "$T/all_gcc" layer6_m2/tests/shim.c "$T/all.c" 2> "$T/w"; b=$?
  chk "W2 $fw in front of all its .c files: m2 chain (exit) / gcc + shim (exit, warning bytes)" "$a/$b/$(wc -c < "$T/w")" "0/0/0"

  # W3 forwarded twice
  { cat "$fw" "$fw"; for f in $ours; do cat "$f"; done; printf '\nlong main() { return 0; }\n'; } > "$T/twice.c"
  m2b "$T/twice.c"; a=$?; $GCC -o "$T/twice_gcc" layer6_m2/tests/shim.c "$T/twice.c" 2> "$T/w"; b=$?
  chk "W3 $fw forwarded twice: m2 chain (exit) / gcc + shim (exit, warning bytes)" "$a/$b/$(wc -c < "$T/w")" "0/0/0"

  # W4 the declared names == the defined names
  decl=$(grep -o -E '[a-z_]+\(' "$fw" | grep -E '^kct_' | tr -d '(' | sort | tr '\n' ' ')
  defs=$(for f in $ours; do grep -o -E '^[a-z].*[ *]kct_[a-z0-9_]+\(' "$f" | grep -o -E 'kct_[a-z0-9_]+'; done | sort | tr '\n' ' ')
  chk "W4 $fw declares exactly what its OURS files define" "$decl" "$defs"

  # W5 negative control: one declaration made wrong
  first=$(grep -m1 -E '^[a-z].*kct_' "$fw"); ret=$(echo "$first" | sed -E 's/^([a-z ]+[ *]*)kct_.*/\1/'); wrong=$(echo "$first" | sed -E 's/^[a-z ]+[ *]*(kct_)/long \1/')
  [ "$ret" = "long " ] && wrong=$(echo "$first" | sed -E 's/^long /char */')
  { sed "s|^$(echo "$first" | sed 's/[*]/\\*/g')\$|$wrong|" "$fw"; for f in $ours; do cat "$f"; done; printf '\nlong main() { return 0; }\n'; } > "$T/wrong.c"
  m2b "$T/wrong.c"; a=$?; $GCC -o "$T/wrong_gcc" layer6_m2/tests/shim.c "$T/wrong.c" > "$T/w" 2>&1; b=$?
  chk "W5 $fw with one declaration made wrong: the file changed / m2 builds it (its limit) / gcc refuses: conflicting types" "$(cmp -s "$fw" <(sed "s|^$(echo "$first" | sed 's/[*]/\\*/g')\$|$wrong|" "$fw"); echo $?)/$a/$b/$(grep -c 'conflicting types' "$T/w")" "1/0/1/1"
done
echo "VERDICT checks=$n failed=$bad"
