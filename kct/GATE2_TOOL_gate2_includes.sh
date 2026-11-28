# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host bash, A-41): list every real include line (gate_scan's FIND lines, comments skipped) of every glibc file, with the name it asks for
# Output, one line per include: path line directive kind name
#   directive: include | include_next ; kind: quoted | angle | computed
set -u
export LC_ALL=C
S=/tmp/claude-0/-home-user-Shakti-No-Dream-WithOut-The-Team/6c6f0ae9-8e35-5226-b4a9-359600d1f32c/scratchpad
Q=$S/quarantine
GS=$S/pkg_kct/hypervision/funnel/gate_scan
OUT=$Q/g2_includes.txt
cd "$Q/glibc_src/glibc-2.44" || exit 99
: > "$OUT"
cat "$Q/g_all_c.txt" "$Q/g_all_h.txt" | while IFS= read -r f; do
  "$GS" < "$f" > "$Q/g2_gs.out" 2>/dev/null
  rc=$?
  if [ "$rc" -ne 0 ]; then echo "$f 0 SCAN_RC_$rc - -" >> "$OUT"; continue; fi
  awk '$1=="FIND" && $2=="INCLUDE" {print $3, "include"} $1=="FIND" && $2=="PREPROC" && $5 ~ /^include/ {print $3, $5}' "$Q/g2_gs.out" |
  while read -r ln dir; do
    text=$(sed -n "${ln}p" "$f")
    name=$(printf '%s\n' "$text" | sed -n -E 's/.*include(_next)?[[:space:]]*"([^"]+)".*/\2/p')
    if [ -n "$name" ]; then kind=quoted; else
      name=$(printf '%s\n' "$text" | sed -n -E 's/.*include(_next)?[[:space:]]*<([^>]+)>.*/\2/p')
      if [ -n "$name" ]; then kind=angle; else kind=computed; name=-; fi
    fi
    echo "$f $ln $dir $kind $name" >> "$OUT"
  done
done
wc -l < "$OUT"
