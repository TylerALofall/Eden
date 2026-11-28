# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | ECHO_CHECKS: kct_echo v1 with Astra's ADDENDUM 1 (tasks 16-C, 17-C) - built by stage 1.5 from the trunk, judged by Astra's frozen tables (host bash, A-41: EYES ONLY)
# Run from the hypervision root:  bash kct/round17/ECHO_CHECKS.sh
# Portable: the tables in Astra's contract and addendum are the oracle here (they held on GNU 9.4 and 9.7); no GNU binary is needed.
K=./kct/cc/stage1_5/kct_cc
J=kct/round17/ECHO_JUDGE.sh
T=$(mktemp -d) || exit 1
ck=0
bad=0
chk() { ck=$((ck + 1)); if [ "$2" -eq 0 ]; then echo "PASS $1"; else bad=$((bad + 1)); echo "FAILED $1 (code $2)"; fi; }
cat kct/receipts/astra_round5/tools/head.c kct/receipts/gemini_round15/kct_argc.c kct/receipts/gemini_round15/kct_arg.c kct/slice2/part_a_v2/kct_write.c kct/round17/kct_echo.c > $T/echo.c
"$K" $T/echo.c 3>&- 5> $T/fd5.m0 6> $T/fd6.m0 < /dev/null 2>/dev/null > $T/echo.m0; e1=$?; ./layer5_m0/m0 < $T/echo.m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/kecho; e="$e1 ${PIPESTATUS[*]}"; chmod +x $T/kecho
[ "$e" = "0 0 0" ] && [ "$(od -An -t u8 -j 96 -N 8 $T/kecho | tr -d ' ')" = "$(wc -c < $T/kecho | tr -d ' ')" ]; chk "kct_echo = Astra's tool header + kct_argc + kct_arg + kct_write v2 + kct/round17/kct_echo.c, built by stage 1.5 from the trunk ($e), header size == length" $?
cmp -s $T/fd5.m0 kct/menu/kct_approved_argc.m0 && cmp -s $T/fd6.m0 kct/menu/kct_approved_arg.m0; chk "Astra's run 5: the canonical texts of kct_argc and kct_arg on fd 5 and 6 == the installed menu copies" $?
[ "$(grep -c '^call_rel32 @sys_write$' $T/echo.m0)" = "1" ] && ! grep -q -e '^call_rel32 @sys_read$' -e '^call_rel32 @sys_open$' -e '^call_rel32 @sys_close$' -e '^call_rel32 @sys_exit$' -e '^call_rel32 @sys_fstat$' $T/echo.m0; chk "no direct kernel call: the program's one write call is kct_write's; no read, open, close, exit or fstat" $?
bash $J $T/kecho > $T/k1.txt 2>&1; grep -qx 'PARENT rows=219 diffs=0' $T/k1.txt && grep -qx 'ADDENDUM-1 rows=49 diffs=0' $T/k1.txt && [ "$(tail -1 $T/k1.txt)" = "VERDICT rows=268 diffs=0" ]; chk "Astra's tables, runs 1-4 (file and pipe twice, /dev/full, fd 1 closed, fd 0 closed, long arguments, her row 26 control): the contract's 219-row baseline and ADDENDUM 1's 49 rows (finding E1) - $(tail -1 $T/k1.txt)" $?
bash $J $T/kecho > $T/k2.txt 2>&1; cmp -s $T/k1.txt $T/k2.txt; chk "the whole judgement twice: identical" $?
gcc -std=c99 -pedantic -Wall -Wextra -Werror -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -O0 -include kct/menu/kct_master_definition_sec1.c -include kct/menu/kct_master_definition_sec2.c -include kct/menu/kct_master_definition_kct.c kct/cc/stage1_4/shim14.c $T/echo.c -o $T/gecho 2>/dev/null; chk "the gcc witness (shim14, -Werror) builds the same source" $?
bash $J $T/gecho > $T/g1.txt 2>&1; [ "$(tail -1 $T/g1.txt)" = "VERDICT rows=268 diffs=0" ] && cmp -s $T/g1.txt $T/k1.txt; chk "the gcc witness: the same 268 rows, its judgement == KCT's line for line" $?
bash $J /bin/true > $T/n.txt 2>&1; [ "$(tail -1 $T/n.txt)" != "VERDICT rows=268 diffs=0" ]; chk "negative control: the judge flags a wrong binary (/bin/true: $(tail -1 $T/n.txt))" $?
rm -rf "$T"
echo "VERDICT checks=$ck failed=$bad"
