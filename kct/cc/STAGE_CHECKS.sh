# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | STAGE_CHECKS: the stage 1.1 and 1.2 probes, VERBATIM bytes and the CANONICAL commands (K3's P5 finding: a probe quoted by paraphrase cannot be reproduced) (host bash, A-41: EYES ONLY)
# Run from the hypervision root - kct_cc reads kct/menu/ and kct/lib/KCT_HEADERS.txt relative to where it starts:
#   bash kct/cc/STAGE_CHECKS.sh
# The canonical way to compile a file with a stage, from the hypervision root:
#   ./kct/cc/stage1_1/kct_cc FILE 3>&- < /dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > OUT; chmod +x OUT; ./OUT; echo $?
#   (3>&- closes kct_cc's side output; < /dev/null because the file is given by path)
T=$(mktemp -d) || exit 1
ck=0
bad=0
chk() { ck=$((ck + 1)); if [ "$2" -eq 0 ]; then echo "PASS $1"; else bad=$((bad + 1)); echo "FAILED $1 (code $2)"; fi; }
build() { "./$1" "$2" 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/out; e="${PIPESTATUS[*]}"; chmod +x $T/out; }
P5=kct/cc/stage1_1/probes/p5_menu_words.c
./kct/cc/kct_cc $P5 > /dev/null 2>&1 3>&- < /dev/null; r=$?; [ $r -eq 25 ]; chk "P5 under stage 1 is refused with 25 (size_t unknown without the menu): got $r" $?
for s in kct/cc/stage1_1/kct_cc kct/cc/stage1_2/kct_cc; do
  build $s $P5; [ "$e" = "0 0 0" ]; chk "P5 built by $s: exits $e" $?
  $T/out; r=$?; [ $r -eq 29 ]; chk "P5 built by $s returns 29 (n 7 + EINVAL 22 from the menu): got $r" $?
done
for q in "q1 67" "q2 0" "q3 0" "q4 67" "q5 67"; do
  set -- $q
  ./kct/cc/stage1_2/kct_cc kct/cc/stage1_2/probes/$1.c > /dev/null 2>&1 3>&- < /dev/null; r=$?; [ $r -eq $2 ]; chk "stage 1.2 on probe $1: exit $r (want $2)" $?
done
rm -rf "$T"
echo "VERDICT checks=$ck failed=$bad"
