# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | GATE.sh (v2) - the self-serve gate for any atom or molecule (test equipment, host bash: eyes only, it changes nothing). BY: Claude.
# Run from YOUR hypervision root (it needs layer6_m2/m2, layer5_m0/m0, layer3_hex2_gen2/hex2_gen2):
#   bash <kit>/gate/GATE.sh <kit root> <file.c> [<file.c> ...]
# A molecule: gate the ONE file you actually build (the atoms' .c bodies + your glue, concatenated).
# Per file it reports:
#   ascii   bytes over 127 (must be 0)
#   chain   our chain alone: m2 / m0 / hex2 exits (a harness "long main() { return 0; }" is added only when the file has no main)
#   lane    the KCT lane compiler, run inside <kit>/library so every #include is answered by our library: kct_cc / m0 / hex2
#   refusal the lane's refusal line, when it refuses (codes: 64 include missing, 61 #error, 41 function-like macro in code,
#           42 #if syntax, 67 second meaning of a menu word, 78 heap gate, 20 25 5 1 m2 subset; hex2 7 = a call to a missing function)
#   undefined  every function the file calls that nobody defines (from the linker's input: @fn_<name> with no :fn_<name>)
#   sys     the prelude syscalls it calls (sys_read sys_write sys_open sys_close sys_exit - the only five there are)
# PASS = THE KCT LANE ALONE: lane | m0 | hex2 = 0/0/0 (hex2 7 = a call to a missing function is a KCT refusal). KCT is the ONLY
# filter (the Architect). ascii and chain-alone are REPORTS - eyes, never the verdict. v2, 2026-11-26: v1 also required
# ascii 0 and chain-alone 0/0/0 - a second filter beside KCT; retired (GATE_v1_RETIRED_two_filters.sh). The last line is one VERDICT.
# PASS means PASSED THE BUILD GATE: it compiles and links. It is NOT evidence of deterministic behavior - a file that opens and reads changing input (/dev/urandom) passes it.
set -u
export LC_ALL=C
KIT=$(cd "$1" && pwd); shift
M2=./layer6_m2/m2; M0=./layer5_m0/m0; HX=./layer3_hex2_gen2/hex2_gen2
if [ ! -x "$M2" ] || [ ! -x "$M0" ] || [ ! -x "$HX" ]; then echo "VERDICT FAIL - run from the hypervision root (layer6_m2/m2, layer5_m0/m0, layer3_hex2_gen2/hex2_gen2)"; exit 2; fi
HV=$(pwd); LANE=$KIT/lane/kct_cc_lane; LIB=$KIT/library
T=${TMPDIR:-/tmp}/kct_gate_$$; rm -rf "$T"; mkdir -p "$T"
n=0; bad=0
for f in "$@"; do
  n=$((n+1)); a=$(cd "$(dirname "$f")" && pwd)/$(basename "$f"); b=$(basename "$f")
  hi=$(tr -d '\000-\177' < "$a" | wc -c)
  # our chain alone
  "$HV/$M2" < "$a" > "$T/c.m1" 2> /dev/null && "$HV/$M0" < "$T/c.m1" > "$T/c.hex2" 2> /dev/null
  if [ $? -eq 0 ] && ! grep -q '^:fn_main' "$T/c.hex2"; then printf '\nlong main() { return 0; }\n' | cat "$a" - > "$T/h.c"; else cp "$a" "$T/h.c"; fi
  "$HV/$M2" < "$T/h.c" > "$T/c.m1" 2> /dev/null; c1=$?; c2=-; c3=-
  [ $c1 -eq 0 ] && { "$HV/$M0" < "$T/c.m1" > "$T/c.hex2" 2> /dev/null; c2=$?; }
  [ "$c2" = 0 ] && { "$HV/$HX" < "$T/c.hex2" > /dev/null 2>&1; c3=$?; }
  sys=$(grep -o '@sys_[a-z]*' "$T/c.m1" 2> /dev/null | sed 's/@//' | sort -u | tr '\n' ' ')
  # the KCT lane, inside the kit library
  (cd "$LIB" && "$LANE" "$a" > "$T/l.m1" 2> "$T/l.err" 3>&- < /dev/null); k1=$?; k2=-; k3=-; und=""
  if [ $k1 -eq 0 ]; then
    "$HV/$M0" < "$T/l.m1" > "$T/l.hex2" 2> /dev/null; k2=$?
    if [ $k2 -eq 0 ] && ! grep -q '^:fn_main' "$T/l.hex2"; then
      printf '\nlong main() { return 0; }\n' | cat "$a" - > "$T/lh.c"
      (cd "$LIB" && "$LANE" "$T/lh.c" > "$T/l.m1" 2> /dev/null 3>&- < /dev/null) && "$HV/$M0" < "$T/l.m1" > "$T/l.hex2" 2> /dev/null; k2=$?
    fi
    if [ $k2 -eq 0 ]; then
      "$HV/$HX" < "$T/l.hex2" > /dev/null 2>&1; k3=$?
      grep -o '@fn_[A-Za-z0-9_]*' "$T/l.hex2" | sed 's/@fn_//' | sort -u > "$T/refs"
      grep -o '^:fn_[A-Za-z0-9_]*' "$T/l.hex2" | sed 's/:fn_//' | sort -u > "$T/defs"
      und=$(comm -23 "$T/refs" "$T/defs" | tr '\n' ' ')
    fi
  fi
  ref=$(grep -v 'our atom' "$T/l.err" | grep -v 'report includes' | head -n 1)
  v=PASS; [ "$k1/$k2/$k3" = "0/0/0" ] || { v=FAIL; bad=$((bad+1)); }
  echo "$v $b lane=$k1/$k2/$k3 (report only: ascii=$hi chain-alone=$c1/$c2/$c3) undefined=[${und% }] sys=[${sys% }]${ref:+ refusal=[$ref]}"
done
rm -rf "$T"
echo "VERDICT files=$n failed=$bad"
[ $bad -eq 0 ]
