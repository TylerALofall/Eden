# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host bash, A-41): one gate 2 pass - the conveyor that builds each candidate on its accepted files and writes down the exit codes; m2, m0 and hex2-gen2 decide
# Usage: bash gate2_pass.sh PASS ACCEPTED CANDIDATES RESULTS NEWDERIVED
#   ACCEPTED   lines: path STACK pass closure   (closure: comma list in build order, or -)
#   CANDIDATES lines from gate2_resolve.awk; only status CANDIDATE is built
#   RESULTS    appended: pass path combo variant m2 m0 hex2 owndefs msg build_list
#   NEWDERIVED written: path DERIVED pass closure  (one line per newly admitted file)
set -u
export LC_ALL=C
P=$1; ACC=$2; CAND=$3; RES=$4; NEW=$5
S=/tmp/claude-0/-home-user-Shakti-No-Dream-WithOut-The-Team/6c6f0ae9-8e35-5226-b4a9-359600d1f32c/scratchpad
Q=$S/quarantine
HV=$S/pkg_kct/hypervision
SRC=$Q/glibc_src/glibc-2.44
INC=$Q/g2_includes.txt
W=$Q/g2_work
mkdir -p "$W"
: > "$NEW"
declare -A CLOS
while read -r p st ps cl; do CLOS[$p]=$cl; done < "$ACC"

blank() {  # print file $1 with its include lines blank
  local lines
  lines=$(awk -v f="$1" '$1==f && ($3=="include" || $3=="include_next" || $4=="computed") {printf "%s,", $2}' "$INC")
  awk -v L=",$lines" 'index(L, "," FNR ",") > 0 {print ""; next} {print}' "$SRC/$1"
}

awk '$2=="CANDIDATE" {print $1, $6}' "$CAND" | while read -r f deps; do
  # expand ambiguous choices into combinations (cap 16)
  combos=("")
  IFS=',' read -r -a dl <<< "$deps"
  for d in "${dl[@]}"; do
    IFS='|' read -r -a ch <<< "$d"
    next=()
    for c in "${combos[@]}"; do for x in "${ch[@]}"; do next+=("${c:+$c,}$x"); done; done
    combos=("${next[@]}")
  done
  if [ "${#combos[@]}" -gt 16 ]; then echo "$P $f ALL - TOO_MANY_COMBINATIONS_${#combos[@]} - - - - -" >> "$RES"; continue; fi
  admitted=0; k=0
  for c in "${combos[@]}"; do
    k=$((k+1))
    # build list: closure of each chosen dep, then the dep, each once; then f
    order=()
    declare -A have=()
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
      "$HV/layer6_m2/m2" < "$W/in.c" > "$W/out.m0" 2> "$W/m2err"; r1=$?; r2=-; r3=-; defs=-
      if [ $r1 -eq 0 ]; then
        "$HV/layer5_m0/m0" < "$W/out.m0" > "$W/out.hex2" 2>/dev/null; r2=$?
        if [ $r2 -eq 0 ]; then "$HV/layer3_hex2_gen2/hex2_gen2" < "$W/out.hex2" > "$W/out.bin" 2>/dev/null; r3=$?; fi
        if [ "$r2" = 0 ] && [ "$r3" = 0 ]; then defs=$(grep -c -E '^:fn_' "$W/out.m0"); [ $v = B ] && defs=$((defs-1)); fi
      fi
      rm -f "$W/out.bin"
      msg=$(tr ' ' '_' < "$W/m2err"); [ -z "$msg" ] && msg=.
      echo "$P $f $k $v m2=$r1 m0=$r2 hex2=$r3 builddefs=$defs $msg ${blist:--}" >> "$RES"
      if [ "$r1" = 0 ] && [ "$r2" = 0 ] && [ "$r3" = 0 ] && [ $admitted -eq 0 ]; then
        admitted=1; echo "$f DERIVED $P ${blist:--}" >> "$NEW"
      fi
    done
  done
done
wc -l < "$NEW"
