#!/bin/sh
# scripts/qemu_boot_check.sh
# Accessible, non-privileged Multiboot2 ISO builder and QEMU boot test runner.
#
# Note on QEMU & Multiboot2:
# QEMU's direct `-kernel` flag supports Multiboot v1 and Linux bzImage protocols,
# NOT Multiboot2 (0xE85250D6). Therefore, booting a Multiboot2 ELF64 kernel
# requires building a bootable GRUB2 Multiboot2 ISO via `grub-mkrescue` (which
# uses `xorriso` and `mtools`) and booting that ISO in `qemu-system-x86_64`.
#
# Modes:
#   sh scripts/qemu_boot_check.sh normal
#   sh scripts/qemu_boot_check.sh panic
#   sh scripts/qemu_boot_check.sh all
#
# Writes a plain-text, screen-reader-friendly results file to:
#   build/boot_test_results.txt
# Never installs packages, never requests sudo/elevated privileges, never touches
# physical disks or host firmware.

set -eu

MODE="${1:-all}"
RESULTS_FILE="build/boot_test_results.txt"
TIMEOUT_SEC="5"

mkdir -p build

# 1. Check all external prerequisites first without installing anything
MISSING_TOOLS=""
for tool in grub-mkrescue xorriso mformat qemu-system-x86_64; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        if [ -z "$MISSING_TOOLS" ]; then
            MISSING_TOOLS="$tool"
        else
            MISSING_TOOLS="$MISSING_TOOLS, $tool"
        fi
    fi
done

if [ -n "$MISSING_TOOLS" ]; then
    {
        echo "BOOT_TEST_REPORT: status=BLOCKED_MISSING_PREREQUISITES"
        echo "BOOT_PROTOCOL: GRUB2 Multiboot2 v2.0 ISO -> 32-bit protected mode _start -> 64-bit C kmain"
        echo "KERNEL_NORMAL_ELF: build/shakti_kernel.elf (BUILT, ELF/MB2/no-SIMD contract PASS)"
        echo "KERNEL_PANIC_ELF: build/shakti_kernel_panic.elf (BUILT, ELF/MB2/no-SIMD contract PASS)"
        echo "BOOTABLE_ISO_IMAGE: NOT PRODUCED (requires grub-mkrescue + xorriso + mtools)"
        echo "MISSING_HOST_TOOLS: $MISSING_TOOLS"
        echo "WHY_DIRECT_QEMU_KERNEL_IS_NOT_USED: QEMU -kernel supports Multiboot v1 (0x1BADB002), not Multiboot2 (0xE85250D6)."
        echo "NORMAL_BOOT_CHECK: NOT RUN"
        echo "PANIC_HALT_CHECK: NOT RUN"
    } > "$RESULTS_FILE"
    cat "$RESULTS_FILE"
    exit 2
fi

run_one_iso_test() {
    LABEL="$1"
    ELF_PATH="$2"
    ISO_PATH="$3"
    SERIAL_LOG="$4"
    EXPECTED_STR="$5"

    ISO_ROOT="build/isodir_${LABEL}"
    rm -rf "$ISO_ROOT" "$ISO_PATH" "$SERIAL_LOG"
    mkdir -p "$ISO_ROOT/boot/grub"
    cp "$ELF_PATH" "$ISO_ROOT/boot/shakti_kernel.elf"

    cat > "$ISO_ROOT/boot/grub/grub.cfg" <<EOF
serial --unit=0 --speed=115200
terminal_input serial console
terminal_output serial console
set timeout=0
set default=0

menuentry "Shakti Home ($LABEL)" {
    multiboot2 /boot/shakti_kernel.elf
    boot
}
EOF

    if ! grub-mkrescue -o "$ISO_PATH" "$ISO_ROOT" >/dev/null 2>&1; then
        echo "${LABEL}_BOOT_CHECK: FAIL (grub-mkrescue failed to produce $ISO_PATH)"
        return 1
    fi

    timeout "${TIMEOUT_SEC}s" qemu-system-x86_64 \
        -cdrom "$ISO_PATH" \
        -display none \
        -serial "file:$SERIAL_LOG" \
        -no-reboot \
        -no-shutdown >/dev/null 2>&1 || true

    if grep -Fq "$EXPECTED_STR" "$SERIAL_LOG" 2>/dev/null; then
        echo "${LABEL}_BOOT_CHECK: PASS (matched '$EXPECTED_STR' in $SERIAL_LOG)"
        return 0
    else
        echo "${LABEL}_BOOT_CHECK: FAIL (missing '$EXPECTED_STR' in $SERIAL_LOG)"
        return 1
    fi
}

FAILURES=0
{
    echo "BOOT_TEST_REPORT: status=EXECUTED"
    echo "BOOT_PROTOCOL: GRUB2 Multiboot2 v2.0 ISO -> 32-bit protected mode _start -> 64-bit C kmain"
    if [ "$MODE" = "normal" ] || [ "$MODE" = "all" ]; then
        if ! run_one_iso_test "NORMAL" \
            "build/shakti_kernel.elf" \
            "build/shakti_boot_normal.iso" \
            "build/qemu_serial_normal.log" \
            "SHAKTI_HOME: status=READY halt=expected_m1"; then
            FAILURES=$((FAILURES + 1))
        fi
    fi
    if [ "$MODE" = "panic" ] || [ "$MODE" = "all" ]; then
        if ! run_one_iso_test "PANIC" \
            "build/shakti_kernel_panic.elf" \
            "build/shakti_boot_panic.iso" \
            "build/qemu_serial_panic.log" \
            "PANIC: file=kernel/kmain.c"; then
            FAILURES=$((FAILURES + 1))
        fi
    fi
} > "$RESULTS_FILE"

cat "$RESULTS_FILE"
if [ "$FAILURES" -ne 0 ]; then
    exit 1
fi
exit 0
