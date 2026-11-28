# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | THE BIG POUR (S4) tool: pass after pass until nothing new (host bash, A-41: EYES ONLY - test equipment)
# Design: kct/pour/POUR_DESIGN_NOTE.txt. KCT is the filter: a file is admitted only when kct_cc exits 0 and m0 exits 0.
# Run from the root of a COPY tree that holds kct/ (stage 1.5 as kct/cc/kct_cc, the menu, the door table), layer5_m0/ and the GNU tree:
#   bash <path>/TOOL_pour.sh <tree> <outdir>
# The door table it extends is the COPY's kct/lib/KCT_HEADERS.txt - never the trunk's.
set -u
export LC_ALL=C
TREE=$1
O=$2
CAP=65535
TAB=kct/lib/KCT_HEADERS.txt
mkdir -p "$O"
(cd "$TREE" && find . -type f \( -name '*.c' -o -name '*.h' \) | sed 's|^\./||' | sort) > "$O/all.txt"
(cd "$TREE" && grep -rhoE '^[[:space:]]*#[[:space:]]*include[[:space:]]*<[^>]+>' --include=*.c --include=*.h . | sed -E 's/.*<([^>]+)>.*/\1/' | sort -u) > "$O/angle_names.txt"
cp "$O/all.txt" "$O/todo.txt"
: > "$O/admitted.txt"
: > "$O/doors_added.txt"
echo "pass tried admitted_new admitted_total doors_new table_bytes" > "$O/passes.txt"
pass=0
while :; do
  : > "$O/rows_$pass.txt"
  while read -r f; do
    ./kct/cc/kct_cc "$TREE/$f" > "$O/o.m0" 2> "$O/e.txt" 3>&- < /dev/null; r1=$?
    r2=-
    if [ $r1 -eq 0 ]; then ./layer5_m0/m0 < "$O/o.m0" > /dev/null 2>&1; r2=$?; fi
    op=$(grep '^kct_cc: opened ' "$O/e.txt" | sed 's|^kct_cc: opened ||' | tr '\n' ',')
    echo "$f kcc=$r1 m0=$r2 opened=${op:--}" >> "$O/rows_$pass.txt"
  done < "$O/todo.txt"
  awk -v p=$pass '$2 == "kcc=0" && $3 == "m0=0" { c = "molecule"; if (p == 0 && $4 == "opened=-") c = "gnu_atom"; print $1, p, c }' "$O/rows_$pass.txt" > "$O/new_$pass.txt"
  cat "$O/new_$pass.txt" >> "$O/admitted.txt"
  awk 'NR == FNR { done[$1] = 1; next } !($1 in done)' "$O/new_$pass.txt" "$O/todo.txt" > "$O/todo_next.txt"
  mv "$O/todo_next.txt" "$O/todo.txt"
  # new doors: an admitted file whose exact path from the tree root is an angle-include name, and that name has no door yet
  awk -v tree="$TREE" 'FILENAME == ARGV[1] { adm[$1] = 1; next } FILENAME == ARGV[2] { if ($1 == "FORWARD") have[$2] = 1; next } ($1 in adm) && !($1 in have) { print "FORWARD " $1 " " tree "/" $1 }' "$O/admitted.txt" "$TAB" "$O/angle_names.txt" > "$O/doors_$pass.txt"
  nd=$(wc -l < "$O/doors_$pass.txt")
  na=$(wc -l < "$O/new_$pass.txt")
  nt=$(wc -l < "$O/admitted.txt")
  ntry=$(wc -l < "$O/rows_$pass.txt")
  tb=$(( $(wc -c < "$TAB") + $(wc -c < "$O/doors_$pass.txt") ))
  echo "$pass $ntry $na $nt $nd $tb" >> "$O/passes.txt"
  if [ "$nd" -eq 0 ]; then echo "STOP pass $pass: no new door - the next pass could only repeat this one" >> "$O/passes.txt"; break; fi
  if [ "$tb" -gt $CAP ]; then echo "STOP pass $pass: the door table would be $tb bytes, over kct_cc's $CAP - not written, recorded as a finding" >> "$O/passes.txt"; break; fi
  cat "$O/doors_$pass.txt" >> "$TAB"
  cat "$O/doors_$pass.txt" >> "$O/doors_added.txt"
  pass=$((pass + 1))
done
rm -f "$O/o.m0" "$O/e.txt"
echo "admitted $(wc -l < "$O/admitted.txt") (gnu_atom $(grep -c ' gnu_atom$' "$O/admitted.txt"), molecule $(grep -c ' molecule$' "$O/admitted.txt")) of $(wc -l < "$O/all.txt"); doors added $(wc -l < "$O/doors_added.txt"); passes $((pass + 1))" >> "$O/passes.txt"
