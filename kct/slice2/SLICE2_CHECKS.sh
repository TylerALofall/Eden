# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | SLICE2_CHECKS: the first system-call actions (kct_read, kct_write) judged by part B's 33 blind vectors and K3's 17 (the second blind set, part_b_k3), replayed; and v2 (vote 6-B codes, part_a_v2) judged by K3's re-derived 17 (part_b_k3_v2) (host bash, A-41: EYES ONLY)
# Run from the hypervision root:  bash kct/slice2/SLICE2_CHECKS.sh
D=kct/slice2
T=$(mktemp -d) || exit 1
H=$(pwd)
ck=0
bad=0
chk() { ck=$((ck + 1)); if [ "$2" -eq 0 ]; then echo "PASS $1"; else bad=$((bad + 1)); echo "FAILED $1 (code $2)"; fi; }
cat $D/judge_head.c $D/part_a/kct_read.c $D/part_a/kct_write.c $D/judge_body.c > $T/judge.c
./kct/cc/kct_cc $T/judge.c 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/judge
e="${PIPESTATUS[*]}"; [ "$e" = "0 0 0" ]; chk "the judge (part B's vectors on part A) built by KCT, exits $e" $?
chmod +x $T/judge
(cd $D/part_b && $T/judge < in.txt > $T/out1.txt 2> $T/rep1.txt); chk "run 1 exits 0" $?
(cd $D/part_b && $T/judge < in.txt > $T/out2.txt 2> $T/rep2.txt); chk "run 2 exits 0" $?
cmp -s $T/rep1.txt $T/rep2.txt && cmp -s $T/out1.txt $T/out2.txt; chk "replay: run 1 == run 2 (report and fd 1)" $?
cmp -s $T/rep1.txt $D/part_b/expect_report.txt; chk "the report == part B's expect_report.txt (33 vectors)" $?
cmp -s $T/out1.txt $D/part_b/expect_out.txt; chk "fd 1 == part B's expect_out.txt" $?
K=$D/part_b_k3
cat $D/judge_k3_head.c $D/part_a/kct_read.c $D/part_a/kct_write.c $D/judge_k3_body.c > $T/judgek.c
./kct/cc/kct_cc $T/judgek.c 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/judgek
e="${PIPESTATUS[*]}"; [ "$e" = "0 0 0" ]; chk "the second judge (K3's 17 vectors on part A) built by KCT, exits $e" $?
chmod +x $T/judgek
(cd $K && $T/judgek < in.txt > $T/kout1.txt 2> $T/krep1.txt); chk "K3 run 1 exits 0" $?
(cd $K && $T/judgek < in.txt > $T/kout2.txt 2> $T/krep2.txt); chk "K3 run 2 exits 0" $?
cmp -s $T/krep1.txt $T/krep2.txt && cmp -s $T/kout1.txt $T/kout2.txt; chk "K3 replay: run 1 == run 2 (report and fd 1)" $?
cmp -s $T/krep1.txt $K/expect_report.txt; chk "the report == K3's expect_report.txt (17 vectors)" $?
cmp -s $T/kout1.txt $K/expect_out.txt; chk "fd 1 == K3's expect_out.txt" $?
./kct/cc/kct_cc $K/oracle.c 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/oraclek
e="${PIPESTATUS[*]}"; chmod +x $T/oraclek
[ "$e" = "0 0 0" ] && (cd $K && $T/oraclek < in.txt > $T/oout.txt 2> $T/orep.txt) && cmp -s $T/orep.txt $K/expect_report.txt && cmp -s $T/oout.txt $K/expect_out.txt; chk "K3's own oracle, built by KCT ($e), reproduces her two expect files" $?
V=$D/part_a_v2
cat $D/judge_k3_head.c $V/kct_read.c $V/kct_write.c $D/judge_k3_body.c > $T/judgev2.c
./kct/cc/kct_cc $T/judgev2.c 3>&- < /dev/null 2>/dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > $T/judgev2
e="${PIPESTATUS[*]}"; [ "$e" = "0 0 0" ]; chk "the v2 judge (K3's 17 on Gemini's v2 atoms, codes -4097..-4100) built by KCT, exits $e" $?
chmod +x $T/judgev2
(cd $K && $T/judgev2 < in.txt > $T/vout1.txt 2> $T/vrep1.txt); chk "v2 run 1 exits 0" $?
(cd $K && $T/judgev2 < in.txt > $T/vout2.txt 2> $T/vrep2.txt); chk "v2 run 2 exits 0" $?
cmp -s $T/vrep1.txt $T/vrep2.txt && cmp -s $T/vout1.txt $T/vout2.txt; chk "v2 replay: run 1 == run 2 (report and fd 1)" $?
cmp -s $T/vrep1.txt $D/part_b_k3_v2/expect_report_v2.txt; chk "the v2 report == K3's expect_report_v2.txt (17 vectors)" $?
cmp -s $T/vout1.txt $K/expect_out.txt; chk "v2 fd 1 == K3's expect_out.txt (unchanged by 6-B)" $?
rm -rf "$T"
echo "VERDICT checks=$ck failed=$bad"
