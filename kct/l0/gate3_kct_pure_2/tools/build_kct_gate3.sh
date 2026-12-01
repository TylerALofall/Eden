#!/bin/sh
# Pure frozen KCT build recipe v2 (zero gcc, zero as, zero ld).
# Usage: sh tools/build_kct_gate3.sh /absolute/path/to/Eden
set -eu
[ "$#" -eq 1 ] || { printf 'Usage: %s EDEN_ROOT\n' "$0" >&2; exit 2; }
eden=$(cd "$1" && pwd -P)
pkg=$(cd "$(dirname "$0")/.." && pwd -P)
work="$pkg/.rebuild_tmp"
rm -rf "$work"
mkdir -p "$work"
trap 'rm -rf "$work"' EXIT
(cd "$pkg" && sha256sum -c SHA256SUMS.txt)
cmp "$pkg/kernel/kct_elf_gate.c" "$eden/kct/lib/kct_elf_gate.c"
cd "$work"
mkdir -p kct/lib
ln -s "$eden/kct/menu" kct/menu
cp "$eden/kct/lib/KCT_HEADERS.txt" "$eden/kct/lib/kct_arg.c" "$eden/kct/lib/kct_argc.c" kct/lib/
cp "$pkg/kernel/kct_elf_gate.c" kct/lib/

for name in kmain kct_mkshakti_gate3; do
    case "$name" in
        kmain) src="$pkg/kernel/kmain.c"; out="kmain.elf" ;;
        kct_mkshakti_gate3) src="$pkg/tools/kct_mkshakti_gate3.c"; out="kct_mkshakti_gate3" ;;
    esac
    for pass in a b; do
        "$eden/kct/lane_fixed/kct_cc_lane" < "$src" > "$pass.m1"
        "$eden/layer5_m0/m0" < "$pass.m1" > "$pass.hex2"
        "$eden/layer3_hex2_gen2/hex2_gen2" < "$pass.hex2" > "$out.$pass"
    done
    cmp "$out.a" "$out.b"
    cmp "$out.a" "$pkg/$out"
done
chmod +x "$work/kct_mkshakti_gate3.a"
"$work/kct_mkshakti_gate3.a" "$work/kmain.elf.a" "$work/shakti_gate3.elf" 0
"$work/kct_mkshakti_gate3.a" "$work/kmain.elf.a" "$work/shakti_gate3_light_tamper.elf" 1
"$work/kct_mkshakti_gate3.a" "$work/kmain.elf.a" "$work/shakti_gate3_dark_fault.elf" 2
cmp "$work/shakti_gate3.elf" "$pkg/shakti_gate3.elf"
cmp "$work/shakti_gate3_light_tamper.elf" "$pkg/shakti_gate3_light_tamper.elf"
cmp "$work/shakti_gate3_dark_fault.elf" "$pkg/shakti_gate3_dark_fault.elf"
printf 'REBUILD OK: all KCT binaries and 3 Multiboot2 kernel ELFs match byte for byte\n'
