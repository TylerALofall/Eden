# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | review set 1 for the second lineage: the commands, runnable from the unpacked hypervision/ folder; each check prints what it got and what it wants; test equipment (host bash, A-41)
# Run:  cd hypervision && bash kct/REVIEW_SET_1_COMMANDS.sh
# Optional, for the GNU originals (check B6): put glibc-2.44.tar.xz from https://ftp.gnu.org/gnu/glibc/ in this folder first.
set -u
export LC_ALL=C
T=${TMPDIR:-/tmp}/kct_review_set_1
rm -rf "${T:?}" && mkdir -p "$T"
n=0; bad=0
chk() { n=$((n+1)); if [ "$2" = "$3" ]; then echo "PASS R$n $1 [$2]"; else echo "FAIL R$n $1 [got $2, want $3]"; bad=$((bad+1)); fi; }
CP=kct/workflow/glibc-2.44/stdlib
GCC="gcc -std=c99 -pedantic -Wall -Wextra -Werror -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -O0"

# 1. MANIFEST FIRST
sha256sum -c --quiet MANIFEST.sha256 > "$T/man.out" 2>&1
chk "1 manifest (exit / lines printed)" "$?/$(wc -l < "$T/man.out")" "0/0"
gcc -std=c99 -pedantic -Wall -Wextra -Werror -O2 -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -o "$T/fnvchain" tools/fnvchain.c
chk "1 fnvchain builds (exit)" "$?" 0
"$T/fnvchain" < hypervision_log_body.txt | cmp -s - hypervision_log.txt; a=$?
"$T/fnvchain" < kct/GATE_LOG_glibc_2.44.body.txt | cmp -s - kct/GATE_LOG_glibc_2.44.txt; b=$?
chk "1 log chains: hypervision log / gate log (cmp exits)" "$a/$b" "0/0"

# 2. BEHAVIOR SUITE - cartridge kct_bytes
./layer6_m2/m2 < kct/kct_bytes.c > "$T/kb.m0" && ./layer5_m0/m0 < "$T/kb.m0" > "$T/kb.hex2" && ./layer3_hex2_gen2/hex2_gen2 < "$T/kb.hex2" > "$T/kb.bin"
chk "2 kct_bytes rebuilt by m2 | m0 | hex2-gen2 (exit), == the shipped binary (cmp)" "$?/$(cmp -s "$T/kb.bin" kct/kct_bytes; echo $?)" "0/0"
for p in p1_all p2_empty p3_edge; do
  ./layer01_seed/seed < kct/probes_kct_bytes/$p.hex0 > "$T/$p.bin"; s=$?
  ./kct/kct_bytes < "$T/$p.bin" > "$T/$p.out"; e=$?
  chk "2 probe $p: seed exit / kct_bytes exit / output == expected (cmp)" "$s/$e/$(cmp -s "$T/$p.out" kct/probes_kct_bytes/$p.expected; echo $?)" "0/0/0"
done
./kct/kct_bytes < / > /dev/null; r3=$?; ./kct/kct_bytes < "$T/p1_all.bin" >&-; r4=$?
chk "2 error exits: failed read / failed write" "$r3/$r4" "3/4"

# 3. THE SPEC'S OWN CHECK (kct/CARTRIDGE_kct_bytes.txt, HOW IT IS JUDGED 2): gcc + shim prints the same
$GCC -o "$T/kb_gcc" layer6_m2/tests/shim.c kct/kct_bytes.c 2> "$T/kb_gcc.err"
chk "3 gcc + shim builds kct_bytes (exit / warning bytes)" "$?/$(wc -c < "$T/kb_gcc.err")" "0/0"
ok=0; for p in p1_all p2_empty p3_edge; do "$T/kb_gcc" < "$T/$p.bin" | cmp -s - kct/probes_kct_bytes/$p.expected && ok=$((ok+1)); done
chk "3 gcc build == expected on the three probes" "$ok" 3

