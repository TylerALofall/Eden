#!/bin/sh
# scripts/verify_kct_atoms.sh
# Dual-compiler gate verifier for kct_atoms/ (GCC freestanding C99 + KCT m2 chain).
# 7-bit clean POSIX sh. Zero Python, zero Git.
set -eu
export LC_ALL=C

KCT_DIR="${KCT_DIR:-downloads/quarantine_l0_step1_2026_11_19/hypervision}"
M2="$KCT_DIR/layer6_m2/m2"
M0="$KCT_DIR/layer5_m0/m0"
HX="$KCT_DIR/layer3_hex2_gen2/hex2_gen2"
KB="$KCT_DIR/kct/kct_bytes"
SHIM="$KCT_DIR/layer6_m2/tests/shim.c"

ATOMS="kct_isspace kct_isdigit kct_tolower kct_toupper kct_bgetc kct_bpeek kct_bputc kct_parse_u64"
N_ATOMS=8

T="build/tmp_kct_atoms_check"
rm -rf "$T"
mkdir -p "$T"
trap 'rm -rf "$T"' EXIT

checks=0
failed=0
chk() {
    name="$1"; got="$2"; want="$3"
    checks=$((checks + 1))
    if [ "$got" = "$want" ]; then
        printf 'PASS A%d %s [%s]\n' "$checks" "$name" "$got"
    else
        printf 'FAIL A%d %s [got=%s want=%s]\n' "$checks" "$name" "$got" "$want"
        failed=$((failed + 1))
    fi
}

# 1. Strict GCC freestanding C99 compile check on every atom (0 warnings, 0 FP/SIMD)
ok_gcc=0
ok_hash=0
ok_7bit=0
for f in $ATOMS; do
    src="kct_atoms/$f.c"
    if ! grep -q '[^ -~	]' "$src"; then
        ok_7bit=$((ok_7bit + 1))
    fi
    if [ "$(grep -c '^[[:space:]]*#' "$src")" = 0 ]; then
        ok_hash=$((ok_hash + 1))
    fi
    if gcc -std=c99 -ffreestanding -nostdlib -fno-builtin -fno-pie -fno-pic \
           -mno-red-zone -mno-mmx -mno-sse -mno-sse2 -mno-80387 \
           -Wall -Wextra -Werror -pedantic -O2 -c "$src" -o "$T/$f.o" 2>"$T/$f.err"; then
        if [ "$(wc -c < "$T/$f.err")" = 0 ]; then
            ok_gcc=$((ok_gcc + 1))
        fi
    fi
done
chk "7-bit ASCII clean on all atoms" "$ok_7bit" "$N_ATOMS"
chk "zero # preprocessor lines on all atoms" "$ok_hash" "$N_ATOMS"
chk "GCC freestanding C99 -Werror zero-warning compile on all atoms" "$ok_gcc" "$N_ATOMS"

# 2. If KCT m2 toolchain is present, run full KCT gate + dual-compiler match
if [ -x "$M2" ] && [ -x "$M0" ] && [ -x "$HX" ] && [ -x "$KB" ] && [ -f "$SHIM" ]; then
    ok_kb=0
    ok_m2=0
    ok_calls=0
    ok_sys=0
    mx_frame=0
    signed_cmp=0
    for f in $ATOMS; do
        src="kct_atoms/$f.c"
        if [ "$("$KB" < "$src" | awk '$1=="COUNT" && $3!=0' | wc -l)" = 0 ]; then
            ok_kb=$((ok_kb + 1))
        fi
        { cat "$src"; printf '\nlong main() { return 0; }\n'; } > "$T/$f.g.c"
        if "$M2" < "$T/$f.g.c" > "$T/$f.m0" && \
           "$M0" < "$T/$f.m0" > "$T/$f.hex2" && \
           "$HX" < "$T/$f.hex2" > "$T/$f.bin" && \
           [ -s "$T/$f.bin" ]; then
            ok_m2=$((ok_m2 + 1))
        fi
        if [ "$(grep -c '^call_rel32' "$T/$f.m0")" = 1 ]; then
            ok_calls=$((ok_calls + 1))
        fi
        if [ "$(awk '/^mov_eax_imm32/ {l=$2} /^syscall/ {printf "%s ", l}' "$T/$f.m0")" = "%60 %0 %1 %2 %3 %60 " ]; then
            ok_sys=$((ok_sys + 1))
        fi
        v=$(grep '^sub_rsp_imm32' "$T/$f.m0" | sed 's/.*%0*//; s/^$/0/' | sort -n | tail -1)
        [ -z "$v" ] && v=0
        [ "$v" -gt "$mx_frame" ] && mx_frame="$v"
        signed_cmp=$((signed_cmp + $(grep -c -E '^set(l|le|g|ge)_al' "$T/$f.m0" || true)))
    done
    chk "kct_bytes finds 0 issues on all atoms" "$ok_kb" "$N_ATOMS"
    chk "each atom passes m2->m0->hex2-gen2 standalone gate (non-empty binary)" "$ok_m2" "$N_ATOMS"
    chk "zero external calls (1 prelude call_rel32 only)" "$ok_calls" "$N_ATOMS"
    chk "zero extra syscalls (6 prelude sites only)" "$ok_sys" "$N_ATOMS"
    if [ "$mx_frame" -lt 4096 ]; then fr_ok="yes"; else fr_ok="no"; fi
    chk "largest stack frame under 4096 bytes / signed set instructions" "$fr_ok/$signed_cmp" "yes/0"

    # Dual-build driver: m2 chain vs GCC freestanding shim
    cat kct_atoms/kct_isspace.c kct_atoms/kct_isdigit.c kct_atoms/kct_tolower.c \
        kct_atoms/kct_toupper.c kct_atoms/kct_bgetc.c kct_atoms/kct_bpeek.c \
        kct_atoms/kct_bputc.c kct_atoms/kct_parse_u64.c \
        kct_atoms/tests/atoms_driver.c > "$T/joined.c"
    "$M2" < "$T/joined.c" > "$T/joined.m0"
    "$M0" < "$T/joined.m0" > "$T/joined.hex2"
    "$HX" < "$T/joined.hex2" > "$T/drv_m2"
    chmod +x "$T/drv_m2"

    gcc -std=c99 -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -O0 \
        -Wall -Wextra -Werror -o "$T/drv_gcc" "$SHIM" \
        kct_atoms/kct_isspace.c kct_atoms/kct_isdigit.c kct_atoms/kct_tolower.c \
        kct_atoms/kct_toupper.c kct_atoms/kct_bgetc.c kct_atoms/kct_bpeek.c \
        kct_atoms/kct_bputc.c kct_atoms/kct_parse_u64.c \
        kct_atoms/tests/atoms_driver.c 2>"$T/gcc_drv.err"

    "$T/drv_m2" > "$T/m2.txt"
    "$T/drv_gcc" > "$T/gcc.txt"
    cmp -s "$T/m2.txt" "$T/gcc.txt"; cmp_rc=$?
    nlines=$(wc -l < "$T/m2.txt")
    out_sha=$(sha256sum "$T/m2.txt" | cut -d' ' -f1)
    chk "dual-build driver output m2 == gcc byte-for-byte (cmp/lines)" "$cmp_rc/$nlines" "0/545"
    printf 'INFO atoms_driver_output_sha256=%s max_frame=%s\n' "$out_sha" "$mx_frame"
else
    printf 'SKIPPED m2 dual-build checks (KCT toolchain not at %s)\n' "$KCT_DIR"
fi

printf 'VERDICT checks=%d failed=%d\n' "$checks" "$failed"
[ "$failed" -eq 0 ]
