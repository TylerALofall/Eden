# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | L0 step two checks (test equipment, host bash, A-41): the predictions of kct/l0/L0_STEP2_BUILD.txt, every build redone fresh, the boots under GRUB + QEMU; portable - each check prints what it got and what it wants; the last line is one VERDICT
# Run:  cd hypervision && bash kct/l0/L0_STEP2_CHECKS.sh
# Host tools (declared eyes): gcc, as, ld, objcopy, readelf, od, grub-mkrescue (+ xorriso, grub-pc-bin), qemu-system-x86_64, timeout. Without grub-mkrescue or QEMU the boot checks print SKIPPED.
set -u
export LC_ALL=C
T=${TMPDIR:-/tmp}/kct_l0_step2_checks
rm -rf "${T:?}" && mkdir -p "$T"
n=0; bad=0
chk() { n=$((n+1)); if [ "$2" = "$3" ]; then echo "PASS L2.$n $1 [$2]"; else echo "FAIL L2.$n $1 [got $2, want $3]"; bad=$((bad+1)); fi; }
GCC="gcc -std=c99 -pedantic -Wall -Wextra -Werror -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -O0"
M2=./layer6_m2/m2; M0=./layer5_m0/m0; HX=./layer3_hex2_gen2/hex2_gen2
P="hello_bm guard_bm panic_bm"

$M2 < kct/kct_fnvchain.c > "$T/f.m0" && $M0 < "$T/f.m0" > "$T/f.hex2" && $HX < "$T/f.hex2" > "$T/kct_fnvchain"; chmod +x "$T/kct_fnvchain"
"$T/kct_fnvchain" < hypervision_log_body.txt | cmp -s - hypervision_log.txt
chk "log chain verifies with the KCT-built kct_fnvchain (cmp exit)" "$?" 0
h=$(head -n 46 kct/l0/L0_STEP2_BUILD.txt | sha256sum | cut -d' ' -f1)
grep -F -q "kct/l0/L0_STEP2_BUILD.txt sha256 $h - logged before any code" hypervision_log_body.txt
chk "record unchanged above its PREDICT log line (sha256 of its first 46 lines is in the log)" "$?" 0
chk "twins identical: kct_front2.c, panic_bm.c" "$(cmp -s kct/l0/kct_front2.c kct/l0/kct_front2.c.txt; echo $?)$(cmp -s kct/l0/panic_bm.c kct/l0/panic_bm.c.txt; echo $?)" "00"
ok=0; for f in kct/l0/kct_front2.c kct/l0/panic_bm.c; do [ "$(./kct/kct_bytes < $f | awk '$1=="COUNT" && $3!=0' | wc -l)" = 0 ] && [ "$(grep -c '^[[:space:]]*#' $f)" = 0 ] && ok=$((ok+1)); done
chk "Q7 kct_bytes finds nothing and no # line: kct_front2.c, panic_bm.c" "$ok" 2
chk "kct_front2.c keeps kct_front.c's M2.c template exactly (diff exit)" "$(diff <(sed -n '/^void tpl(void) {$/,/^}$/p' kct/l0/kct_front.c) <(sed -n '/^void tpl(void) {$/,/^}$/p' kct/l0/kct_front2.c) > /dev/null; echo $?)" 0

