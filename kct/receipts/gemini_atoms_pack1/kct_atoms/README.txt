KCT ATOM VAULT (kct_atoms/) - Shakti OS Decoupled Parallel-Build Home
=====================================================================
Date: 2026-11-19
Status: Host dual-verified (gcc C99 + m2/m0/hex2-gen2); bare-metal execution
        remains with L0 under QEMU/GRUB.

PURPOSE
-------
This directory houses standalone, zero-heap, zero-float, zero-include C atoms
that compile cleanly under BOTH:
  1. Shakti OS freestanding GCC (-std=c99 -ffreestanding -nostdlib -Werror)
  2. The KCT seed compiler chain (m2 -> m0 -> hex2-gen2)

DECOUPLED PARALLEL-BUILD BOUNDARY
---------------------------------
  - L0 / KCT lane (Claude): owns m2, kct_front, Multiboot2/GRUB boot stub,
    TSS/IST fault handlers, and raw port I/O (io_outb / io_inb).
  - Shakti OS lane (Gemini): owns the OS foundation modules, kct_atoms/ vault,
    floodgate atoms unlocking <stdio.h>/<stdlib.h>/<errno.h>/<ctype.h>
    dependencies without pulling in libc/FILE*/malloc/syscalls, and
    dual-compiler verification (scripts/verify_kct_atoms.sh).

STANDING RULES FOR EVERY FILE IN kct_atoms/
-------------------------------------------
  1. 7-bit clean ASCII only (0 hits under kct_bytes).
  2. Zero preprocessor lines (no lines starting with #).
  3. One plain C function per .c file; zero external calls; zero syscalls.
  4. Stack frame strictly under 4096 bytes (sub_rsp_imm32).
  5. Unsigned arithmetic/comparisons only (0 signed set instructions).
  6. Deterministic dual-build match: m2 output == gcc output byte-for-byte.
