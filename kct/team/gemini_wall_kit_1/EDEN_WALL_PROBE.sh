# NOTE 101 | KCT | EDEN_WALL_PROBE.sh - test equipment (host bash, eyes only; changes nothing). BY: Claude, 2026-11-25.
# Shows where each Eden source file stops at the KCT wall, and the exact text it stopped on.
# Usage (from anywhere):  bash EDEN_WALL_PROBE.sh <team_kit dir> <hypervision dir> <eden dir with include/ and kernel/>
# It copies Team Kit 1's library to a temp folder, adds every include/<name>.h as kct/lib/kct_<name>.h (how the
# include rule finds them), then runs the KCT lane compiler on each kernel/*.c from inside that library.
# Per file: the lane's exit code; on a refusal its message and 40 bytes either side of the stop in the
# preprocessed text; when the lane passes, m0 and hex2 (a harness main is added only if the file has none)
# and every function it calls that nobody defines. Last line: one VERDICT.
set -u
export LC_ALL=C
KIT=$(cd "$1" && pwd); HV=$(cd "$2" && pwd); EDEN=$(cd "$3" && pwd)
LANE=$KIT/lane/kct_cc_lane; M0=$HV/layer5_m0/m0; HX=$HV/layer3_hex2_gen2/hex2_gen2
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
cp -r "$KIT/library" "$T/library"
for h in "$EDEN"/include/*.h; do cp "$h" "$T/library/kct/lib/kct_$(basename "$h")"; done
n=0; pass=0
for f in "$EDEN"/kernel/*.c; do
  n=$((n+1)); b=$(basename "$f")
  (cd "$T/library" && "$LANE" "$f" 3> "$T/pre.txt" > "$T/a.m1" 2> "$T/err.txt" < /dev/null); r=$?
  if [ $r -ne 0 ]; then
    msg=$(grep -v 'our atom' "$T/err.txt" | grep -v 'report includes' | head -n 1)
    at=$(echo "$msg" | grep -o 'at byte [0-9]*' | awk '{print $3}')
    ctx=""
    if [ -n "$at" ]; then s=$((at > 40 ? at - 40 : 0)); ctx=$(dd if="$T/pre.txt" bs=1 skip=$s count=80 2> /dev/null | tr '\n\t' '  '); fi
    echo "STOP $b lane=$r [$msg] text=[$ctx]"
    continue
  fi
  "$M0" < "$T/a.m1" > "$T/a.hex2" 2> /dev/null; m=$?
  if [ $m -eq 0 ] && ! grep -q '^:fn_main' "$T/a.hex2"; then
    { cat "$f"; printf '\nlong main() { return 0; }\n'; } > "$T/h.c"
    (cd "$T/library" && "$LANE" "$T/h.c" 3>&- > "$T/a.m1" 2> /dev/null < /dev/null) && "$M0" < "$T/a.m1" > "$T/a.hex2" 2> /dev/null; m=$?
  fi
  h=-; und=""
  if [ $m -eq 0 ]; then
    "$HX" < "$T/a.hex2" > /dev/null 2>&1; h=$?
    grep -o '@fn_[A-Za-z0-9_]*' "$T/a.hex2" | sed 's/@fn_//' | sort -u > "$T/refs"
    grep -o '^:fn_[A-Za-z0-9_]*' "$T/a.hex2" | sed 's/:fn_//' | sort -u > "$T/defs"
    und=$(comm -23 "$T/refs" "$T/defs" | tr '\n' ' ')
  fi
  if [ "$m/$h" = "0/0" ]; then pass=$((pass+1)); echo "PASS $b lane=0 m0=0 hex2=0"; else echo "LINK $b lane=0 m0=$m hex2=$h undefined=[${und% }]"; fi
done
echo "VERDICT files=$n through_the_wall=$pass"
