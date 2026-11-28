#ifndef SHAKTI_BOOT_INFO_H
#define SHAKTI_BOOT_INFO_H

#include <stdint.h>

/*
 * Explicit boot-entry contract for Shakti's Home (Milestone 1).
 *
 * Multiboot2 specification v2.0 magic numbers:
 * - Header magic (placed in image): 0xE85250D6
 * - Bootloader handoff magic (in EAX on entry): 0x36D76289
 *
 * Reference: GNU Multiboot2 Specification v2.0
 * https://www.gnu.org/software/grub/manual/multiboot2/multiboot.html
 */
#define SHAKTI_MB2_HEADER_MAGIC      0xE85250D6U
#define SHAKTI_MB2_BOOTLOADER_MAGIC  0x36D76289U

/* Internal canonical boot loader source tags */
#define SHAKTI_BOOT_LOADER_UNKNOWN     0U
#define SHAKTI_BOOT_LOADER_MULTIBOOT2  1U
#define SHAKTI_BOOT_LOADER_UEFI_DIRECT 2U

/*
 * Fixed-size boot handoff descriptor passed from arch entry stub to kmain().
 * Owned by the boot/arch layer; read-only to kmain() and downstream subsystems.
 */
struct shakti_boot_info {
    uint32_t bootloader_magic;   /* Raw magic from EAX (or UEFI stub marker) */
    uint32_t loader_kind;        /* SHAKTI_BOOT_LOADER_* */
    uint64_t boot_info_phys;     /* Physical address of Multiboot2 / UEFI table */
    uint64_t kernel_phys_start;  /* Physical start address of kernel image */
    uint64_t kernel_phys_end;    /* Physical end address of kernel image */
    uint64_t stack_bottom_phys;  /* Lowest valid address of initial boot stack */
    uint64_t stack_top_phys;     /* Initial RSP value (16-byte aligned) */
};

/* Verify boot_info structural invariants before trusting fields */
int shakti_boot_info_validate(const struct shakti_boot_info *info);

#endif /* SHAKTI_BOOT_INFO_H */
