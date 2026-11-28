# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | GAUNTLET tool: run kct_split (its KCT build) and its gcc+shim twin on every file of a list; check the two indexes are identical and that each tiles its file (host bash, A-41: EYES ONLY - test equipment; records exit codes, decides nothing)
# usage: KS=<kct_split built by KCT> KG=<its gcc+shim twin> bash kct/gauntlet/tools/run_all.sh <tree root> <list of paths under it> <out dir>
# both binaries are made exactly as kct/gauntlet/GAUNTLET_CHECKS.sh makes them
export LC_ALL=C
R=$1
L=$2
O=$3
H=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$O/idx"
: > "$O/rows.txt"
while read -r f; do
  mkdir -p "$O/idx/$(dirname "$f")"
  x="$O/idx/$f.idx"
  "$KS" < "$R/$f" > "$x"; r1=$?
  "$KG" < "$R/$f" > "$O/g.idx"; r2=$?
  cmp -s "$x" "$O/g.idx"; same=$?
  size=$(wc -c < "$R/$f")
  if [ $r1 -eq 0 ]; then chk=$(awk -v size=$size -f "$H/check_tile.awk" "$R/$f" "$x" | tr ' ' '_'); else chk=-; fi
  echo "$f kct=$r1 gcc=$r2 same=$same tile=$chk" >> "$O/rows.txt"
done < "$L"
rm -f "$O/g.idx"
