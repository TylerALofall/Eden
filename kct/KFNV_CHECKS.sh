# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | cartridge kct_fnvchain checks (test equipment, host bash, A-41): the predictions of kct/CARTRIDGE_kct_fnvchain.txt; portable - each check prints what it got and what it wants; the last line is one VERDICT
# Run:  cd hypervision && bash kct/KFNV_CHECKS.sh
set -u
export LC_ALL=C
T=${TMPDIR:-/tmp}/kct_kfnv_checks
rm -rf "${T:?}" && mkdir -p "$T"
n=0; bad=0
chk() { n=$((n+1)); if [ "$2" = "$3" ]; then echo "PASS K$n $1 [$2]"; else echo "FAIL K$n $1 [got $2, want $3]"; bad=$((bad+1)); fi; }
./layer6_m2/m2 < kct/kct_fnvchain.c > "$T/k.m0" && ./layer5_m0/m0 < "$T/k.m0" > "$T/k.hex2" && ./layer3_hex2_gen2/hex2_gen2 < "$T/k.hex2" > "$T/kct_fnvchain"; a=$?; chmod +x "$T/kct_fnvchain"; K=$T/kct_fnvchain
chk "K1 built by m2 | m0 | hex2-gen2 (exit) / ELF magic / == the shipped kct/kct_fnvchain (cmp) / == its twin (cmp)" "$a/$(od -An -c -N4 $K | tr -d ' ')/$(cmp -s $K kct/kct_fnvchain; echo $?)/$(cmp -s kct/kct_fnvchain.c kct/kct_fnvchain.c.txt; echo $?)" "0/177ELF/0/0"
h=$(head -n 36 kct/CARTRIDGE_kct_fnvchain.txt | sha256sum | cut -d' ' -f1)
grep -F -q "kct/CARTRIDGE_kct_fnvchain.txt sha256 $h - logged before any code" hypervision_log_body.txt
chk "record unchanged above its PREDICT log line (sha256 of its first 36 lines is in the log)" "$?" 0
chk "K1 kct_bytes nonzero categories / # lines / calls read, write, open, close / largest frame under 4096" "$(./kct/kct_bytes < kct/kct_fnvchain.c | awk '$1=="COUNT" && $3!=0' | wc -l)/$(grep -c '^[[:space:]]*#' kct/kct_fnvchain.c)/$(grep -c '@sys_read' "$T/k.m0")$(grep -c '@sys_write' "$T/k.m0")$(grep -c '@sys_open' "$T/k.m0")$(grep -c '@sys_close' "$T/k.m0")/$([ "$(grep '^sub_rsp_imm32' "$T/k.m0" | sed 's/.*%0*//; s/^$/0/' | sort -n | tail -1)" -lt 4096 ] && echo yes)" "0/0/1100/yes"
chk "K2 published FNV-1a 64 vectors: abc / the empty line" "$(printf 'abc\n' | $K)/$(printf '\n' | $K)" "abc | fnv64=e71fa2190541574b/ | fnv64=cbf29ce484222325"
$K < hypervision_log_body.txt | cmp -s - hypervision_log.txt; a=$?; $K < kct/GATE_LOG_glibc_2.44.body.txt | cmp -s - kct/GATE_LOG_glibc_2.44.txt; b=$?
chk "K3 both shipped chained logs re-derived by the KCT build (cmp exits)" "$a/$b" "0/0"
gcc -std=c99 -pedantic -Wall -Wextra -Werror -O2 -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -o "$T/old" tools/fnvchain.c; O=$T/old
$K < hypervision_log_body.txt > "$T/k.txt"; $O < hypervision_log_body.txt > "$T/o.txt"
chk "K3 the KCT build == the old gcc-built tools/fnvchain on the whole log (cmp)" "$(cmp -s "$T/k.txt" "$T/o.txt"; echo $?)" 0
printf 'abc' > "$T/nonl"; head -c 4097 /dev/zero | tr '\0' 'x' > "$T/l4097"; printf '\n' >> "$T/l4097"; head -c 4096 /dev/zero | tr '\0' 'x' > "$T/l4096"; printf '\n' >> "$T/l4096"
e=""; for t in nonl l4097 l4096; do $K < "$T/$t" > /dev/null; a=$?; $O < "$T/$t" > /dev/null; b=$?; e="$e$a$b "; done; $K < / > /dev/null; a=$?; $O < / > /dev/null; b=$?; e="$e$a$b "; printf 'a\n' | $K >&-; a=$?; printf 'a\n' | $O >&-; b=$?; e="$e$a$b"
chk "K4 exit codes, KCT build then old tool: no final newline / 4097-byte line / 4096-byte line / stdin a directory / stdout closed" "$e" "44 22 00 33 55"
echo "VERDICT checks=$n failed=$bad"
