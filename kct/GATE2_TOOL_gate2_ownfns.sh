# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host bash, A-41): the functions each DERIVED file adds - m2's :fn_ labels of (its accepted files + itself) minus those of its accepted files alone, both with the harness line
set -u
export LC_ALL=C
S=/tmp/claude-0/-home-user-Shakti-No-Dream-WithOut-The-Team/6c6f0ae9-8e35-5226-b4a9-359600d1f32c/scratchpad
Q=$S/quarantine
HV=$S/pkg_kct/hypervision
SRC=$Q/glibc_src/glibc-2.44
INC=$Q/g2_includes.txt
W=$Q/g2_work
blank() {
  local lines
  lines=$(awk -v f="$1" '$1==f && ($3=="include" || $3=="include_next" || $4=="computed") {printf "%s,", $2}' "$INC")
  awk -v L=",$lines" 'index(L, "," FNR ",") > 0 {print ""; next} {print}' "$SRC/$1"
}
labels() { "$HV/layer6_m2/m2" < "$1" | grep -o -E '^:fn_[a-z_0-9]+' | sed 's/^:fn_//' | sort; }
cat "$Q/g2_new_p1.txt" "$Q/g2_new_p2.txt" | while read -r f st p bl; do
  IFS=',' read -r -a order <<< "$bl"
  { for x in "${order[@]}"; do blank "$x"; done; printf '\nlong main() { return 0; }\n'; } > "$W/deps.c"
  { for x in "${order[@]}"; do blank "$x"; done; blank "$f"; printf '\nlong main() { return 0; }\n'; } > "$W/full.c"
  labels "$W/deps.c" > "$W/deps.lbl"
  labels "$W/full.c" > "$W/full.lbl"
  own=$(comm -13 "$W/deps.lbl" "$W/full.lbl" | tr '\n' ' ')
  echo "$f pass=$p leans_on=$bl own_functions=[${own% }]"
done
