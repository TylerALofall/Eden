# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | L0 step one checks (test equipment, host bash, A-41): the predictions of kct/l0/L0_STEP1_BUILD.txt, every build redone fresh, the boot run under GRUB + QEMU; portable - each check prints what it got and what it wants; the last line is one VERDICT
# Run:  cd hypervision && bash kct/l0/L0_STEP1_CHECKS.sh
# Host tools (declared eyes): gcc, as, ld, objcopy, readelf, od, grub-mkrescue (+ xorriso, grub-pc-bin), qemu-system-x86_64, timeout. Without grub-mkrescue or QEMU the boot checks print SKIPPED.
set -u
export LC_ALL=C
T=${TMPDIR:-/tmp}/kct_l0_step1_checks
rm -rf "${T:?}" && mkdir -p "$T"
n=0; bad=0
chk() { n=$((n+1)); if [ "$2" = "$3" ]; then echo "PASS L$n $1 [$2]"; else echo "FAIL L$n $1 [got $2, want $3]"; bad=$((bad+1)); fi; }
GCC="gcc -std=c99 -pedantic -Wall -Wextra -Werror -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -O0"
M2=./layer6_m2/m2; M0=./layer5_m0/m0; HX=./layer3_hex2_gen2/hex2_gen2
P="hello_bm guard_bm"

# the record and the log
h=$(head -n 108 kct/l0/L0_STEP1_BUILD.txt | sha256sum | cut -d' ' -f1)
grep -F -q "kct/l0/L0_STEP1_BUILD.txt sha256 $h - logged before any code" hypervision_log_body.txt
chk "record unchanged above its PREDICT log line (sha256 of its first 108 lines is in the log)" "$?" 0
gcc -std=c99 -pedantic -Wall -Wextra -Werror -O2 -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -o "$T/fnvchain" tools/fnvchain.c
"$T/fnvchain" < hypervision_log_body.txt | cmp -s - hypervision_log.txt
chk "log chain verifies (fnvchain, cmp exit)" "$?" 0
ok=0; for f in kct_front hello_bm guard_bm; do cmp -s kct/l0/$f.c kct/l0/$f.c.txt && ok=$((ok+1)); done
chk "kct_front.c, hello_bm.c, guard_bm.c and their twins identical" "$ok" 3

# F7 the sources
ok=0; for f in kct_front hello_bm guard_bm; do [ "$(./kct/kct_bytes < kct/l0/$f.c | awk '$1=="COUNT" && $3!=0' | wc -l)" = 0 ] && [ "$(grep -c '^[[:space:]]*#' kct/l0/$f.c)" = 0 ] && ok=$((ok+1)); done
chk "F7 kct_bytes finds nothing and no # line: kct_front.c, hello_bm.c, guard_bm.c" "$ok" 3

# F1 kct_front, two builds
$M2 < kct/l0/kct_front.c > "$T/kf.m0" && $M0 < "$T/kf.m0" > "$T/kf.hex2" && $HX < "$T/kf.hex2" > "$T/kct_front"; a=$?; chmod +x "$T/kct_front"
chk "F1 kct_front built by m2 (exit) / ELF magic / == the shipped kct/l0/kct_front (cmp)" "$a/$(od -An -c -N4 "$T/kct_front" | tr -d ' ')/$(cmp -s "$T/kct_front" kct/l0/kct_front; echo $?)" "0/177ELF/0"
$GCC -o "$T/kct_front_gcc" layer6_m2/tests/shim.c kct/l0/kct_front.c 2> "$T/w1"
chk "F1 kct_front built by gcc + shim (exit / warning bytes)" "$?/$(wc -c < "$T/w1")" "0/0"

# F2 kct_front accepts m2's own front and refuses anything else
ok=0; for p in $P; do $M2 < kct/l0/$p.c > "$T/$p.m0" && "$T/kct_front" < "$T/$p.m0" > "$T/$p.bm.m0" && "$T/kct_front_gcc" < "$T/$p.m0" > "$T/$p.bm_gcc.m0" && cmp -s "$T/$p.bm.m0" "$T/$p.bm_gcc.m0" && ok=$((ok+1)); done
chk "F1 F2 both programs: m2 0, kct_front 0 (both builds), outputs identical" "$ok" 2
sed '0,/^%1 %5$/s//%1 %7/' "$T/hello_bm.m0" > "$T/bad.m0"; "$T/kct_front" < "$T/bad.m0" > /dev/null; a=$?
printf 'long main() { sys_write(1, "x", 1); return 0; }\n' | $M2 > "$T/sys.m0"; "$T/kct_front" < "$T/sys.m0" > /dev/null; b=$?
"$T/kct_front" < /dev/null > /dev/null; c=$?
chk "F2 refusals: one front byte changed / a call to sys_write / empty input (exits)" "$a/$b/$c" "5/8/5"

