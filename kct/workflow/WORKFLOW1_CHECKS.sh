# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host bash, A-41): the checks behind kct/workflow/WORKFLOW_stdc_count_ones.txt; every build redone fresh; W5 judged by our own cartridge kct_bytes; paths are the cutter session's scratchpad
set -u
export LC_ALL=C
S=/tmp/claude-0/-home-user-Shakti-No-Dream-WithOut-The-Team/6c6f0ae9-8e35-5226-b4a9-359600d1f32c/scratchpad
Q=$S/quarantine
R=$Q/glibc_src/glibc-2.44
H=$S/pkg_kct/hypervision
WF=$H/kct/workflow
CP=$WF/glibc-2.44/stdlib
TS=$WF/tests
O=$S/wf1_chk
mkdir -p "$O"
n=0; bad=0
chk() { n=$((n+1)); if [ "$2" = "$3" ]; then echo "PASS C$n $1 [$2]"; else echo "FAIL C$n $1 [got $2, want $3]"; bad=$((bad+1)); fi; }
cd "$H" || exit 99
L="uc us ui ul ull"

head -n "$(wc -l < "$S/wf1_as_logged.txt")" kct/workflow/WORKFLOW_stdc_count_ones.txt | cmp -s - "$S/wf1_as_logged.txt"
chk "record unchanged above its PREDICT log line (cmp exit)" "$?" 0
ok=0; for s in $L; do h=$(sha256sum "$R/stdlib/stdc_count_ones_$s.c" | cut -d' ' -f1); grep -q "stdlib/stdc_count_ones_$s.c [0-9]* $h" kct/workflow/WORKFLOW_stdc_count_ones.txt && ok=$((ok+1)); done
chk "originals' sha256 as the record names them (untouched)" "$ok" 5
ok=0; for s in $L; do head -n 18 "$CP/stdc_count_ones_$s.c" | tail -n 17 | cmp -s - <(head -n 17 "$R/stdlib/stdc_count_ones_$s.c") && cmp -s "$CP/stdc_count_ones_$s.c" "$CP/stdc_count_ones_$s.c.txt" && ok=$((ok+1)); done
chk "copies keep GNU's license lines verbatim and match their twins" "$ok" 5

"$S/fnvchain" < kct/GATE_LOG_glibc_2.44.body.txt | cmp -s - kct/GATE_LOG_glibc_2.44.txt
chk "gate log chain verifies (fnvchain, cmp exit)" "$?" 0
w3=0; for s in $L; do c=$(grep -F "stdc_count_ones_$s.c(original,include-blanked)" kct/GATE_LOG_glibc_2.44.body.txt | grep -c 'm2=20 m0=- hex2=-'); [ "$c" = 2 ] && w3=$((w3+1)); done
chk "PREDICTION W3: each original refused by m2 error 20, variants A and B (gate log)" "$w3" 5
w3l=0; for s in $L; do awk 'NR==19 {print ""; next} {print}' "$R/stdlib/stdc_count_ones_$s.c" > "$O/orig.c"; ./layer6_m2/m2 < "$O/orig.c" > /dev/null 2> "$O/err"; b=$(sed -n 's/.*at byte \([0-9]*\).*/\1/p' "$O/err"); ln=$(( $(head -c "$b" "$O/orig.c" | tr -cd '\n' | wc -c) + 1 )); sed -n "${ln}p" "$O/orig.c" | grep -q "^(stdc_count_ones_$s)" && w3l=$((w3l+1)); done
chk "W3 rerun: the stop byte is on the (NAME) line, all five" "$w3l" 5
w1=0; for s in $L; do grep -F "| kct/workflow/glibc-2.44/stdlib/stdc_count_ones_$s.c | B | m2=0 m0=0 hex2=0" kct/GATE_LOG_glibc_2.44.body.txt > /dev/null && w1=$((w1+1)); done
chk "PREDICTION W1: each copy passes the gate alone, 0 0 0 (gate log)" "$w1" 5
w1r=0; for s in $L; do { cat "$CP/stdc_count_ones_$s.c"; printf '\nlong main() { return 0; }\n'; } > "$O/g.c"; ./layer6_m2/m2 < "$O/g.c" > "$O/g.m0" && ./layer5_m0/m0 < "$O/g.m0" > "$O/g.hex2" && ./layer3_hex2_gen2/hex2_gen2 < "$O/g.hex2" > "$O/g.bin" && w1r=$((w1r+1)); done
chk "W1 rerun now: each copy 0 0 0 with the harness line" "$w1r" 5

