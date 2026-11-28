# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | stack run 2 (test equipment, host bash, A-41): gate 2's fixed point for one GNU tree with the header table and the new names (spec: kct/stack/STACK_RUN_2.txt). Derived from kct/GATE2_TOOL_gate2_pass.sh; changed only: the paths are arguments, the two virtual forwards, the rename, any tree.
# Run:  cd hypervision && bash kct/stack/TOOL_stack_run2.sh <tree-name> <tree-root> <includes: path line directive kind name> <seed: accepted paths> <out-dir>
set -u
export LC_ALL=C
TN=$1; SRC=$2; INC=$3; SEED=$4; OUT=$5
H=$(pwd); W=$OUT/work; mkdir -p "$W"
grep -v '^#' kct/lib/KCT_TABLE.txt | awk '{ printf "/^[ \\t]*#/!s/\\<%s\\>/%s/g\n", $1, $2 }' > "$W/rename.sed"
(cd "$SRC" && find . -type f | sed 's|^\./||' | sort) > "$W/tree.txt"
awk '$1 == "HEADER" { print "KCTFWD/" $3 }' kct/lib/KCT_HEADERS.txt > "$W/virtual.txt"
cat "$W/virtual.txt" >> "$W/tree.txt"
: > "$OUT/accepted.txt"
while read -r p; do echo "$p SEED 0 -"; done < "$SEED" >> "$OUT/accepted.txt"
while read -r p; do echo "$p VIRTUAL 0 -"; done < "$W/virtual.txt" >> "$OUT/accepted.txt"
: > "$OUT/results.txt"
blank() {  # a GNU file with its include lines blank and our names renamed; a virtual forward as our files
  local h f lines   # CORRECTION (run 2 attempt 1): h and f were global here and overwrote the caller's f
  case "$1" in
    KCTFWD/*)
      h=${1#KCTFWD/}
      for f in $(awk -v h="$h" '$1 == "OURS" && $2 == h { for (i = 3; i <= NF; i++) print $i }' kct/lib/KCT_HEADERS.txt); do cat "$H/$f"; done
      cat "$H/$(awk -v h="$h" '$1 == "FORWARD" && $2 == h { print $3 }' kct/lib/KCT_HEADERS.txt)" ;;
    *)

      lines=$(awk -v f="$1" '$1 == f && ($3 == "include" || $3 == "include_next" || $4 == "computed") { printf "%s,", $2 }' "$INC")
      awk -v L=",$lines" 'index(L, "," FNR ",") > 0 { print ""; next } { print }' "$SRC/$1" | sed -f "$W/rename.sed" ;;
  esac
}
P=0
while :; do
  P=$((P + 1))
  awk '{ print $1 }' "$OUT/accepted.txt" > "$W/acc_paths.txt"
  awk -f kct/GATE2_TOOL_gate2_resolve.awk "$W/tree.txt" "$W/acc_paths.txt" "$INC" > "$W/cand_$P.txt"
  declare -A CLOS=()
  while read -r p st ps cl; do CLOS[$p]=$cl; done < "$OUT/accepted.txt"
  : > "$W/new_$P.txt"
  awk '$2 == "CANDIDATE" { print $1, $6 }' "$W/cand_$P.txt" > "$W/build_$P.txt"
  while read -r f deps; do
    combos=("")
    IFS=',' read -r -a dl <<< "$deps"
    for d in "${dl[@]}"; do
      IFS='|' read -r -a ch <<< "$d"
      nxt=()
      for c in "${combos[@]}"; do for x in "${ch[@]}"; do nxt+=("${c:+$c,}$x"); done; done
      combos=("${nxt[@]}")
    done
    if [ "${#combos[@]}" -gt 16 ]; then echo "$P $f ALL - TOO_MANY_COMBINATIONS_${#combos[@]} - - -" >> "$OUT/results.txt"; continue; fi
    admitted=0; k=0
    for c in "${combos[@]}"; do
      k=$((k + 1)); order=(); declare -A have=()
      IFS=',' read -r -a chosen <<< "$c"
      for d in "${chosen[@]}"; do
        cl=${CLOS[$d]:-MISSING}
        if [ "$cl" != "-" ] && [ "$cl" != "MISSING" ]; then
          IFS=',' read -r -a cli <<< "$cl"
          for x in "${cli[@]}"; do [ -z "${have[$x]:-}" ] && { order+=("$x"); have[$x]=1; }; done
        fi
        [ -z "${have[$d]:-}" ] && { order+=("$d"); have[$d]=1; }
      done
      unset have
      blist=$(IFS=','; echo "${order[*]}")
      for v in A B; do
        { for x in "${order[@]}"; do blank "$x"; done; blank "$f"; [ $v = B ] && printf '\nlong main() { return 0; }\n'; } > "$W/in.c"
        "$H/layer6_m2/m2" < "$W/in.c" > "$W/out.m0" 2> /dev/null; r1=$?; r2=-; r3=-
        if [ $r1 -eq 0 ]; then
          "$H/layer5_m0/m0" < "$W/out.m0" > "$W/out.hex2" 2> /dev/null; r2=$?
          if [ $r2 -eq 0 ]; then "$H/layer3_hex2_gen2/hex2_gen2" < "$W/out.hex2" > /dev/null 2>&1; r3=$?; fi
        fi
        echo "$P $f $k $v m2=$r1 m0=$r2 hex2=$r3 ${blist:--}" >> "$OUT/results.txt"
        if [ "$r1" = 0 ] && [ "$r2" = 0 ] && [ "$r3" = 0 ] && [ $admitted -eq 0 ]; then admitted=1; echo "$f DERIVED $P ${blist:--}" >> "$W/new_$P.txt"; fi
      done
    done
  done < "$W/build_$P.txt"
  unset CLOS
  echo "$TN pass $P: candidates $(wc -l < "$W/build_$P.txt"), admitted $(wc -l < "$W/new_$P.txt")"
  [ -s "$W/new_$P.txt" ] || break
  cat "$W/new_$P.txt" >> "$OUT/accepted.txt"
  [ $P -ge 10 ] && { echo "$TN stopped at 10 passes"; break; }
done
echo "$TN accepted at the end: $(wc -l < "$OUT/accepted.txt") (virtual $(grep -c ' VIRTUAL ' "$OUT/accepted.txt"), seed $(grep -c ' SEED ' "$OUT/accepted.txt"), derived $(grep -c ' DERIVED ' "$OUT/accepted.txt"))"