# F3 the images
for p in $P; do $M0 < "$T/$p.bm.m0" > "$T/$p.hex2" && $HX < "$T/$p.hex2" > "$T/$p.elf"; done
ok=0; for p in $P; do cmp -s "$T/$p.elf" kct/l0/$p.elf && ok=$((ok+1)); done
chk "F3 both images rebuilt == the shipped kct/l0/*.elf (cmp)" "$ok" 2
gcc -std=c99 -pedantic -Wall -Wextra -Werror -O2 -o "$T/vbc2" kct/l0/eyes/verify_boot_contract_v2.c 2> "$T/w2"; g=$?
chk "eyes: Gemini's verify_boot_contract v2 (sha256 / gcc exit / warning bytes)" "$(sha256sum kct/l0/eyes/verify_boot_contract_v2.c | cut -c1-16)/$g/$(wc -c < "$T/w2")" "f503cfd6859f2ae6/0/0"
ok=0; for p in $P; do "$T/vbc2" "$T/$p.elf" > /dev/null 2>&1 && ok=$((ok+1)); done
chk "F3 verify_boot_contract v2 PASS on both images" "$ok" 2
chk "F3 hello_bm: entry / section headers at / count" "$(readelf -hW "$T/hello_bm.elf" | awk -F: '/Entry point/ {gsub(/ /,"",$2); e=$2} /Start of section headers/ {split($2,a," "); s=a[1]} /Number of section headers/ {gsub(/ /,"",$2); c=$2} END {print e"/"s"/"c}')" "0x400100/576/1"
chk "F3 hello_bm: the three PT_LOADs (vaddr filesz memsz flags)" "$(readelf -lW "$T/hello_bm.elf" | awk '$1=="LOAD" {printf "%s %s %s %s|", $3, $5, $6, $7}')" "0x0000000000400000 0x000518 0x000518 R|0x0000000000600000 0x000000 0x000008 RW|0x0000000000500000 0x000000 0x00d000 RW|"
ok=0; for p in $P; do [ "$(od -An -t u8 -j 96 -N 8 "$T/$p.elf" | tr -d ' ')" = "$(wc -c < "$T/$p.elf")" ] && ok=$((ok+1)); done
chk "F3 code p_filesz == file length, both images" "$ok" 2
chk "F3 raw 0f 05 pairs in the two images" "$(cat "$T/hello_bm.elf" "$T/guard_bm.elf" | od -An -v -tx1 | tr -s ' \n' '  ' | grep -o '0f 05' | wc -l)" 0
mx=0; for p in $P; do v=$(grep '^sub_rsp_imm32' "$T/$p.m0" | sed 's/.*%0*//; s/^$/0/' | sort -n | tail -1); [ "$v" -gt "$mx" ] && mx=$v; done
chk "F3 largest stack frame in the two programs under 4096" "$([ "$mx" -lt 4096 ] && echo yes)" "yes"

# F4 the front's bytes against GNU as + ld
as --64 -o "$T/fo.o" kct/l0/tests/front_oracle.S && ld -m elf_x86_64 -Ttext=0x400100 -e kf_stub32 -o "$T/fo.elf" "$T/fo.o" && objcopy -O binary -j .text "$T/fo.elf" "$T/fo.bin"
chk "F4 the oracle builds (exit) / bytes (0x100-0x27F)" "$?/$(wc -c < "$T/fo.bin")" "0/384"
ok=0; for p in $P; do tail -c +257 "$T/$p.elf" | head -c 384 > "$T/a.bin"; cp "$T/fo.bin" "$T/b.bin"; for x in a b; do printf '\0\0\0\0' | dd of="$T/$x.bin" bs=1 seek=236 conv=notrunc 2>/dev/null; done; cmp -s "$T/a.bin" "$T/b.bin" && ok=$((ok+1)); done
chk "F4 front bytes 0x100-0x27F == GNU as + ld, call fn_main's target masked (both images)" "$ok" 2

