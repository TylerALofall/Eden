# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | stack run driver (test equipment, host bash, A-41): every .c and .h of the two GNU trees through kct/stack/TOOL_stack_one.sh, 4 at a time; rows sorted by tree and path (spec: kct/stack/STACK_RUN_1.txt)
# Run:  cd hypervision && bash kct/stack/TOOL_stack_run.sh <glibc-2.44 root> <coreutils-9.12 root> <rows out>
set -u
export LC_ALL=C
G=$1; C=$2; OUT=$3
W=${TMPDIR:-/tmp}/kct_stack_run; rm -rf "${W:?}"; mkdir -p "$W"
H=$(pwd)
grep -v '^#' kct/lib/KCT_TABLE.txt | awk '{ printf "/^[ \\t]*#/!s/\\<%s\\>/%s/g\n", $1, $2 }' > "$W/rename.sed"
grep -v '^#' kct/lib/KCT_TABLE.txt | awk '{ printf "%s%s", s, $1; s = "|" } END { print "" }' > "$W/names.re"
awk '$1 == "HEADER" { print $2, $3 }' kct/lib/KCT_HEADERS.txt > "$W/headers.txt"
awk '$1 == "FORWARD" { print $2, $3 }' kct/lib/KCT_HEADERS.txt > "$W/forward.txt"
awk '$1 == "OURS" { h = $2; $1 = ""; $2 = ""; print h $0 }' kct/lib/KCT_HEADERS.txt > "$W/ours.txt"
{ (cd "$G" && find . -type f \( -name '*.c' -o -name '*.h' \) | sed 's|^\./||' | sort | sed 's|^|glibc |'); (cd "$C" && find . -type f \( -name '*.c' -o -name '*.h' \) | sed 's|^\./||' | sort | sed 's|^|coreutils |'); } > "$W/list.txt"
echo "files listed: $(wc -l < "$W/list.txt"); paths with a space: $(awk 'NF != 2' "$W/list.txt" | wc -l)"
export G C W H
xargs -P 4 -L 1 bash kct/stack/TOOL_stack_one.sh < "$W/list.txt" > "$W/rows.unsorted"
sort -k1,1 -k2,2 "$W/rows.unsorted" > "$OUT"
echo "rows written: $(wc -l < "$OUT")"