$M2 < kct/l0/kct_front2.c > "$T/kf.m0" && $M0 < "$T/kf.m0" > "$T/kf.hex2" && $HX < "$T/kf.hex2" > "$T/kct_front2"; a=$?; chmod +x "$T/kct_front2"
chk "Q1 kct_front2 by m2 (exit) / ELF magic / == the shipped kct/l0/kct_front2 (cmp)" "$a/$(od -An -c -N4 "$T/kct_front2" | tr -d ' ')/$(cmp -s "$T/kct_front2" kct/l0/kct_front2; echo $?)" "0/177ELF/0"
$GCC -o "$T/kct_front2_gcc" layer6_m2/tests/shim.c kct/l0/kct_front2.c 2> "$T/w"
chk "Q1 kct_front2 by gcc + shim (exit / warning bytes)" "$?/$(wc -c < "$T/w")" "0/0"
ok=0; for p in $P; do $M2 < kct/l0/$p.c > "$T/$p.m0" && "$T/kct_front2" < "$T/$p.m0" > "$T/$p.bm.m0" && "$T/kct_front2_gcc" < "$T/$p.m0" > "$T/$p.bmg.m0" && cmp -s "$T/$p.bm.m0" "$T/$p.bmg.m0" && $M0 < "$T/$p.bm.m0" > "$T/$p.hex2" && $HX < "$T/$p.hex2" > "$T/$p.elf" && cmp -s "$T/$p.elf" kct/l0/step2/$p.elf && ok=$((ok+1)); done
chk "Q1 Q2 the three programs: m2, kct_front2 (m2 == gcc output), m0, hex2 all 0, image == the shipped kct/l0/step2/*.elf" "$ok" 3
sed '0,/^%1 %5$/s//%1 %7/' "$T/hello_bm.m0" > "$T/bad.m0"; "$T/kct_front2" < "$T/bad.m0" > /dev/null; a=$?
printf 'long main() { sys_write(1, "x", 1); return 0; }\n' | $M2 > "$T/sys.m0"; "$T/kct_front2" < "$T/sys.m0" > /dev/null; b=$?
chk "Q1 refusals: one front byte changed / a call to sys_write (exits)" "$a/$b" "5/8"
gcc -std=c99 -pedantic -Wall -Wextra -Werror -O2 -o "$T/vbc3" kct/l0/eyes/verify_boot_contract_v3.c 2> /dev/null
ok=0; for p in $P; do "$T/vbc3" "$T/$p.elf" > /dev/null 2>&1 && ok=$((ok+1)); done
chk "Q2 verify_boot_contract v3 PASS on the three images" "$ok" 3
chk "Q2 hello_bm: entry / section headers at / count / PT_LOAD 3 memsz" "$(readelf -hW "$T/hello_bm.elf" | awk -F: '/Entry point/ {gsub(/ /,"",$2); e=$2} /Start of section headers/ {split($2,a," "); s=a[1]} /Number of section headers/ {gsub(/ /,"",$2); c=$2} END {printf "%s/%s/%s", e, s, c}')/$(readelf -lW "$T/hello_bm.elf" | awk '$1=="LOAD" && $3=="0x0000000000500000" {print $6}')" "0x400100/1152/1/0x00e000"
ok=0; for p in $P; do sz=$(grep -m1 -E '^%[0-9]{10} %0$' "$T/$p.m0" | cut -c2-11); [ "$(od -An -t u8 -j 96 -N 8 "$T/$p.elf" | tr -d ' ')" = "$(wc -c < "$T/$p.elf" | tr -d ' ')" ] && [ "$(wc -c < "$T/$p.elf")" = "$((10#$sz - 298 + 1216))" ] && ok=$((ok+1)); done
chk "Q2 code p_filesz == file length == m2's size - 298 + 1216, all three" "$ok" 3
chk "Q2 raw 0f 05 pairs in the three images" "$(cat "$T"/*.elf | od -An -v -tx1 | tr -s ' \n' '  ' | grep -o '0f 05' | wc -l)" 0
as --64 -o "$T/fo2.o" kct/l0/tests/front2_oracle.S && ld -m elf_x86_64 -Ttext=0x400100 -e kf_stub32 -o "$T/fo2.elf" "$T/fo2.o" && objcopy -O binary -j .text "$T/fo2.elf" "$T/fo2.bin"
chk "Q3 the oracle builds (exit) / bytes / its call fn_main at 0x250" "$?/$(wc -c < "$T/fo2.bin")/$(od -An -tx1 -j $((0x150)) -N 1 "$T/fo2.bin" | tr -d ' ')" "0/960/e8"
ok=0; for p in $P; do tail -c +257 "$T/$p.elf" | head -c 960 > "$T/a.bin"; cp "$T/fo2.bin" "$T/b.bin"; for x in a b; do printf '\0\0\0\0' | dd of="$T/$x.bin" bs=1 seek=$((0x151)) conv=notrunc 2>/dev/null; done; cmp -s "$T/a.bin" "$T/b.bin" && ok=$((ok+1)); done
chk "Q3 all 960 front bytes 0x100-0x4BF == GNU as + ld, call target 0x251-0x254 masked (three images)" "$ok" 3

