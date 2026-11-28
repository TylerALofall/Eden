# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | library batch 1 checks (test equipment, host bash, A-41): the predictions of kct/lib/LIB_BATCH_1_memory.txt, every build redone fresh; portable - each check prints what it got and what it wants; the last line is one VERDICT
# Run:  cd hypervision && bash kct/lib/BATCH1_CHECKS.sh
set -u
export LC_ALL=C
T=${TMPDIR:-/tmp}/kct_batch1_checks
rm -rf "${T:?}" && mkdir -p "$T"
n=0; bad=0
chk() { n=$((n+1)); if [ "$2" = "$3" ]; then echo "PASS B$n $1 [$2]"; else echo "FAIL B$n $1 [got $2, want $3]"; bad=$((bad+1)); fi; }
L="kct_memset kct_memcpy kct_memmove kct_memcmp"
GCC="gcc -std=c99 -pedantic -Wall -Wextra -Werror -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -O0"
M2=./layer6_m2/m2; M0=./layer5_m0/m0; HX=./layer3_hex2_gen2/hex2_gen2

# the record and the log
h=$(head -n 96 kct/lib/LIB_BATCH_1_memory.txt | sha256sum | cut -d' ' -f1)
grep -F -q "kct/lib/LIB_BATCH_1_memory.txt sha256 $h - logged before any code" hypervision_log_body.txt
chk "record unchanged above its PREDICT log line (sha256 of its first 96 lines is in the log)" "$?" 0
gcc -std=c99 -pedantic -Wall -Wextra -Werror -O2 -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -o "$T/fnvchain" tools/fnvchain.c
"$T/fnvchain" < hypervision_log_body.txt | cmp -s - hypervision_log.txt
chk "log chain verifies (fnvchain, cmp exit)" "$?" 0
ok=0; for f in $L; do cmp -s kct/lib/$f.c kct/lib/$f.c.txt && ok=$((ok+1)); done
chk "the four blocks and their twins identical" "$ok" 4

# M1 each block alone, with the harness line
ok=0; for f in $L; do { cat kct/lib/$f.c; printf '\nlong main() { return 0; }\n'; } > "$T/$f.g.c"; $M2 < "$T/$f.g.c" > "$T/$f.m0" && $M0 < "$T/$f.m0" > "$T/$f.hex2" && $HX < "$T/$f.hex2" > "$T/$f.bin" && ok=$((ok+1)); done
chk "M1 each block passes the gate alone (m2 0, m0 0, hex2 0)" "$ok" 4

# M2 M3 three builds, one output
cat kct/lib/kct_memset.c kct/lib/kct_memcpy.c kct/lib/kct_memmove.c kct/lib/kct_memcmp.c kct/lib/tests/mem_driver.c > "$T/joined.c"
$M2 < "$T/joined.c" > "$T/joined.m0" && $M0 < "$T/joined.m0" > "$T/joined.hex2" && $HX < "$T/joined.hex2" > "$T/drv_m2"; a=$?; chmod +x "$T/drv_m2"
$GCC -o "$T/drv_gcc" layer6_m2/tests/shim.c kct/lib/kct_memset.c kct/lib/kct_memcpy.c kct/lib/kct_memmove.c kct/lib/kct_memcmp.c kct/lib/tests/mem_driver.c 2> "$T/e1"; b=$?
$GCC -o "$T/drv_ref" layer6_m2/tests/shim.c kct/lib/tests/mem_reference.c kct/lib/tests/mem_driver.c 2> "$T/e2"; c=$?
chk "builds: m2 chain / gcc ours / gcc CPU reference (exits) and gcc warning bytes" "$a/$b/$c/$(cat "$T/e1" "$T/e2" | wc -c)" "0/0/0/0"
chk "the m2 driver build is the one the run recorded (sha256)" "$(sha256sum "$T/drv_m2" | cut -d' ' -f1)" "b88a78e47cb3702c494abac2e01cacd9558e3c37e0d3253530e69dff87817033"
"$T/drv_m2" > "$T/m2.txt"; x1=$?; "$T/drv_gcc" > "$T/gcc.txt"; x2=$?; "$T/drv_ref" > "$T/ref.txt"; x3=$?
chk "runs: exits m2/gcc/reference and lines" "$x1/$x2/$x3/$(wc -l < "$T/m2.txt")" "0/0/0/56553"
cmp -s "$T/m2.txt" "$T/gcc.txt"; a=$?; cmp -s "$T/m2.txt" "$T/ref.txt"; b=$?
chk "M2 m2 output == gcc output == CPU reference output (cmp exits)" "$a/$b" "0/0"
chk "M2 lines per section: C M O P S" "$(awk '{print $1}' "$T/m2.txt" | sort | uniq -c | awk '{printf "%s=%s ", $2, $1}')" "C=8704 M=41984 O=272 P=1785 S=3808 "
chk "M2 every returned pointer == dst (lines with flag 0)" "$(awk '$1!="P" && $5!="1"' "$T/m2.txt" | wc -l)" 0
grep '^O ' "$T/m2.txt" > "$T/o_m2.txt"; grep '^O ' "$T/ref.txt" > "$T/o_ref.txt"
chk "M3 the 272 memcpy overlap lines == rep movsb's (cmp exit / lines)" "$(cmp -s "$T/o_m2.txt" "$T/o_ref.txt"; echo $?)/$(wc -l < "$T/o_m2.txt")" "0/272"
chk "M2 output sha256 as the run recorded" "$(sha256sum "$T/m2.txt" | cut -d' ' -f1)" "fe5c238a498bd7c7f7c6f64f895dd5eef6361fbed2fdab703c1683713820e219"

