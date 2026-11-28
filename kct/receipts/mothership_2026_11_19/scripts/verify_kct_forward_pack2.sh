#!/bin/sh
# scripts/verify_kct_forward_pack2.sh
# Dual-compiler gate verifier for the 8 KCT forward headers + 7 new backing atoms.
# 7-bit clean POSIX sh. Zero Python, zero Git.
set -eu
export LC_ALL=C

KCT_DIR="${KCT_DIR:-downloads/quarantine_l0_panic_2026_11_20/hypervision}"
M2="$KCT_DIR/layer6_m2/m2"
M0="$KCT_DIR/layer5_m0/m0"
HX="$KCT_DIR/layer3_hex2_gen2/hex2_gen2"
KB="$KCT_DIR/kct/kct_bytes"

HEADERS="kct_stdio.h kct_stdlib.h kct_stdbit.h kct_errno.h kct_stdint.h kct_stddef.h kct_stdbool.h kct_limits.h"
NEW_ATOMS="kct_abs kct_popcount_u64 kct_clz_u64 kct_errno_is_err kct_u32_mask kct_ptrdiff kct_bool kct_u64_max"

T="build/tmp_kct_fwd2_check"
rm -rf "$T"
mkdir -p "$T"
trap 'rm -rf "$T"' EXIT

checks=0
failed=0
chk() {
    name="$1"; got="$2"; want="$3"
    checks=$((checks + 1))
    if [ "$got" = "$want" ]; then
        printf 'PASS F%d %s [%s]\n' "$checks" "$name" "$got"
    else
        printf 'FAIL F%d %s [got=%s want=%s]\n' "$checks" "$name" "$got" "$want"
        failed=$((failed + 1))
    fi
}

# 1. Check all 8 headers + 8 new atoms for 7-bit clean, 0 # lines, kct_bytes 0 hits
ok_7bit=0; ok_hash=0; ok_kb=0; total=0
for h in $HEADERS; do
    f="kct_atoms/headers/$h"; total=$((total + 1))
    ! grep -q '[^ -~	]' "$f" && ok_7bit=$((ok_7bit + 1))
    [ "$(grep -c '^[[:space:]]*#' "$f")" = 0 ] && ok_hash=$((ok_hash + 1))
    [ "$("$KB" < "$f" | awk '$1=="COUNT" && $3!=0' | wc -l)" = 0 ] && ok_kb=$((ok_kb + 1))
done
for a in $NEW_ATOMS; do
    f="kct_atoms/$a.c"; total=$((total + 1))
    ! grep -q '[^ -~	]' "$f" && ok_7bit=$((ok_7bit + 1))
    [ "$(grep -c '^[[:space:]]*#' "$f")" = 0 ] && ok_hash=$((ok_hash + 1))
    [ "$("$KB" < "$f" | awk '$1=="COUNT" && $3!=0' | wc -l)" = 0 ] && ok_kb=$((ok_kb + 1))
done
chk "7-bit ASCII clean on all 8 headers + 8 new atoms" "$ok_7bit" "$total"
chk "zero # preprocessor lines on all 8 headers + 8 new atoms" "$ok_hash" "$total"
chk "kct_bytes finds 0 issues on all 8 headers + 8 new atoms" "$ok_kb" "$total"

# 2. Each of the 8 new atoms passes m2->m0->hex2-gen2 standalone, 0 calls, 0 extra syscalls, frame < 4096
ok_m2=0; ok_calls=0; ok_sys=0; mx_frame=0; ok_gcc=0
for a in $NEW_ATOMS; do
    src="kct_atoms/$a.c"
    { cat "$src"; printf '\nlong main() { return 0; }\n'; } > "$T/$a.g.c"
    if "$M2" < "$T/$a.g.c" > "$T/$a.m0" && \
       "$M0" < "$T/$a.m0" > "$T/$a.hex2" && \
       "$HX" < "$T/$a.hex2" > "$T/$a.bin" && \
       [ -s "$T/$a.bin" ]; then
        ok_m2=$((ok_m2 + 1))
    fi
    [ "$(grep -c '^call_rel32' "$T/$a.m0")" = 1 ] && ok_calls=$((ok_calls + 1))
    [ "$(awk '/^mov_eax_imm32/ {l=$2} /^syscall/ {printf "%s ", l}' "$T/$a.m0")" = "%60 %0 %1 %2 %3 %60 " ] && ok_sys=$((ok_sys + 1))
    v=$(grep '^sub_rsp_imm32' "$T/$a.m0" | sed 's/.*%0*//; s/^$/0/' | sort -n | tail -1)
    [ -z "$v" ] && v=0
    [ "$v" -gt "$mx_frame" ] && mx_frame="$v"
    if gcc -std=c99 -ffreestanding -nostdlib -fno-builtin -fno-pie -fno-pic \
           -mno-red-zone -mno-mmx -mno-sse -mno-sse2 -mno-80387 \
           -Wall -Wextra -Werror -pedantic -O2 -c "$src" -o "$T/$a.o" 2>"$T/$a.err" && \
       [ "$(wc -c < "$T/$a.err")" = 0 ]; then
        ok_gcc=$((ok_gcc + 1))
    fi