if command -v grub-mkrescue > /dev/null && command -v qemu-system-x86_64 > /dev/null; then
  for p in $P; do rm -rf "$T/iso_$p"; mkdir -p "$T/iso_$p/boot/grub"; cp "$T/$p.elf" "$T/iso_$p/boot/kernel.elf"; printf 'set timeout=0\nset default=0\nmenuentry "kct" {\n    multiboot2 /boot/kernel.elf\n    boot\n}\n' > "$T/iso_$p/boot/grub/grub.cfg"; grub-mkrescue -o "$T/$p.iso" "$T/iso_$p" > /dev/null 2>&1; rm -f "$T/com1_$p.txt"; timeout 30 qemu-system-x86_64 -cdrom "$T/$p.iso" -serial file:"$T/com1_$p.txt" -display none -no-reboot -m 128M -d int,cpu_reset -D "$T/q_$p.log" > /dev/null 2>&1; echo $? > "$T/x_$p"; done
  printf 'welcome to Eden\r\n' > "$T/w1"; printf 'guard test\r\nPANIC 0e\r\n' > "$T/w2"; printf 'divide test\r\nPANIC 00\r\n' > "$T/w3"
  chk "Q4 hello_bm: qemu exit (alive) / COM1 == 'welcome to Eden' CR LF / exceptions / triple faults" "$(cat "$T/x_hello_bm")/$(cmp -s "$T/com1_hello_bm.txt" "$T/w1"; echo $?)/$(grep -c -E ' v=[01][0-9a-f] ' "$T/q_hello_bm.log")/$(grep -c 'Triple fault' "$T/q_hello_bm.log")" "124/0/0/0"
  f=$(grep -m1 -E ' v=[01][0-9a-f] ' "$T/q_guard_bm.log"); c2=$(echo "$f" | sed -n 's/.*CR2=\([0-9a-f]*\).*/\1/p')
  chk "Q5 guard_bm: qemu exit (alive) / COM1 == 'guard test' CR LF 'PANIC 0e' CR LF / first exception / CR2 in the guard page / triple faults" "$(cat "$T/x_guard_bm")/$(cmp -s "$T/com1_guard_bm.txt" "$T/w2"; echo $?)/$(echo "$f" | grep -o 'v=0e')/$([ $((16#${c2:-0})) -ge $((0x500000)) ] && [ $((16#${c2:-0})) -le $((0x500FFF)) ] && echo inside)/$(grep -c 'Triple fault' "$T/q_guard_bm.log")" "124/0/v=0e/inside/0"
  chk "Q6 panic_bm: qemu exit (alive) / COM1 == 'divide test' CR LF 'PANIC 00' CR LF / first exception / triple faults" "$(cat "$T/x_panic_bm")/$(cmp -s "$T/com1_panic_bm.txt" "$T/w3"; echo $?)/$(grep -m1 -E ' v=[01][0-9a-f] ' "$T/q_panic_bm.log" | grep -o 'v=00')/$(grep -c 'Triple fault' "$T/q_panic_bm.log")" "124/0/v=00/0"
else
  echo "SKIPPED boot checks: grub-mkrescue or qemu-system-x86_64 not installed"
fi
echo "VERDICT checks=$n failed=$bad"
