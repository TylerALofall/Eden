# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | FDINFO_CHECKS: Gemini's kct_fdinfo (part A) judged by Astra's 11 blind cases (part B) - APPROVED by K3 and installed in the trunk menu (log 514-515) (host bash, A-41: EYES ONLY)
# Run from the hypervision root:  bash kct/round11/FDINFO_CHECKS.sh
# Before the approval (log 511) this check built in a temporary approved tree; since the install the trunk itself is that tree.
A=kct/receipts/gemini_round11/kct_fdinfo.c
B=kct/receipts/astra_round11/R18_Astra_Blind
C=kct/round11/approval_candidate
K=kct/cc/stage1_3/kct_cc
H=$(pwd)
T=$(mktemp -d) || exit 1
ck=0
bad=0
chk() { ck=$((ck + 1)); if [ "$2" -eq 0 ]; then echo "PASS $1"; else bad=$((bad + 1)); echo "FAILED $1 (code $2)"; fi; }
cat $B/head.c $A $B/driver.c > $T/judge.c
cmp -s kct/menu/kct_approved_fdinfo.m0 $C/kct_approved_fdinfo.m0; chk "the installed kct/menu/kct_approved_fdinfo.m0 == the approval candidate K3 approved" $?
./$K $T/judge.c 3>&- 4> $T/canon.m0 < /dev/null 2>/dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/jk; e="${PIPESTATUS[*]}"; chmod +x $T/jk
[ "$e" = "0 0 0" ]; chk "in the trunk, Astra's driver + Gemini's atom build: $e" $?
cmp -s $T/canon.m0 kct/menu/kct_approved_fdinfo.m0; chk "the compiler emits the approved canonical text for part A (fd 4), byte for byte" $?
bash $B/run.sh $T/jk $T/r1 > /dev/null 2>&1; chk "Astra's 11 blind cases, run 1" $?
bash $B/run.sh $T/jk $T/r2 > /dev/null 2>&1; chk "Astra's 11 blind cases, run 2" $?
d=0; for k in R E P N C O H B S Z L; do cmp -s $T/r1/$k.bin $T/r2/$k.bin || d=1; done; [ $d -eq 0 ]; chk "replay: run 1 == run 2 on all 11" $?
gcc -std=c99 -pedantic -Wall -Wextra -Werror -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -O0 -include kct/menu/kct_master_definition_sec1.c -include kct/menu/kct_master_definition_sec2.c -include kct/menu/kct_master_definition_kct.c kct/cc/stage1_3/shim13.c $T/judge.c -o $T/jg 2>/dev/null; chk "the gcc witness (shim13) builds" $?
bash $B/run.sh $T/jg $T/rg > /dev/null 2>&1; r=$?; d=0; for k in R E P N C O H B S Z L; do cmp -s $T/r1/$k.bin $T/rg/$k.bin || d=1; done; [ $r -eq 0 ] && [ $d -eq 0 ]; chk "the gcc witness passes the same 11 and writes the same bytes" $?
cp -r $B $T/neg && head -c 257 /dev/zero | tr '\000' x > $T/neg/fixtures/regular
bash $T/neg/run.sh $T/jk $T/rn > /dev/null 2>&1; r=$?; [ $r -ne 0 ]; chk "negative control: a 257-byte file where 258 is expected is caught (run.sh $r)" $?
if command -v strace > /dev/null; then
  d=0
  for key in R E P N C O H B S Z L; do
    printf %s "$key" > $T/key
    st() { strace -o $T/$key.tr -e trace=fstat $T/jk 3< $T/key > /dev/null 2>/dev/null; }
    case "$key" in R|L) st < $B/fixtures/regular ;; E) st < $B/fixtures/empty ;; P) printf X | st ;; N) st < /dev/null ;; O) (dd bs=1 count=99 of=/dev/null status=none; st) < $B/fixtures/positioned ;; *) st <&- ;; esac
    n=$(grep -c '^fstat(' $T/$key.tr); want=1; case "$key" in H|B|S|Z) want=0 ;; esac
    [ "$n" = "$want" ] || d=1
  done
  [ $d -eq 0 ]; chk "strace: exactly one fstat per case past the checks, none on the four pre-check failures" $?
else
  echo "NOT RUN strace is not installed here - the system-call count is unverified on this bench"
fi
rm -rf "$T"
echo "VERDICT checks=$ck failed=$bad"
