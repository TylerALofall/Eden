# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | GAUNTLET tool: pass 1 (host bash, A-41: EYES ONLY - test equipment)
# test equipment (A-41): the gauntlet's PASS 1 (design note 3.1, "The first round is atoms. No dependencies in this round"):
# every piece of every listed file, cut by dd-equivalent byte slicing from GNU's own file at kct_split's offsets,
# is built ALONE with a one-line harness main, with nothing behind it but the atom page (the menu kct_cc reads),
# through kct_cc stage 1.5, m0 and hex2. It records exit codes; KCT decides. A FUNC named main is a TOOL, not built.
# usage (from the hypervision root): bash kct/gauntlet/tools/pass1.sh <tree root> <list> <index dir> <out file>
export LC_ALL=C
R=$1
L=$2
X=$3
OUT=$4
T=$(mktemp -d) || exit 1
: > "$OUT"
while read -r f; do
  awk '$1 != "TOTAL" && $2 ~ /^(FUNC|MACRO|TYPE|DECL|DATA|MCALL|OPEN)$/ { split($0, a, " [|] "); nm = a[2]; sub(/^name /, "", nm); g = a[5]; sub(/^gate /, "", g); gsub(/ /, ",", g); print $1, $2, $3, $4, $5, nm, g }' "$X/$f.idx" > "$T/pieces"
  : > "$T/seen"
  while read -r rec kind off len lf nm g; do
    a="$f/$kind/$nm"
    k=$(grep -c -x -F "$a" "$T/seen"); echo "$a" >> "$T/seen"
    if [ "$k" -gt 0 ]; then a="$a/$((k + 1))"; fi
    if [ "$kind" = "FUNC" ] && [ "$nm" = "main" ]; then echo "$a $kind line=$lf TOOL gate=$g" >> "$OUT"; continue; fi
    tail -c +$((off + 1)) "$R/$f" | head -c "$len" > "$T/p.c"
    printf '\nint main(void) { return 0; }\n' >> "$T/p.c"
    ./kct/cc/stage1_5/kct_cc "$T/p.c" > "$T/o.m1" 2> /dev/null 3>&- < /dev/null; r1=$?
    r2=-; r3=-
    if [ $r1 -eq 0 ]; then ./layer5_m0/m0 < "$T/o.m1" > "$T/o.hex" 2> /dev/null; r2=$?; fi
    if [ "$r2" = "0" ]; then ./layer3_hex2_gen2/hex2_gen2 < "$T/o.hex" > /dev/null 2> /dev/null; r3=$?; fi
    fn=-
    if [ "$kind" = "FUNC" ] && [ $r1 -eq 0 ]; then fn=$(grep -c -x -F ":fn_$nm" "$T/o.m1"); fi
    echo "$a $kind line=$lf kcc=$r1 m0=$r2 hex2=$r3 own_fn=$fn gate=$g" >> "$OUT"
  done < "$T/pieces"
done < "$L"
rm -rf "$T"
