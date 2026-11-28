#ifndef SHAKTI_KERNEL_H
#define SHAKTI_KERNEL_H

#include <stdint.h>
#include "boot_info.h"

/* Kernel entry point invoked from arch/x86_64/entry.S */
void kmain(const struct shakti_boot_info *info);

/* Formats a panic message to COM1 and halts the processor forever */
void kpanic(const char *file, uint32_t line, uint64_t code, const char *reason);

/* Low-level architectural halt loop (cli; hlt; jmp) */
void arch_panic_halt(void);

#define SHAKTI_PANIC(code, reason) kpanic(__FILE__, (uint32_t)__LINE__, (uint64_t)(code), (reason))

#endif /* SHAKTI_KERNEL_H */
