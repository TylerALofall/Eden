#!/bin/sh
# scripts/build_kct_master.sh
# Deterministically generates kct_atoms/kct_master_atoms.c (all verified atoms
# joined into one on-the-fly stream) and kct_atoms/kct_wardrobe_index.txt, checks
# for symbol contradictions, and dual-verifies through m2->m0->hex2-gen2 + gcc.
# 7-bit clean POSIX sh. Zero Python, zero Git.
set -eu
export LC_ALL=C

KCT_DIR="${KCT_DIR:-downloads/quarantine_l0_panic_2026_11_20/hypervision}"
M2="$KCT_DIR/layer6_m2/m2"
M0="$KCT_DIR/layer5_m0/m0"
HX="$KCT_DIR/layer3_hex2_gen2/hex2_gen2"
KB="$KCT_DIR/kct/kct_bytes"

MASTER="kct_atoms/kct_master_atoms.c"
INDEX="kct_atoms/kct_wardrobe_index.txt"
DEFS="kct_atoms/kct_master_defs.h"

T="build/tmp_kct_master"
rm -rf "$T"
mkdir -p "$T"
trap 'rm -rf "$T"' EXIT

# 1. Collect all individual atom .c files in deterministic sorted order (exclude master itself)
ATOM_FILES=$(find kct_atoms -maxdepth 1 -name 'kct_*.c' ! -name 'kct_master_atoms.c' | sort)
COUNT=$(printf '%s\n' "$ATOM_FILES" | wc -l)

# 2. Contradiction check: ensure every function symbol is unique across all atom files
: > "$T/syms.txt"
for f in $ATOM_FILES; do
    awk '/^(unsigned long |long |int |void \* ?|char \* ?)kct_[a-zA-Z0-9_]+\(/ {
        sub(/\(.*/, "", $0);
        n = split($0, a, " ");
        print a[n];
    }' "$f" >> "$T/syms.txt"
done
DUPS=$(sort "$T/syms.txt" | uniq -d | wc -l)
if [ "$DUPS" -ne 0 ]; then
    echo "FAIL: duplicate symbol definitions detected in kct_atoms/"
    sort "$T/syms.txt" | uniq -d
    exit 1
fi
SYM_COUNT=$(wc -l < "$T/syms.txt")
if [ "$SYM_COUNT" -ne "$COUNT" ]; then
    echo "FAIL: expected 1 function per atom file (files=$COUNT syms=$SYM_COUNT)"
    exit 1
fi

# 3. Generate kct_master_atoms.c (7-bit clean, 0 # lines)
{
    printf '/* KCT ATOM VAULT | kct_master_atoms.c | GENERATED - DO NOT HAND EDIT */\n'
    printf '/* Amalgamated on-the-fly stream of %s verified standalone atoms (0 # lines, 7-bit clean). */\n\n' "$COUNT"
    for f in $ATOM_FILES; do
        cat "$f"
        printf '\n'
    done
} > "$MASTER"

# 4. Generate plain-text C shell wardrobe catalog (kct_wardrobe_index.txt)
{
    printf 'KCT WARDROBE INDEX | %s VERIFIED ATOMS | ZERO-HEAP / ZERO-FLOAT / M2+C99\n' "$COUNT"
    printf '========================================================================\n'
    for f in $ATOM_FILES; do
        sig=$(awk '/^(unsigned long |long |int |void \* ?|char \* ?)kct_[a-zA-Z0-9_]+\(/ { print; exit }' "$f")
        printf '%-28s | %s\n' "$f" "$sig"
    done
} > "$INDEX"

# 5. Verify generated master + defs: 7-bit, kct_bytes, 0 # lines in master, GCC -Werror, m2->m0->hex2-gen2
if grep -q '[^ -~	]' "$MASTER" "$INDEX" "$DEFS"; then
    echo "FAIL: non-ASCII byte found in generated master files"
    exit 1
fi
if [ "$(grep -c '^[[:space:]]*#' "$MASTER")" -ne 0 ]; then
    echo "FAIL: # line found in $MASTER"
    exit 1
fi
if [ "$("$KB" < "$MASTER" | awk '$1=="COUNT" && $3!=0' | wc -l)" -ne 0 ]; then
    echo "FAIL: kct_bytes flagged $MASTER"
    exit 1
fi

# Verify GCC freestanding C99 compile on kct_master_atoms.c
gcc -std=c99 -ffreestanding -nostdlib -fno-builtin -fno-pie -fno-pic \
    -mno-red-zone -mno-mmx -mno-sse -mno-sse2 -mno-80387 \
    -Wall -Wextra -Werror -pedantic -O2 -c "$MASTER" -o "$T/master.o" 2>"$T/gcc.err"
if [ "$(wc -c < "$T/gcc.err")" -ne 0 ]; then
    cat "$T/gcc.err"
    exit 1
fi

# Verify kct_master_defs.h expands cleanly under GNU cpp oracle (-E -P -undef -nostdinc)
{ cat "$DEFS"; printf 'const inline uint64_t x = EINVAL + CHAR_BIT + true;\n'; } | \
    gcc -E -P -undef -nostdinc -x c - > "$T/defs_exp.txt"

# Verify m2 -> m0 -> hex2-gen2 on the entire amalgamated master + smoke main()
{ cat "$MASTER"; printf '\nlong main() { return kct_bool(kct_popcount_u64(7)); }\n'; } > "$T/master_m2.c"
"$M2" < "$T/master_m2.c" > "$T/master.m0"
"$M0" < "$T/master.m0" > "$T/master.hex2"
"$HX" < "$T/master.hex2" > "$T/master.bin"
if [ ! -s "$T/master.bin" ]; then
    echo "FAIL: m2 produced empty binary for $MASTER"
    exit 1
fi
MX_FRAME=$(grep '^sub_rsp_imm32' "$T/master.m0" | sed 's/.*%0*//; s/^$/0/' | sort -n | tail -1)
BIN_BYTES=$(wc -c < "$T/master.bin")

printf 'PASS MASTER_WARDROBE atoms=%s dups=0 7bit=PASS gcc_werror=0 m2_bin_bytes=%s max_frame=%s\n' \
    "$COUNT" "$BIN_BYTES" "$MX_FRAME"
printf 'CPP_ORACLE_SAMPLE: %s\n' "$(tr -s ' \n' ' ' < "$T/defs_exp.txt")"
sha256sum "$MASTER" "$DEFS" "$INDEX"
