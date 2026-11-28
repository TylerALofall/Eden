# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | DECIMAL_FIELD_CHECKS: Astra's kct_decimal_field judged by Gemini's 28 blind vectors (round 6 task 6-C), replayed (host bash, A-41: EYES ONLY)
# Run from the hypervision root:  bash kct/round6/DECIMAL_FIELD_CHECKS.sh
R=kct/round6
A=kct/receipts/astra_round5/atoms/kct_decimal_field.c
E=kct/receipts/gemini_round6/expect_report.txt
T=$(mktemp -d) || exit 1
ck=0
bad=0
chk() { ck=$((ck + 1)); if [ "$2" -eq 0 ]; then echo "PASS $1"; else bad=$((bad + 1)); echo "FAILED $1 (code $2)"; fi; }
cat $R/judge_r6_head.c $A $R/judge_r6_body.c > $T/judge.c
for s in kct/cc/kct_cc kct/cc/stage1_2/kct_cc; do
  ./$s $T/judge.c 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/judge
  e="${PIPESTATUS[*]}"; [ "$e" = "0 0 0" ]; chk "the judge (Gemini's vectors on Astra's atom) built by $s, exits $e" $?
  chmod +x $T/judge
  $T/judge > $T/out1.txt < /dev/null; chk "run 1 exits 0" $?
  $T/judge > $T/out2.txt < /dev/null; chk "run 2 exits 0" $?
  cmp -s $T/out1.txt $T/out2.txt; chk "replay: run 1 == run 2" $?
  cmp -s $T/out1.txt $E; chk "the report == Gemini's expect_report.txt (28 vectors)" $?
done
rm -rf "$T"
echo "VERDICT checks=$ck failed=$bad"
