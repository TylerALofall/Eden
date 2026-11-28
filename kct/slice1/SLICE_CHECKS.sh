# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | SLICE_CHECKS: the first callable action (kct_copy) judged by Astra's blind vectors, replayed - a copy without room must never write a byte (host bash, A-41: EYES ONLY)
# Run from the hypervision root:  bash kct/slice1/SLICE_CHECKS.sh
D=kct/slice1
T=$(mktemp -d) || exit 1
ck=0
bad=0
chk() { ck=$((ck + 1)); if [ "$2" -eq 0 ]; then echo "PASS $1"; else bad=$((bad + 1)); echo "FAILED $1 (code $2)"; fi; }
cat $D/judge_head.c $D/part_a/kct_copy.c $D/judge_body.c > $T/judge.c
./kct/cc/kct_cc $T/judge.c 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/judge
e="${PIPESTATUS[*]}"; [ "$e" = "0 0 0" ]; chk "the judge (part B's vectors on part A's atom) built by KCT, exits $e" $?
chmod +x $T/judge
$T/judge > $T/run1.txt; chk "run 1 exits 0" $?
$T/judge > $T/run2.txt; chk "run 2 exits 0" $?
cmp -s $T/run1.txt $T/run2.txt; chk "replay: run 1 == run 2" $?
cmp -s $T/run1.txt $D/part_b/expect.txt; chk "KCT output == part B's expect.txt (20 vectors)" $?
rm -rf "$T"
echo "VERDICT checks=$ck failed=$bad"
