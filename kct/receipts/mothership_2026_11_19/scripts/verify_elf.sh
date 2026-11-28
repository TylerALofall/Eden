#!/bin/sh
# scripts/verify_elf.sh
# Verifies structural, no-SIMD, and Multiboot2 v2.0 contract invariants on a kernel ELF.
set -eu

ELF="${1:-build/shakti_kernel.elf}"
VERIFIER="${2:-./build/verify_boot_contract}"

if [ ! -f "$ELF" ]; then
    echo "VERIFY_ELF: FAIL ($ELF not found)" >&2
    exit 1
fi

if [ ! -x "$VERIFIER" ]; then
    echo "VERIFY_ELF: FAIL (host verifier $VERIFIER not built)" >&2
    exit 1
fi

# 1. Run deep C99 ELF64 + Multiboot2 header/checksum/alignment/end-tag verifier
"$VERIFIER" "$ELF"

# 2. Confirm required symbols exist and zero undefined symbols exist
nm "$ELF" | grep -q " _start$"
nm "$ELF" | grep -q " long_mode_entry$"
nm "$ELF" | grep -q " kmain$"
nm "$ELF" | grep -q " kpanic$"
nm "$ELF" | grep -q " arch_panic_halt$"
UNDEF_COUNT="$(nm -u "$ELF" | wc -l)"
if [ "$UNDEF_COUNT" -ne 0 ]; then
    echo "VERIFY_ELF: FAIL (found $UNDEF_COUNT undefined symbols in $ELF)" >&2
    exit 1
fi

# 3. Prove zero floating-point / MMX / SSE / AVX register references exist in compiled code
if objdump -d "$ELF" | grep -Eq "%xmm|%ymm|%zmm|%mm|%st"; then
    echo "VERIFY_ELF: FAIL (found FP/SIMD instructions in $ELF)" >&2
    exit 1
fi

echo "VERIFY_ELF: PASS (file=$ELF undef=0 fp_simd=0)"
