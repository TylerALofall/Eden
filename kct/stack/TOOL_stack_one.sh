# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | stack run worker (test equipment, host bash, A-41): one GNU file under KCT with the new names, one row out (spec: kct/stack/STACK_RUN_1.txt). Called by kct/stack/TOOL_stack_run.sh with: tree path. Needs G C W H from it.
set -u
export LC_ALL=C
tree=$1; p=$2
if [ "$tree" = glibc ]; then src=$G/$p; else src=$C/$p; fi
d=$W/w.$$.$RANDOM; mkdir -p "$d"
awk '/^[ \t]*#[ \t]*include[ \t]*[<"]/ { s = $0; sub(/^[ \t]*#[ \t]*include[ \t]*/, "", s); k = "quote"; if (substr(s, 1, 1) == "<") k = "angle"; n = substr(s, 2); sub(/[>"].*$/, "", n); print NR, k, n }' "$src" > "$d/inc"
first=-
if [ ! -s "$d/inc" ]; then verdict=NOINC; else
  first=$(awk 'NR == FNR { m[$1 " " $2] = 1; next } !(($2 " " $3) in m) { print $3; exit }' "$W/headers.txt" "$d/inc")
  if [ -z "$first" ]; then verdict=FORWARD; first=-; else verdict=UNMAPPED; fi
fi
awk 'NR == FNR { m[$1 " " $2] = 1; next } (($2 " " $3) in m) { print $3 }' "$W/headers.txt" "$d/inc" | awk '!s[$0]++' > "$d/mapped"
: > "$d/in.c"
if [ -s "$d/mapped" ]; then
  while read -r hd; do awk -v h="$hd" '$1 == h { for (i = 2; i <= NF; i++) print $i }' "$W/ours.txt"; done < "$d/mapped" | awk '!s[$0]++' > "$d/ours"
  while read -r f; do cat "$H/$f" >> "$d/in.c"; done < "$d/ours"
  while read -r hd; do f=$(awk -v h="$hd" '$1 == h { print $2 }' "$W/forward.txt"); cat "$H/$f" >> "$d/in.c"; done < "$d/mapped"
fi
lines=$(awk '{ printf "%s,", $1 }' "$d/inc")
awk -v L=",$lines" 'index(L, "," FNR ",") > 0 { print ""; next } { print }' "$src" > "$d/body"
renamed=$(grep -v '^[[:space:]]*#' "$d/body" | grep -o -w -E "$(cat "$W/names.re")" | wc -l)
sed -f "$W/rename.sed" "$d/body" >> "$d/in.c"
printf '\nlong main() { return 0; }\n' >> "$d/in.c"
a=-; b=-; c=-; miss=-
"$H/layer6_m2/m2" < "$d/in.c" > "$d/o.m0" 2> /dev/null; a=$?
if [ "$a" = 0 ]; then
  "$H/layer5_m0/m0" < "$d/o.m0" > "$d/o.hex2" 2> /dev/null; b=$?
  if [ "$b" = 0 ]; then
    "$H/layer3_hex2_gen2/hex2_gen2" < "$d/o.hex2" > /dev/null 2>&1; c=$?
    if [ "$c" = 7 ]; then
      miss=$(comm -23 <(grep -o -E '[@$&]fn_[a-z0-9_]+' "$d/o.m0" | sed 's/^.fn_//' | sort -u) <(grep -o -E '^:fn_[a-z0-9_]+' "$d/o.m0" | sed 's/^:fn_//' | sort -u) | head -5 | tr '\n' ',' | sed 's/,$//')
      [ -z "$miss" ] && miss=-
    fi
  fi
fi
echo "$tree $p $verdict m2=$a m0=$b hex2=$c renamed=$renamed missing=$miss first=$first"
rm -rf "$d"
