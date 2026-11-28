#ifndef SHAKTI_EXCEPTIONS_H
#define SHAKTI_EXCEPTIONS_H

#include <stddef.h>
#include <stdint.h>
#include "diag_fmt.h"

/*
 * Milestone 2 Task 4 (M2-T4):
 * Per-vector x86-64 architectural exception frame decoder (vectors 0..31).
 */

#define SHAKTI_EXC_MAX_VECTORS 32U

/*
 * Exact stack layout pushed by arch/x86_64/idt_stubs.S before calling
 * shakti_exc_dispatch(frame, cr2).
 */
struct shakti_exc_frame {
    uint64_t r15;
    uint64_t r14;
    uint64_t r13;
    uint64_t r12;
    uint64_t r11;
    uint64_t r10;
    uint64_t r9;
    uint64_t r8;
    uint64_t rbp;
    uint64_t rdi;
    uint64_t rsi;
    uint64_t rdx;
    uint64_t rcx;
    uint64_t rbx;
    uint64_t rax;
    uint64_t vector;
    uint64_t err_code;
    uint64_t rip;
    uint64_t cs;
    uint64_t rflags;
    uint64_t rsp;
    uint64_t ss;
};

/* Returns 1 if the x86-64 CPU pushes an error code for `vector`, 0 otherwise. */
int shakti_exc_has_error_code(uint64_t vector);

/* Returns the architectural mnemonic (e.g., "#PF", "#GP", "#UD") or "#UNK". */
const char *shakti_exc_mnemonic(uint64_t vector);

/*
 * Formats a deterministic, single-line exception record into `out`:
 *   "EXC: vec=<V> (<MNEM>) err=<HEX> rip=<HEX> rsp=<HEX> cs=<HEX> rflags=<HEX> cr2=<HEX>\r\n"
 * Returns 1 if formatted without truncation, 0 on NULL/invalid or truncation.
 */
int shakti_exc_format_record(
    const struct shakti_exc_frame *frame,
    uint64_t cr2,
    struct shakti_diag_buf *out
);

/* Installs all 32 per-vector IDT gates and executes lidt (arch/x86_64/idt_stubs.S). */
void shakti_idt_init_and_load(void);

/* C exception dispatcher invoked by isr_common_stub; emits to COM1 and halts. */
void shakti_exc_dispatch(const struct shakti_exc_frame *frame, uint64_t cr2);

#endif /* SHAKTI_EXCEPTIONS_H */
