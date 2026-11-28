# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host bash, A-41): for every glibc round 1 file m2 refused (variant A), the line where m2 stopped, what that line is, and whether gate_scan also reports a finding on that line (gate_scan skips comments: a finding there means the line is code, not comment)
# Output: path code byte line first_text gate_scan_on_line
#   first_text: DIRECTIVE_<word> if the line starts (after blanks) with #, else CODE
set -u
export LC_ALL=C
S=/tmp/claude-0/-home-user-Shakti-No-Dream-WithOut-The-Team/6c6f0ae9-8e35-5226-b4a9-359600d1f32c/scratchpad
Q=$S/quarantine
GS=$S/pkg_kct/hypervision/funnel/gate_scan
SRC=$Q/glibc_src/glibc-2.44
awk '$2=="A" && $3!="m2=0" {print $1, $3, $7}' "$Q/g_round1_results.txt" | while read -r f code msg; do
  c=${code#m2=}
  b=$(printf '%s' "$msg" | sed -n -E 's/.*at_byte_([0-9]+).*/\1/p')
  [ -z "$b" ] && { echo "$f $c - - NO_BYTE -"; continue; }
  ln=$(( $(head -c "$b" "$SRC/$f" | tr -cd '\n' | wc -c) + 1 ))
  text=$(sed -n "${ln}p" "$SRC/$f")
  w=$(printf '%s\n' "$text" | sed -n -E 's/^[[:space:]]*#[[:space:]]*([A-Za-z_]*).*/\1/p')
  if printf '%s\n' "$text" | grep -q -E '^[[:space:]]*#'; then kind="DIRECTIVE_${w:-bare}"; else kind=CODE; fi
  g=$("$GS" < "$SRC/$f" | awk -v L="$ln" '$1=="FIND" && $3==L {print $2}' | sort -u | tr '\n' '+')
  echo "$f $c $b $ln $kind ${g:-none}"
done