# 4. REASONS MUST FIT - read by hand: kct/probes_kct_bytes/p1_all.hex0 names every byte and its expected hit;
#    kct/workflow/WORKFLOW_stdc_count_ones.txt WHY: the m2 forms behind it, re-probed here:
printf 'unsigned int (f) (unsigned int x) { return x; }\nlong main() { return f(3); }\n' | ./layer6_m2/m2 > /dev/null 2> "$T/r1.err"; a=$?
printf 'unsigned int g (unsigned long long int x) { return 1; }\nlong main() { return g(3); }\n' | ./layer6_m2/m2 > /dev/null 2> "$T/r2.err"; b=$?
printf 'unsigned int h (unsigned long int x) { return 1; }\nlong main() { return h(3); }\n' | ./layer6_m2/m2 > /dev/null 2> "$T/r4.err"; c=$?
printf 'unsigned int h (unsigned long x) { return 1; }\nlong main() { return h(3); }\n' | ./layer6_m2/m2 > /dev/null 2> "$T/r3.err"; d=$?
chk "4 m2 on (NAME) / long long / long int / unsigned long (exits)" "$a/$b/$c/$d" "20/20/20/0"

# 5. COUNTS ENUMERATED - WORKFLOW 1
ok=0; for s in uc us ui ul ull; do cmp -s $CP/stdc_count_ones_$s.c $CP/stdc_count_ones_$s.c.txt && ok=$((ok+1)); done
chk "5 the five copies and their twins identical" "$ok" 5
ok=0; for s in uc us ui ul ull; do { cat $CP/stdc_count_ones_$s.c; printf '\nlong main() { return 0; }\n'; } | ./layer6_m2/m2 > "$T/g.m0" && ./layer5_m0/m0 < "$T/g.m0" > "$T/g.hex2" && ./layer3_hex2_gen2/hex2_gen2 < "$T/g.hex2" > "$T/g.bin" && ok=$((ok+1)); done
chk "5 each copy passes the gate alone (harness line, 0 0 0)" "$ok" 5
cat $CP/stdc_count_ones_uc.c $CP/stdc_count_ones_us.c $CP/stdc_count_ones_ui.c $CP/stdc_count_ones_ul.c $CP/stdc_count_ones_ull.c kct/workflow/tests/count_ones_driver.c > "$T/joined.c"
./layer6_m2/m2 < "$T/joined.c" > "$T/j.m0" && ./layer5_m0/m0 < "$T/j.m0" > "$T/j.hex2" && ./layer3_hex2_gen2/hex2_gen2 < "$T/j.hex2" > "$T/drv_m2"; a=$?; chmod +x "$T/drv_m2"
$GCC -o "$T/drv_gcc" layer6_m2/tests/shim.c $CP/stdc_count_ones_uc.c $CP/stdc_count_ones_us.c $CP/stdc_count_ones_ui.c $CP/stdc_count_ones_ul.c $CP/stdc_count_ones_ull.c kct/workflow/tests/count_ones_driver.c; b=$?
$GCC -mpopcnt -o "$T/drv_ref" layer6_m2/tests/shim.c kct/workflow/tests/count_ones_reference.c kct/workflow/tests/count_ones_driver.c; c=$?
chk "5 three builds: m2 / gcc copies / gcc reference (exits)" "$a/$b/$c" "0/0/0"
"$T/drv_m2" > "$T/m2.txt"; "$T/drv_gcc" > "$T/gcc.txt"; "$T/drv_ref" > "$T/ref.txt"
chk "5 lines / m2==gcc / m2==reference / output sha256" "$(wc -l < "$T/m2.txt")/$(cmp -s "$T/m2.txt" "$T/gcc.txt"; echo $?)/$(cmp -s "$T/m2.txt" "$T/ref.txt"; echo $?)/$(sha256sum "$T/m2.txt" | cut -d' ' -f1)" "365984/0/0/f78c35199aeb55f53d6dfa67f28fcc21dcd1cbf846cfc75e498cc8f48af29e83"
ok=0; for s in uc us ui ul ull; do [ "$(./kct/kct_bytes < $CP/stdc_count_ones_$s.c | awk '$1=="COUNT" && $3!=0' | wc -l)" = 0 ] && ok=$((ok+1)); done
chk "5 kct_bytes finds nothing in any copy (every COUNT 0)" "$ok" 5