# M4 - M7 judged on the blocks and on m2's output
ok=0; for f in $L; do [ "$(./kct/kct_bytes < kct/lib/$f.c | awk '$1=="COUNT" && $3!=0' | wc -l)" = 0 ] && [ "$(grep -c '^[[:space:]]*#' kct/lib/$f.c)" = 0 ] && ok=$((ok+1)); done
chk "M4 kct_bytes finds nothing (every COUNT 0) and no # line, all four" "$ok" 4
ok=0; for f in $L; do [ "$(grep -c '^call_rel32' "$T/$f.m0")" = 1 ] && ok=$((ok+1)); done
chk "M5 each block calls nothing (1 call_rel32 line: the prelude's call to main)" "$ok" 4
ok=0; for f in $L; do [ "$(awk '/^mov_eax_imm32/ {l=$2} /^syscall/ {printf "%s ", l}' "$T/$f.m0")" = "%60 %0 %1 %2 %3 %60 " ] && ok=$((ok+1)); done
chk "M6 each block carries only the prelude's six syscall sites" "$ok" 4
chk "M6 driver build: calls read/open/close/write/exit" "$(grep -c '@sys_read' "$T/joined.m0")/$(grep -c '@sys_open' "$T/joined.m0")/$(grep -c '@sys_close' "$T/joined.m0")/$(grep -c '@sys_write' "$T/joined.m0")/$(grep -c '@sys_exit' "$T/joined.m0")" "0/0/0/1/1"
mx=0; for f in $L; do v=$(grep '^sub_rsp_imm32' "$T/$f.m0" | sed 's/.*%0*//; s/^$/0/' | sort -n | tail -1); [ "$v" -gt "$mx" ] && mx=$v; done
chk "M7 largest stack frame in the four blocks under 4096" "$([ "$mx" -lt 4096 ] && echo yes)" "yes"
chk "kct_memmove compares unsigned in m2's output (signed set instructions / setbe)" "$(grep -c -E '^set(l|le|g|ge)_al' "$T/kct_memmove.m0")/$(grep -c '^setbe_al' "$T/kct_memmove.m0")" "0/1"

# the table, judged by the compiler
grep -E '^(memset|memcpy|memmove|memcmp) ' kct/lib/KCT_TABLE.txt > "$T/table"   # CORRECTION (batch 2): batch 1's four lines only; the whole table is checked in kct/lib/BATCH2_CHECKS.sh
chk "table: lines / distinct their names / our name = kct_ + their name / file = kct/lib/<our>.c" "$(wc -l < "$T/table")/$(awk '{print $1}' "$T/table" | sort -u | wc -l)/$(awk '$2=="kct_"$1' "$T/table" | wc -l)/$(awk '$3=="kct/lib/"$2".c"' "$T/table" | wc -l)" "4/4/4/4"
ok=0; while read -r their our file; do { cat "$file"; printf '\nlong main() { %s(0, 0, 0); return 0; }\n' "$our"; } | $M2 > "$T/t.m0" && $M0 < "$T/t.m0" > "$T/t.hex2" && $HX < "$T/t.hex2" > "$T/t.bin" && ok=$((ok+1)); done < "$T/table"
chk "table: each named file defines our name (file + one call builds 0/0/0)" "$ok" 4
{ cat kct/lib/kct_memset.c; printf '\nlong main() { kct_notdefined(0, 0, 0); return 0; }\n'; } | $M2 > "$T/n.m0"; a=$?; $M0 < "$T/n.m0" > "$T/n.hex2"; b=$?; $HX < "$T/n.hex2" > "$T/n.bin" 2> /dev/null; c=$?
chk "table negative control: a name the file lacks stops at hex2 (m2/m0/hex2 exits)" "$a/$b/$c" "0/0/7"
echo "VERDICT checks=$n failed=$bad"
