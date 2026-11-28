# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host bash, A-41): re-derives a Shakti OS tree pin (FNV-1a 64 of each file; the tree folds each path's bytes, then its pin as 8 little-endian bytes, in manifest order) without the OS project's own tool; proves itself on the published FNV-1a vectors first
# Run:  bash kct/TOOL_fnv_tree_pin.sh <manifest.pin> <dir> [<dir> ...]   - each FILE path is looked up in the dirs, first match wins
set -u
export LC_ALL=C
fnv_bytes() {   # stdin: bytes; $1: start value (hex, no 0x); prints the 64-bit result in hex
    local h=$((16#$1)) b
    local -a a
    mapfile -t a < <(od -An -v -tu1 -w1 | tr -d ' ')
    for b in "${a[@]}"; do
        [ -z "$b" ] && continue
        h=$(( (h ^ b) * 1099511628211 ))
    done
    printf '%016X\n' "$h"
}
OFF=CBF29CE484222325
e=$(printf '' | fnv_bytes $OFF); a=$(printf 'abc' | fnv_bytes $OFF)
if [ "$e" != CBF29CE484222325 ] || [ "$a" != E71FA2190541574B ]; then echo "VECTORS FAIL empty=$e abc=$a"; exit 2; fi
echo "VECTORS PASS empty=$e abc=$a"
M=$1; shift
tree=$OFF; n=0; match=0; bad=0; missing=0
while IFS='|' read -r kind pin size path; do
    [ "$kind" = FILE ] || continue
    n=$((n+1)); f=""
    for d in "$@"; do if [ -f "$d/$path" ]; then f="$d/$path"; break; fi; done
    if [ -z "$f" ]; then echo "MISSING $path"; missing=$((missing+1)); continue; fi
    got=$(fnv_bytes $OFF < "$f"); gsz=$(wc -c < "$f")
    if [ "$got" = "$pin" ] && [ "$gsz" = "$size" ]; then match=$((match+1)); else echo "MISMATCH $path want $pin/$size got $got/$gsz"; bad=$((bad+1)); fi
    le=""; i=0; while [ $i -lt 8 ]; do le="$le$(printf '\\%03o' $(( (16#$got >> (i*8)) & 255 )))"; i=$((i+1)); done
    tree=$( { printf '%s' "$path"; printf "$le"; } | fnv_bytes "$tree")
done < "$M"
want=$(sed -n '1s/^TREE_PIN|\([0-9A-F]*\)|\([0-9]*\)$/\1 \2/p' "$M")
echo "FILES listed $n, match $match, mismatch $bad, missing $missing"
echo "TREE_PIN derived $tree, manifest says ${want% *} (count ${want#* })"
[ "$bad" = 0 ] && [ "$missing" = 0 ] && [ "$tree" = "${want% *}" ] && [ "$n" = "${want#* }" ] && { echo "RESULT tree pin re-derived"; exit 0; }
echo "RESULT tree pin NOT re-derived"; exit 1