# 6. ORACLE INDEPENDENCE: the reference is the CPU's POPCNT instruction, not a library
chk "6 popcnt instructions in the reference / calls to libgcc __popcount" "$(objdump -d "$T/drv_ref" | grep -c -w popcnt)/$(objdump -d "$T/drv_ref" | grep -c '__popcount')" "5/0"
if [ -f glibc-2.44.tar.xz ]; then
  echo '37f600f2bef3c5e8300147059568b2a2e40a7ad6ccc65ce942556d49429cc667  glibc-2.44.tar.xz' | sha256sum -c --quiet; a=$?
  tar -xJf glibc-2.44.tar.xz -C "$T" glibc-2.44/stdlib/stdc_count_ones_uc.c glibc-2.44/stdlib/stdc_count_ones_us.c glibc-2.44/stdlib/stdc_count_ones_ui.c glibc-2.44/stdlib/stdc_count_ones_ul.c glibc-2.44/stdlib/stdc_count_ones_ull.c; b=$?
  ok=0; for s in uc us ui ul ull; do h=$(sha256sum "$T/glibc-2.44/stdlib/stdc_count_ones_$s.c" | cut -d' ' -f1); grep -q "$h" kct/workflow/WORKFLOW_stdc_count_ones.txt && ok=$((ok+1)); done
  chk "6 tarball sha256 (exit) / 5 originals extracted (exit) / their sha256 in the record" "$a/$b/$ok" "0/0/5"
  ok=0; for s in uc us ui ul ull; do awk 'NR==19 {print ""; next} {print}' "$T/glibc-2.44/stdlib/stdc_count_ones_$s.c" | ./layer6_m2/m2 > /dev/null 2> "$T/o.err"; [ $? = 20 ] && ok=$((ok+1)); done
  chk "6 each original (include blanked) refused by m2 error 20" "$ok" 5
else
  echo "SKIPPED R-B6: glibc-2.44.tar.xz not in this folder (the originals' checks)"
fi

# 7. SYSCALL AUDIT
chk "7 kct_bytes: syscall sites (eax before each)" "$(awk '/^mov_eax_imm32/ {l=$2} /^syscall/ {printf "%s ", l}' "$T/kb.m0")" "%60 %0 %1 %2 %3 %60 "
chk "7 kct_bytes: calls to open or close / raw 0f 05 pairs" "$(grep -c -E '@sys_(open|close)' "$T/kb.m0")/$(od -An -v -tx1 kct/kct_bytes | tr -s ' \n' '  ' | grep -o '0f 05' | wc -l)" "0/6"
chk "7 WORKFLOW 1 driver: calls read, open, close / write / exit" "$(grep -c -E '@sys_(read|open|close)' "$T/j.m0")/$(grep -c '@sys_write' "$T/j.m0")/$(grep -c '@sys_exit' "$T/j.m0")" "0/1/1"

# 8. STAMP DISCIPLINE - stacks and moves as the records say
grep -v '^#' kct/STACKS_glibc_2.44.txt | awk '{print $1}' | sort | uniq -c | awk '{printf "%s=%s ", $2, $1}' > "$T/st"
chk "8 stacks" "$(cat "$T/st")" "ATOMS=221 ATOMS-MODIFIED=5 DERIVED=9 QUARANTINE=11 REFUSED=5 "   # CORRECTION (2026-11-20): the 5 modified copies moved ATOMS -> ATOMS-MODIFIED by ruling after this set was verified; was "ATOMS=226 DERIVED=9 QUARANTINE=11 REFUSED=5 "
echo "VERDICT checks=$n failed=$bad"
