# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | ARG_CHECKS: Gemini's kct_argc and kct_arg (part A) judged by Astra's acceptance table (her contract, the blind part B) - APPROVED by K3 and installed in the trunk menu (log 548-549) (host bash, A-41: EYES ONLY)
# Run from the hypervision root:  bash kct/round15/ARG_CHECKS.sh
# Before the approval this check built in a temporary tree, in two passes; since the install the trunk itself is the approved tree.
G=kct/receipts/gemini_round15
C=kct/round15/approval_candidate
X=kct/cc/stage1_4/tests/standin
K=kct/cc/stage1_4/kct_cc
T=$(mktemp -d) || exit 1
ck=0
bad=0
chk() { ck=$((ck + 1)); if [ "$2" -eq 0 ]; then echo "PASS $1"; else bad=$((bad + 1)); echo "FAILED $1 (code $2)"; fi; }
tb() { ./$K "$1" 3>&- 5> $T/argc.m0 6> $T/arg.m0 < /dev/null 2>/dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > "$2"; e="${PIPESTATUS[*]}"; chmod +x "$2"; }
cat $X/head.c $G/kct_argc.c $G/kct_arg.c $X/driver_args.c > $T/judge.c
cat $X/head.c $G/kct_argc.c $G/kct_arg.c kct/round15/extra_driver.c > $T/extra.c
cmp -s kct/menu/kct_approved_argc.m0 $C/kct_approved_argc.m0 && cmp -s kct/menu/kct_approved_arg.m0 $C/kct_approved_arg.m0; chk "the installed kct/menu/kct_approved_argc.m0 and kct_approved_arg.m0 == the candidates K3 approved" $?
tb $T/judge.c $T/pk; [ "$e" = "0 0 0" ]; chk "in the trunk, Gemini's pair + the table driver build: $e" $?
cmp -s $T/argc.m0 kct/menu/kct_approved_argc.m0 && cmp -s $T/arg.m0 kct/menu/kct_approved_arg.m0; chk "the compiler emits both approved canonical texts byte for byte (fd 5, fd 6)" $?
[ "$(od -An -t u8 -j 96 -N 8 $T/pk | tr -d ' ')" = "$(wc -c < $T/pk | tr -d ' ')" ]; chk "its header size == its length" $?
(cd $T && exec -a probe ./pk "" "two words") > $T/o1.txt; r1=$?; (cd $T && exec -a probe ./pk "" "two words") > $T/o2.txt; r2=$?
[ $r1 -eq 0 ] && [ $r2 -eq 0 ] && cmp -s $T/o1.txt $T/o2.txt; chk "two runs, identical" $?
cmp -s $T/o1.txt $X/expected_args.txt; chk "Astra's table, from main and three calls deep == expected_args.txt" $?
gcc -std=c99 -pedantic -Wall -Wextra -Werror -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -O0 -include kct/menu/kct_master_definition_sec1.c -include kct/menu/kct_master_definition_sec2.c -include kct/menu/kct_master_definition_kct.c kct/cc/stage1_4/shim14.c $T/judge.c -o $T/pg 2>/dev/null; chk "the gcc witness (shim14) builds" $?
(cd $T && exec -a probe ./pg "" "two words") > $T/og.txt; cmp -s $T/og.txt $X/expected_args.txt; chk "the gcc witness gives the same table" $?
sed 's/^D2 ret=0 area=a500/D2 ret=0 area=a5a5/' $X/expected_args.txt > $T/neg.txt; cmp -s $T/o1.txt $T/neg.txt; r=$?; [ $r -ne 0 ]; chk "negative control: the empty argument's byte expected as A5 is caught" $?
tb $T/extra.c $T/px; [ "$e" = "0 0 0" ]; chk "the extra driver builds: $e" $?
a=$(cd $T && exec -a probe ./px); [ "$a" = "1 -4104 a5a5a5a5a5a5a5a5" ]; chk "argv[0] alone: count 1, index 1 refused, nothing written ($a)" $?
b=$(cd $T && X=one exec -a probe ./px $'\x80\xff'); [ "$b" = "2 2 a580ff00a5a5a5a5" ]; chk "bytes 80 ff into a base displaced by one, cap 3: returns 2, writes 80 ff 00 ($b)" $?
c=$(cd $T && X=two-different exec -a probe ./px $'\x80\xff'); [ "$b" = "$c" ]; chk "a different environment value: the same result" $?
rm -rf "$T"
echo "VERDICT checks=$ck failed=$bad"
