#include "exceptions.h"

int shakti_exc_has_error_code(uint64_t vector)
{
    switch (vector) {
        case 8ULL:  /* #DF Double Fault */
        case 10ULL: /* #TS Invalid TSS */
        case 11ULL: /* #NP Segment Not Present */
        case 12ULL: /* #SS Stack-Segment Fault */
        case 13ULL: /* #GP General Protection */
        case 14ULL: /* #PF Page Fault */
        case 17ULL: /* #AC Alignment Check */
        case 21ULL: /* #CP Control Protection */
        case 29ULL: /* #VC VMM Communication */
        case 30ULL: /* #SX Security Exception */
            return 1;
        default:
            return 0;
    }
}

const char *shakti_exc_mnemonic(uint64_t vector)
{
    static const char *const names[SHAKTI_EXC_MAX_VECTORS] = {
        "#DE",  /* 0: Divide Error */
        "#DB",  /* 1: Debug */
        "#NMI", /* 2: Non-Maskable Interrupt */
        "#BP",  /* 3: Breakpoint */
        "#OF",  /* 4: Overflow */
        "#BR",  /* 5: Bound Range Exceeded */
        "#UD",  /* 6: Invalid Opcode */
        "#NM",  /* 7: Device Not Available */
        "#DF",  /* 8: Double Fault */
        "#CSO", /* 9: Coprocessor Segment Overrun */
        "#TS",  /* 10: Invalid TSS */
        "#NP",  /* 11: Segment Not Present */
        "#SS",  /* 12: Stack-Segment Fault */
        "#GP",  /* 13: General Protection */
        "#PF",  /* 14: Page Fault */
        "#RSV", /* 15: Reserved */
        "#MF",  /* 16: x87 Floating-Point */
        "#AC",  /* 17: Alignment Check */
        "#MC",  /* 18: Machine Check */
        "#XM",  /* 19: SIMD Floating-Point */
        "#VE",  /* 20: Virtualization */
        "#CP",  /* 21: Control Protection */
        "#RSV", /* 22 */
        "#RSV", /* 23 */
        "#RSV", /* 24 */
        "#RSV", /* 25 */
        "#RSV", /* 26 */
        "#RSV", /* 27 */
        "#HV",  /* 28: Hypervisor Injection */
        "#VC",  /* 29: VMM Communication */
        "#SX",  /* 30: Security Exception */
        "#RSV"  /* 31 */
    };

    if (vector >= (uint64_t)SHAKTI_EXC_MAX_VECTORS) {
        return "#UNK";
    }
    return names[vector];
}

int shakti_exc_format_record(
    const struct shakti_exc_frame *frame,
    uint64_t cr2,
    struct shakti_diag_buf *out
)
{
    int ok = 1;
    if (frame == NULL || out == NULL) {
        return 0;
    }

    if (!shakti_diag_puts_bounded(out, "EXC: vec=", 9U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, frame->vector)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " (", 2U)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, shakti_exc_mnemonic(frame->vector), 8U)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, ") err=", 6U)) { ok = 0; }
    if (!shakti_diag_put_hex64(out, frame->err_code)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " rip=", 5U)) { ok = 0; }
    if (!shakti_diag_put_hex64(out, frame->rip)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " rsp=", 5U)) { ok = 0; }
    if (!shakti_diag_put_hex64(out, frame->rsp)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " cs=", 4U)) { ok = 0; }
    if (!shakti_diag_put_hex64(out, frame->cs)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " rflags=", 8U)) { ok = 0; }
    if (!shakti_diag_put_hex64(out, frame->rflags)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " cr2=", 5U)) { ok = 0; }
    if (!shakti_diag_put_hex64(out, cr2)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, "\r\n", 2U)) { ok = 0; }

    return (ok && !out->truncated) ? 1 : 0;
}