done
chk "all 8 new atoms pass m2->m0->hex2-gen2 standalone (non-empty binary)" "$ok_m2" 8
chk "zero external calls (1 prelude call_rel32 only)" "$ok_calls" 8
chk "zero extra syscalls (6 prelude sites only)" "$ok_sys" 8
if [ "$mx_frame" -lt 4096 ]; then fr_ok="yes"; else fr_ok="no"; fi
chk "largest stack frame under 4096 bytes" "$fr_ok" "yes"
chk "GCC freestanding C99 -Werror zero-warning compile on all 8 new atoms" "$ok_gcc" 8

# 3. Verify every forward header + its backing .c definitions together under BOTH m2 and GCC -Werror
verify_pair() {
    hdr="$1"; shift
    { cat "$hdr"; for c in "$@"; do cat "$c"; done; printf '\nlong main() { return 0; }\n'; } > "$T/pair.c"
    "$M2" < "$T/pair.c" > "$T/pair.m0" && \
    "$M0" < "$T/pair.m0" > "$T/pair.hex2" && \
    "$HX" < "$T/pair.hex2" > "$T/pair.bin" && \
    [ -s "$T/pair.bin" ] && \
    gcc -std=c99 -ffreestanding -nostdlib -fno-builtin -fno-pie -fno-pic \
        -mno-red-zone -mno-mmx -mno-sse -mno-sse2 -mno-80387 \
        -Wall -Wextra -Werror -pedantic -O2 -c "$T/pair.c" -o "$T/pair.o" 2>"$T/pair.err" && \
    [ "$(wc -c < "$T/pair.err")" = 0 ]
}

ok_pairs=0
verify_pair kct_atoms/headers/kct_stdio.h   kct_atoms/kct_bgetc.c kct_atoms/kct_bpeek.c kct_atoms/kct_bputc.c && ok_pairs=$((ok_pairs + 1))
verify_pair kct_atoms/headers/kct_stdlib.h  kct_atoms/kct_parse_u64.c kct_atoms/kct_abs.c && ok_pairs=$((ok_pairs + 1))
verify_pair kct_atoms/headers/kct_stdbit.h  kct_atoms/kct_popcount_u64.c kct_atoms/kct_clz_u64.c && ok_pairs=$((ok_pairs + 1))
verify_pair kct_atoms/headers/kct_errno.h   kct_atoms/kct_errno_is_err.c && ok_pairs=$((ok_pairs + 1))
verify_pair kct_atoms/headers/kct_stdint.h  kct_atoms/kct_u32_mask.c && ok_pairs=$((ok_pairs + 1))
verify_pair kct_atoms/headers/kct_stddef.h  kct_atoms/kct_ptrdiff.c && ok_pairs=$((ok_pairs + 1))
verify_pair kct_atoms/headers/kct_stdbool.h kct_atoms/kct_bool.c && ok_pairs=$((ok_pairs + 1))
verify_pair kct_atoms/headers/kct_limits.h  kct_atoms/kct_u64_max.c && ok_pairs=$((ok_pairs + 1))
chk "all 8 forward headers + backing .c pairs pass BOTH m2 and GCC -Werror" "$ok_pairs" 8

printf 'INFO max_frame=%s\n' "$mx_frame"
printf 'VERDICT checks=%d failed=%d\n' "$checks" "$failed"
[ "$failed" -eq 0 ]
