# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | ECHO_JUDGE: Astra's echo contract (task 16-C), runs 1-4, against any echo binary (host bash, A-41: EYES ONLY - test equipment)
# Run from the hypervision root:  bash kct/round17/ECHO_JUDGE.sh BINARY
# The rows are read from Astra's frozen files themselves (kct/receipts/astra_round17/), never retyped: the contract's 30
# and her ADDENDUM 1's 7 (finding E1). The parent's 219-row baseline and the addendum's 49 rows are tallied apart.
# Every argument goes to the binary as bytes through env (no shell expansion of data); LC_ALL=C, POSIXLY_CORRECT removed.
C=kct/receipts/astra_round17/Astra_R28_16C_Echo_Contract.txt
C2=kct/receipts/astra_round17/Astra_R29_17C_Echo_E1_Addendum.txt
E=$1
[ -x "$E" ] || { echo "usage: bash kct/round17/ECHO_JUDGE.sh BINARY"; exit 2; }
T=$(mktemp -d) || exit 1
rows=0
bad=0
prow=0
pbad=0
part=P
hx() { od -An -tx1 -v "$1" | tr -d ' \n'; }
one() { rows=$((rows + 1)); [ $part = P ] && prow=$((prow + 1)); if [ "$2" = "$3" ] && [ "$4" = "$5" ]; then echo "SAME $1 status=$4"; else bad=$((bad + 1)); [ $part = P ] && pbad=$((pbad + 1)); echo "DIFF $1 got=$2 status=$4 want=$3 status=$5"; fi; }
run() { env -u POSIXLY_CORRECT LC_ALL=C "$E" "${A[@]}"; }
setargs() {
  A=()
  [ "$1" = "-" ] && return
  IFS=, read -r -a parts <<< "$1"
  for p in "${parts[@]}"; do
    if [ "$p" = "~" ]; then A+=(""); else printf -v v '%b' "$(printf '%s' "$p" | sed 's/../\\x&/g')"; A+=("$v"); fi
  done
}
awk '/^[0-9][0-9]  /{print $1, $2, $3}' $C > $T/table
n=$(wc -l < $T/table)
[ "$n" -eq 30 ] || { echo "the contract's table has $n rows, not 30 - stopped"; exit 1; }
awk '/^[0-9][0-9]  /{print $1, $2, $3}' $C2 > $T/table2
n=$(wc -l < $T/table2)
[ "$n" -eq 7 ] || { echo "the addendum's table has $n rows, not 7 - stopped"; exit 1; }
cat $T/table2 >> $T/table
while read id ops out; do
  part=P; [ "$id" -gt 30 ] && part=A
  want=$out; [ "$want" = "~" ] && want=""
  setargs "$ops"
  ws=0; [ -n "$want" ] && ws=1
  for k in 1 2; do
    run > $T/o < /dev/null; s=$?; one "$id file$k" "$(hx $T/o)" "$want" $s 0
    run < /dev/null | cat > $T/o; s=${PIPESTATUS[0]}; one "$id pipe$k" "$(hx $T/o)" "$want" $s 0
  done
  run > /dev/full < /dev/null 2>/dev/null; s=$?; one "$id /dev/full" "-" "-" $s $ws
  run >&- < /dev/null 2>/dev/null; s=$?; one "$id fd1-closed" "-" "-" $s $ws
  run > $T/o <&-; s=$?; one "$id fd0-closed" "$(hx $T/o)" "$want" $s 0
  if [ "$id" = "26" ]; then run > $T/o < /dev/null; neg="01${want#00}"; [ "$(hx $T/o)" != "$neg" ]; r=$?; one "26 NEGATIVE-CONTROL (expected first byte 00 changed to 01 must be flagged)" "$r" "0" 0 0; fi
done < $T/table
part=P
for L in 4095 4096 4097 131071; do
  printf -v a '%*s' $L ''; a=${a// /A}
  A=("$a"); run > $T/o < /dev/null; s=$?; { printf '%s\n' "$a"; } > $T/w; cmp -s $T/o $T/w; one "LONG $L A's" "$?" "0" $s 0
  b="${a:0:$((L - 2))}\\c"; A=("-ne" "$b"); run > $T/o < /dev/null; s=$?; printf '%s' "${a:0:$((L - 2))}" > $T/w; cmp -s $T/o $T/w; one "LONG -ne $L bytes ending in backslash-c: just the $((L - 2))-byte prefix" "$?" "0" $s 0
done
rm -rf "$T"
echo "PARENT rows=$prow diffs=$pbad"
echo "ADDENDUM-1 rows=$((rows - prow)) diffs=$((bad - pbad))"
echo "VERDICT rows=$rows diffs=$bad"
