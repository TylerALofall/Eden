# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | gate tool (host bash, A-41): EYES ONLY (A-38). Hands every .c and .h of a tree to kct_cc as written, by its path, from the hypervision root; records what kct_cc, m0 and hex2-gen2 answer and the tree files kct_cc says it opened. Picks nothing, changes nothing, adds nothing (spec: kct/cpp/KCT_CPP_DESIGN_NOTE_1.txt ADDENDUM 3).
# Run:  cd hypervision && bash kct/stack/TOOL_gate_kcc.sh <tree-root> <out-file>
set -u
export LC_ALL=C
SRC=$1; OUT=$2
H=$(pwd); W=$OUT.work; mkdir -p "$W"
(cd "$SRC" && find . -type f \( -name '*.c' -o -name '*.h' \) | sed 's|^\./||' | sort) > "$OUT.list"
: > "$OUT"
while read -r f; do
  "$H/kct/cc/kct_cc" "$SRC/$f" > "$W/o.m0" 2> "$W/e.txt" 3>&-; r1=$?
  r2=-; r3=-
  if [ $r1 -eq 0 ]; then
    "$H/layer5_m0/m0" < "$W/o.m0" > "$W/o.hex2" 2> /dev/null; r2=$?
    if [ $r2 -eq 0 ]; then "$H/layer3_hex2_gen2/hex2_gen2" < "$W/o.hex2" > /dev/null 2>&1; r3=$?; fi
  fi
  opened=$(grep '^kct_cc: opened ' "$W/e.txt" | sed 's|^kct_cc: opened ||' | tr '\n' ',')
  msg=$(grep -v -e '^kct_cc: opened ' -e '^kct_cc: report' -e '^kct_cc: #warning' "$W/e.txt" | head -2 | tr '\n' ' ' | tr ' \t' '__' | cut -c1-240)
  echo "$f kcc=$r1 m0=$r2 hex2=$r3 opened=${opened:--} msg=${msg:--}" >> "$OUT"
done < "$OUT.list"
echo "files $(wc -l < "$OUT"); kct_cc 0: $(grep -c ' kcc=0 ' "$OUT"); compiled (kct_cc 0, m0 0): $(grep -c ' kcc=0 m0=0 ' "$OUT"); linked (hex2 0): $(grep -c ' hex2=0 ' "$OUT")"
