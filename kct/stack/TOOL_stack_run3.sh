# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | stack run 3 (test equipment, host bash, A-41): gate 2's fixed point with include guards blanked and the Architect's generation rule (spec: kct/stack/STACK_RUN_3.txt). kct/stack/TOOL_stack_run2.sh plus, and only: guard lines blanked; generation 0 by guard (a file with no include line that passes alone once its guard is blanked); the generation of every admitted file; a generation limit (HELD above it).
# Run:  cd hypervision && bash kct/stack/TOOL_stack_run3.sh <tree-name> <tree-root> <includes> <seed paths> <never-admit paths> <limit: a number or none> <out-dir>
set -u
export LC_ALL=C
TN=$1; SRC=$2; INC=$3; SEED=$4; NEVER=$5; LIMIT=$6; OUT=$7
H=$(pwd); W=$OUT/work; mkdir -p "$W"
grep -v '^#' kct/lib/KCT_TABLE.txt | awk '{ printf "/^[ \\t]*#/!s/\\<%s\\>/%s/g\n", $1, $2 }' > "$W/rename.sed"
(cd "$SRC" && find . -type f | sed 's|^\./||' | sort) > "$W/tree.txt"
awk '$1 == "HEADER" { print "KCTFWD/" $3 }' kct/lib/KCT_HEADERS.txt > "$W/virtual.txt"
cat "$W/virtual.txt" >> "$W/tree.txt"
: > "$OUT/accepted.txt"
while read -r p; do echo "$p SEED 0 - 0"; done < "$SEED" >> "$OUT/accepted.txt"
while read -r p; do echo "$p VIRTUAL 0 - 0"; done < "$W/virtual.txt" >> "$OUT/accepted.txt"
: > "$OUT/results.txt"
blank() {  # a GNU file: include lines and its guard blank, our names renamed; a virtual forward: our files
  local h f lines guard
  case "$1" in
    KCTFWD/*)
      h=${1#KCTFWD/}
      for f in $(awk -v h="$h" '$1 == "OURS" && $2 == h { for (i = 3; i <= NF; i++) print $i }' kct/lib/KCT_HEADERS.txt); do cat "$H/$f"; done
      cat "$H/$(awk -v h="$h" '$1 == "FORWARD" && $2 == h { print $3 }' kct/lib/KCT_HEADERS.txt)" ;;
    *)
      lines=$(awk -v f="$1" '$1 == f && ($3 == "include" || $3 == "include_next" || $4 == "computed") { printf "%s,", $2 }' "$INC")
      guard=$(awk -f kct/stack/TOOL_guard_lines.awk "$SRC/$1")
      awk -v L=",$lines$guard" 'index(L, "," FNR ",") > 0 { print ""; next } { print }' "$SRC/$1" | sed -f "$W/rename.sed" ;;
  esac
}
build() {  # $1 = file list (comma), $2 = the file; prints m2 m0 hex2 for variant $3
  local x r1 r2 r3 arr   # CORRECTION (run 3 attempt 1): IFS=',' was set around blank(), which then split our file list wrongly
  IFS=',' read -r -a arr <<< "$1"
  { for x in "${arr[@]}"; do [ -n "$x" ] && blank "$x"; done; blank "$2"; [ "$3" = B ] && printf '\nlong main() { return 0; }\n'; } > "$W/in.c"
  "$H/layer6_m2/m2" < "$W/in.c" > "$W/out.m0" 2> /dev/null; r1=$?; r2=-; r3=-
  if [ $r1 -eq 0 ]; then
    "$H/layer5_m0/m0" < "$W/out.m0" > "$W/out.hex2" 2> /dev/null; r2=$?
    if [ $r2 -eq 0 ]; then "$H/layer3_hex2_gen2/hex2_gen2" < "$W/out.hex2" > /dev/null 2>&1; r3=$?; fi
  fi
  echo "m2=$r1 m0=$r2 hex2=$r3"
}
# pass 0: generation 0 by guard - files with no include line, a strict guard, not seed, not never-admit
awk '{ print $1 }' "$INC" | sort -u > "$W/has_inc.txt"
grep -E '\.(c|h)$' "$W/tree.txt" | grep -v '^KCTFWD/' | sort > "$W/ch.txt"
comm -23 "$W/ch.txt" "$W/has_inc.txt" | comm -23 - <(sort "$SEED") | comm -23 - <(sort "$NEVER") > "$W/noinc.txt"
n0=0; : > "$W/new_0.txt"
while read -r f; do
  [ -n "$(awk -f kct/stack/TOOL_guard_lines.awk "$SRC/$f")" ] || continue
  n0=$((n0 + 1))
  for v in A B; do
    r=$(build "" "$f" $v); echo "0 $f 1 $v $r - gen=0" >> "$OUT/results.txt"
    if [ "$r" = "m2=0 m0=0 hex2=0" ]; then echo "$f GUARD0 0 - 0" >> "$W/new_0.txt"; break; fi
  done
done < "$W/noinc.txt"
cat "$W/new_0.txt" >> "$OUT/accepted.txt"
echo "$TN pass 0: guarded files with no include $n0, admitted as generation 0: $(wc -l < "$W/new_0.txt")"
P=0
while :; do
  P=$((P + 1))
  awk '{ print $1 }' "$OUT/accepted.txt" > "$W/acc_paths.txt"
  awk -f kct/GATE2_TOOL_gate2_resolve.awk "$W/tree.txt" "$W/acc_paths.txt" "$INC" > "$W/cand_$P.txt"
  declare -A CLOS=() GEN=()
  while read -r p st ps cl g; do CLOS[$p]=$cl; GEN[$p]=$g; done < "$OUT/accepted.txt"
  : > "$W/new_$P.txt"; held=0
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
    if [ "${#combos[@]}" -gt 16 ]; then echo "$P $f ALL - TOO_MANY_COMBINATIONS_${#combos[@]} - - - -" >> "$OUT/results.txt"; continue; fi
    admitted=0; k=0
    for c in "${combos[@]}"; do
      k=$((k + 1)); order=(); declare -A have=(); g=0
      IFS=',' read -r -a chosen <<< "$c"
      for d in "${chosen[@]}"; do
        dg=${GEN[$d]:-0}; [ "$dg" -ge "$g" ] && g=$dg
        cl=${CLOS[$d]:-MISSING}
        if [ "$cl" != "-" ] && [ "$cl" != "MISSING" ]; then
          IFS=',' read -r -a cli <<< "$cl"
          for x in "${cli[@]}"; do [ -z "${have[$x]:-}" ] && { order+=("$x"); have[$x]=1; }; done
        fi
        [ -z "${have[$d]:-}" ] && { order+=("$d"); have[$d]=1; }
      done
      unset have
      g=$((g + 1))
      blist=$(IFS=','; echo "${order[*]}")
      if [ "$LIMIT" != none ] && [ "$g" -gt "$LIMIT" ]; then echo "$P $f $k HELD - - - ${blist:--} gen=$g" >> "$OUT/results.txt"; held=$((held + 1)); continue; fi
      for v in A B; do
        r=$(build "$blist" "$f" $v)
        echo "$P $f $k $v $r ${blist:--} gen=$g" >> "$OUT/results.txt"
        if [ "$r" = "m2=0 m0=0 hex2=0" ] && [ $admitted -eq 0 ]; then admitted=1; echo "$f DERIVED $P ${blist:--} $g" >> "$W/new_$P.txt"; fi
      done
      [ $admitted -eq 1 ] && break
    done
  done < "$W/build_$P.txt"
  unset CLOS GEN
  echo "$TN pass $P: candidates $(wc -l < "$W/build_$P.txt"), admitted $(wc -l < "$W/new_$P.txt"), held by the generation limit $held"
  [ -s "$W/new_$P.txt" ] || break
  cat "$W/new_$P.txt" >> "$OUT/accepted.txt"
  [ $P -ge 20 ] && { echo "$TN stopped at 20 passes"; break; }
done
echo "$TN accepted at the end: $(wc -l < "$OUT/accepted.txt") (virtual $(grep -c ' VIRTUAL ' "$OUT/accepted.txt"), seed $(grep -c ' SEED ' "$OUT/accepted.txt"), guard gen 0 $(grep -c ' GUARD0 ' "$OUT/accepted.txt"), derived $(grep -c ' DERIVED ' "$OUT/accepted.txt")); by generation: $(awk '{ print $5 }' "$OUT/accepted.txt" | sort -n | uniq -c | awk '{ printf "gen%s=%s ", $2, $1 }')"
echo "$TN self-check: accepted paths naming our own files $(awk '$1 ~ /^kct\//' "$OUT/accepted.txt" | wc -l), duplicates $(awk '{ print $1 }' "$OUT/accepted.txt" | sort | uniq -d | wc -l)"
