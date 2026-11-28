# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host bash, A-41): the checks behind kct/CARTRIDGE_kct_bytes.txt; paths are the cutter session's scratchpad; each check prints the value it compared; predictions scored as written
set -u
export LC_ALL=C
S=/tmp/claude-0/-home-user-Shakti-No-Dream-WithOut-The-Team/6c6f0ae9-8e35-5226-b4a9-359600d1f32c/scratchpad
Q=$S/quarantine
H=$S/pkg_kct/hypervision
B=$S/cart_build
PR=$S/cart_probes
PER=$Q/kb_perfile.txt
HITS=$Q/kb_hits.txt
HOSTPER=$Q/bytescan_perfile.txt
HOSTHITS=$Q/bytescan_hits.txt
n=0; bad=0
chk() { n=$((n+1)); if [ "$2" = "$3" ]; then echo "PASS C$n $1 [$2]"; else echo "FAIL C$n $1 [got $2, want $3]"; bad=$((bad+1)); fi; }
cd "$H" || exit 99

head -n "$(wc -l < "$S/cart_as_logged.txt")" kct/CARTRIDGE_kct_bytes.txt | cmp -s - "$S/cart_as_logged.txt"
chk "spec record unchanged since its PREDICT log line (cmp exit)" "$?" 0
cmp -s kct/kct_bytes.c kct/kct_bytes.c.txt
chk "source and its .txt twin identical (cmp exit)" "$?" 0
./layer6_m2/m2 < kct/kct_bytes.c > "$Q/chk_kb.m0" && ./layer5_m0/m0 < "$Q/chk_kb.m0" > "$Q/chk_kb.hex2" && ./layer3_hex2_gen2/hex2_gen2 < "$Q/chk_kb.hex2" > "$Q/chk_kb.bin"
chk "K1: rebuild by m2 | m0 | hex2-gen2 (exit) and sha256 of the result" "$?/$(sha256sum "$Q/chk_kb.bin" | cut -d' ' -f1)" "0/8276cc051e60680f5b0a4eb754f25c99c21150369f6032e2d400bf64134a0aba"
cmp -s "$Q/chk_kb.bin" "$B/kct_bytes"
chk "the rebuilt binary == the binary that ran (cmp exit)" "$?" 0
gcc -std=c99 -pedantic -Wall -Wextra -Werror -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -O0 -o "$Q/chk_kb_gcc" layer6_m2/tests/shim.c kct/kct_bytes.c 2> "$Q/chk_gcc.err"
chk "K1: gcc + shim -Werror (exit) / warning bytes" "$?/$(wc -c < "$Q/chk_gcc.err")" "0/0"

sites=$(awk '/^mov_eax_imm32/ {last=$2} /^syscall/ {printf "%s ", last}' "$Q/chk_kb.m0")
reach=$(grep -c -E '@sys_open|@sys_close' "$Q/chk_kb.m0")
raw=$(od -An -v -tx1 "$Q/chk_kb.bin" | tr -s ' \n' '  ' | grep -o '0f 05' | wc -l)
chk "syscall sites (eax before each) / calls to open or close / raw 0f 05 pairs" "$sites/$reach/$raw" "%60 %0 %1 %2 %3 %60 /0/6"

for p in p1_all p2_empty p3_edge; do
  "$B/kct_bytes" < "$PR/$p.bin" > "$Q/chk_$p.m2"; r1=$?
  "$Q/chk_kb_gcc" < "$PR/$p.bin" > "$Q/chk_$p.gcc"; r2=$?
  cmp -s "$Q/chk_$p.m2" "$Q/chk_$p.gcc"; a=$?
  cmp -s "$Q/chk_$p.m2" "$PR/$p.expected"; e=$?
  chk "K2 probe $p: exit m2/gcc, m2==gcc, m2==expected (cmp exits)" "$r1/$r2/$a/$e" "0/0/0/0"
done
grep -q "$(sha256sum "$PR/p1_all.expected" | cut -d' ' -f1)" hypervision_log_body.txt
chk "probe 1 expected output sha256 is in the log (logged before the run; grep exit)" "$?" 0
"$B/kct_bytes" < / > /dev/null; r3=$?; "$B/kct_bytes" < "$PR/p1_all.bin" >&-; r4=$?
chk "exit 3 on a failed read / exit 4 on a failed write" "$r3/$r4" "3/4"

chk "files run / with exit 0" "$(wc -l < "$PER")/$(awk '$NF==0' "$PER" | wc -l)" "24842/24842"
join <(awk '{print $1 "|" $2, $6, $7, $11}' "$PER" | sort) <(awk '{print $1 "|" $2, $5, $6}' "$HOSTPER" | sort) > "$Q/chk_join.txt"
chk "every file matched to the host scan (join rows)" "$(wc -l < "$Q/chk_join.txt")" 24842
# chk_join columns: key cart_bidi cart_zw cart_badutf8 host_bidi host_zw
chk "K4: valid UTF-8 files where BIDI or ZERO_WIDTH differ from the host scan" "$(awk '$4==0 && ($2!=$5 || $3!=$6)' "$Q/chk_join.txt" | wc -l)" 0
awk '$4=="CONTROL" {print $1 "|" $2 "|" $6}' "$HOSTHITS" | sort > "$Q/chk_hostctl"
awk '($3=="C" || $3=="BUILD") && $5=="CONTROL" {print $1 "|" $2 "|" $7}' "$HITS" | sort > "$Q/chk_cartctl"
chk "K4: control-byte offsets in C and build files, cartridge vs host (cmp exit) / count" "$(cmp -s "$Q/chk_hostctl" "$Q/chk_cartctl"; echo $?)/$(wc -l < "$Q/chk_cartctl")" "0/$(wc -l < "$Q/chk_hostctl")"
chk "K5: TAG characters, both trees" "$(awk '{s+=$8} END{print s+0}' "$PER")" 0
chk "K5: VARSEL in C and build files" "$(awk '($3=="C" || $3=="BUILD") {s+=$9} END{print s+0}' "$PER")" 0
chk "K5: INVISIBLE in C files" "$(awk '$3=="C" {s+=$10} END{print s+0}' "$PER")" 0
grep -v '^#' kct/STACKS_glibc_2.44.txt | awk '$1=="ATOMS" || $1=="DERIVED" {print "glibc-2.44|" $2}' | sort > "$Q/chk_main"
tw=$(awk '{print $1 "|" $2, $12}' "$PER" | sort | join - "$Q/chk_main" | awk '$2>0' | wc -l)
few=no; [ "$tw" -lt 10 ] && few=yes
chk "K6: main-set files with a trailing-whitespace line ($tw of $(wc -l < "$Q/chk_main")), fewer than 10" "$few" yes
chk "PREDICTION K3 as written: syscall sites only 0, 1 and 60" "$sites" "%60 %0 %1 %60 "
echo "VERDICT checks=$n failed=$bad"