cat "$CP"/stdc_count_ones_uc.c "$CP"/stdc_count_ones_us.c "$CP"/stdc_count_ones_ui.c "$CP"/stdc_count_ones_ul.c "$CP"/stdc_count_ones_ull.c "$TS/count_ones_driver.c" > "$O/joined.c"
./layer6_m2/m2 < "$O/joined.c" > "$O/joined.m0" && ./layer5_m0/m0 < "$O/joined.m0" > "$O/joined.hex2" && ./layer3_hex2_gen2/hex2_gen2 < "$O/joined.hex2" > "$O/drv_m2"; bm=$?; chmod +x "$O/drv_m2"
GCC="gcc -std=c99 -pedantic -Wall -Wextra -Werror -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -O0"
$GCC -o "$O/drv_gcc" layer6_m2/tests/shim.c "$CP"/stdc_count_ones_uc.c "$CP"/stdc_count_ones_us.c "$CP"/stdc_count_ones_ui.c "$CP"/stdc_count_ones_ul.c "$CP"/stdc_count_ones_ull.c "$TS/count_ones_driver.c" 2> "$O/e1"; bg=$?
$GCC -mpopcnt -o "$O/drv_ref" layer6_m2/tests/shim.c "$TS/count_ones_reference.c" "$TS/count_ones_driver.c" 2> "$O/e2"; br=$?
chk "builds: m2 chain / gcc copies / gcc reference (exits) and gcc warning bytes" "$bm/$bg/$br/$(cat "$O/e1" "$O/e2" | wc -c)" "0/0/0/0"
chk "the m2 driver build is the one the run recorded (sha256)" "$(sha256sum "$O/drv_m2" | cut -d' ' -f1)" "0a50b5d465f9e15437210eabbec406ee3ab888f23b742f0a9f0a67af114df165"
chk "the reference uses the CPU's POPCNT: popcnt instructions / libgcc calls" "$(objdump -d "$O/drv_ref" | grep -c -w popcnt)/$(objdump -d "$O/drv_ref" | grep -c '__popcount')" "5/0"
"$O/drv_m2" > "$O/m2.txt"; x1=$?; "$O/drv_gcc" > "$O/gcc.txt"; x2=$?; "$O/drv_ref" > "$O/ref.txt"; x3=$?
chk "runs: exits m2/gcc/ref and lines" "$x1/$x2/$x3/$(wc -l < "$O/m2.txt")" "0/0/0/365984"
cmp -s "$O/m2.txt" "$O/gcc.txt"; a=$?; cmp -s "$O/m2.txt" "$O/ref.txt"; b=$?
chk "PREDICTION W2: m2 output == gcc output == reference output (cmp exits)" "$a/$b" "0/0"
chk "W2 output sha256 as the run recorded" "$(sha256sum "$O/m2.txt" | cut -d' ' -f1)" "f78c35199aeb55f53d6dfa67f28fcc21dcd1cbf846cfc75e498cc8f48af29e83"

sites=$(awk '/^mov_eax_imm32/ {last=$2} /^syscall/ {printf "%s ", last}' "$O/joined.m0")
calls="read $(grep -c '@sys_read' "$O/joined.m0") write $(grep -c '@sys_write' "$O/joined.m0") open $(grep -c '@sys_open' "$O/joined.m0") close $(grep -c '@sys_close' "$O/joined.m0") exit $(grep -c '@sys_exit' "$O/joined.m0")"
chk "PREDICTION W4: sites are the prelude's; calls reach write and exit only; raw 0f 05" "$sites|$calls|$(od -An -v -tx1 "$O/drv_m2" | tr -s ' \n' '  ' | grep -o '0f 05' | wc -l)" "%60 %0 %1 %2 %3 %60 |read 0 write 1 open 0 close 0 exit 1|6"

w5=0; for s in $L; do r=$(kct/kct_bytes < "$CP/stdc_count_ones_$s.c" | awk '$1=="COUNT" && $3!=0' | wc -l); hs=$(grep -c '^[[:space:]]*#' "$CP/stdc_count_ones_$s.c"); [ "$r" = 0 ] && [ "$hs" = 0 ] && w5=$((w5+1)); done
chk "PREDICTION W5: copies judged by kct_bytes - every category 0 (no byte above 127, no control, no trailing space) - and no # line" "$w5" 5

grep -v '^#' kct/STACKS_glibc_2.44.txt > "$O/st"
chk "stacks: originals REFUSED / copies ATOMS-MODIFIED" "$(grep -c '^REFUSED stdlib/stdc_count_ones_' "$O/st")/$(grep -c '^ATOMS-MODIFIED kct/workflow/glibc-2.44/stdlib/stdc_count_ones_' "$O/st")" "5/5"   # CORRECTION (2026-11-20): the copies moved ATOMS -> ATOMS-MODIFIED by ruling; was "copies ATOMS", grep "^ATOMS kct/workflow/..."
chk "registry of moves: BLOCKED -> REFUSED / NEW -> ATOMS lines for the family" "$(grep -c 'BLOCKED -> REFUSED | stdlib/stdc_count_ones_' funnel/REGISTRY_MOVES.txt)/$(grep -c 'NEW -> ATOMS | kct/workflow/glibc-2.44/stdlib/stdc_count_ones_' funnel/REGISTRY_MOVES.txt)" "5/5"
echo "VERDICT checks=$n failed=$bad"