# the boot (bench first, then our images)
if command -v grub-mkrescue > /dev/null && command -v qemu-system-x86_64 > /dev/null; then
  mkiso() { rm -rf "$T/iso_$1"; mkdir -p "$T/iso_$1/boot/grub"; cp "$2" "$T/iso_$1/boot/kernel.elf"; printf 'set timeout=0\nset default=0\nmenuentry "kct" {\n    multiboot2 /boot/kernel.elf\n    boot\n}\n' > "$T/iso_$1/boot/grub/grub.cfg"; grub-mkrescue -o "$T/$1.iso" "$T/iso_$1" > "$T/mk_$1.txt" 2>&1; }
  boot() { rm -f "$T/com1_$1.txt"; timeout 30 qemu-system-x86_64 -cdrom "$T/$1.iso" -serial file:"$T/com1_$1.txt" -display none -no-reboot -m 128M -d int,cpu_reset -D "$T/qemu_$1.log" > /dev/null 2>&1; }
  for c in control_ok control_fault; do as --32 -o "$T/$c.o" kct/l0/bench/$c.S && ld -m elf_i386 -z max-page-size=0x1000 -T kct/l0/bench/link.ld -o "$T/$c.elf" "$T/$c.o"; done
  mkiso control_ok "$T/control_ok.elf"; a=$?; mkiso control_fault "$T/control_fault.elf"; b=$?
  boot control_ok; x=$?; printf 'harness ok\r\n' > "$T/w_ok"; boot control_fault; y=$?
  chk "bench H1-H4: mkrescue exits / control_ok qemu exit and COM1 == 'harness ok' CR LF / control_fault qemu exit and COM1 bytes" "$a$b/$x/$(cmp -s "$T/com1_control_ok.txt" "$T/w_ok"; echo $?)/$y/$(wc -c < "$T/com1_control_fault.txt")" "00/124/0/0/0"
  mkiso hello_bm "$T/hello_bm.elf"; a=$?; mkiso guard_bm "$T/guard_bm.elf"; b=$?
  boot hello_bm; x=$?; printf 'welcome to Eden\r\n' > "$T/w_hello"
  chk "F5 hello_bm: mkrescue exit / qemu exit (alive, halted) / COM1 == 'welcome to Eden' CR LF (cmp) / bytes" "$a/$x/$(cmp -s "$T/com1_hello_bm.txt" "$T/w_hello"; echo $?)/$(wc -c < "$T/com1_hello_bm.txt")" "0/124/0/17"
  chk "F5 hello_bm: exception entries in the QEMU log / triple faults" "$(grep -c -E ' v=[01][0-9a-f] ' "$T/qemu_hello_bm.log")/$(grep -c 'Triple fault' "$T/qemu_hello_bm.log")" "0/0"
  boot guard_bm; y=$?; printf 'guard test\r\n' > "$T/w_guard"
  chk "F6 guard_bm: mkrescue exit / qemu exit (ended) / COM1 == 'guard test' CR LF (cmp)" "$b/$y/$(cmp -s "$T/com1_guard_bm.txt" "$T/w_guard"; echo $?)" "0/0/0"
  first=$(grep -m1 -E ' v=[01][0-9a-f] ' "$T/qemu_guard_bm.log"); cr2=$(echo "$first" | sed -n 's/.*CR2=\([0-9a-f]*\).*/\1/p')
  chk "F6 guard_bm: first exception is a page fault (v=0e) / CR2 inside the guard page 0x500000-0x500FFF / triple fault" "$(echo "$first" | grep -o 'v=0e' | head -1)/$([ $((16#$cr2)) -ge $((0x500000)) ] && [ $((16#$cr2)) -le $((0x500FFF)) ] && echo inside)/$(grep -c 'Triple fault' "$T/qemu_guard_bm.log")" "v=0e/inside/1"
else
  echo "SKIPPED boot checks: grub-mkrescue or qemu-system-x86_64 not installed"
fi
echo "VERDICT checks=$n failed=$bad"
