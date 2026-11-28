#include "diag_fmt.h"
#include "boot_info.h"

#define SHAKTI_DIAG_MAX_STR_SCAN 512

int buf_valid(struct shakti_diag_buf *buf)
{
    if (buf == NULL || buf->data == NULL || buf->cap == 0) {
        return 0;
    }
    if (buf->len >= buf->cap) {
        return 0;
    }
    return 1;
}

int shakti_diag_init(struct shakti_diag_buf *buf, char *backing, size_t cap)
{
    if (buf == NULL) {
        return 0;
    }
    if (backing == NULL || cap == 0) {
        buf->data = NULL;
        buf->cap = 0;
        buf->len = 0;
        buf->dropped_bytes = 0;
        buf->truncated = 1;
        return 0;
    }
    buf->data = backing;
    buf->cap = cap;
    buf->len = 0;
    buf->dropped_bytes = 0;
    buf->truncated = 0;
    buf->data[0] = '\0';
    return 1;
}

int shakti_diag_putc(struct shakti_diag_buf *buf, char c)
{
    if (!buf_valid(buf)) {
        if (buf != NULL) {
            buf->truncated = 1;
            buf->dropped_bytes++;
        }
        return 0;
    }
    /* Reserve 1 byte for NUL terminator */
    if (buf->len + 1 >= buf->cap) {
        buf->truncated = 1;
        buf->dropped_bytes++;
        buf->data[buf->cap - 1] = '\0';
        return 0;
    }
    buf->data[buf->len] = c;
    buf->len++;
    buf->data[buf->len] = '\0';
    return 1;
}

int shakti_diag_puts_bounded(struct shakti_diag_buf *buf, char *s, size_t max_chars)
{
    char *src;
    size_t limit;
    size_t i;
    int all_ok;

    if (!buf_valid(buf)) {
        if (buf != NULL) {
            buf->truncated = 1;
        }
        return 0;
    }

    if (s == NULL) {
        src = "(null)";
        limit = 6;
    } else {
        src = s;
        limit = max_chars;
    }

    all_ok = 1;
    for (i = 0; i < limit; i++) {
        if (src[i] == '\0') {
            return all_ok;
        }
        if (!shakti_diag_putc(buf, src[i])) {
            all_ok = 0;
        }
    }

    /* If we hit limit and src[limit] is still non-NUL, input exceeded bound */
    if (s != NULL && src[limit] != '\0') {
        buf->truncated = 1;
        buf->dropped_bytes++;
        all_ok = 0;
    }

    return all_ok;
}

int shakti_diag_put_u64(struct shakti_diag_buf *buf, uint64_t val)
{
    char digits[20];
    size_t count;
    int all_ok;

    if (!buf_valid(buf)) {
        if (buf != NULL) {
            buf->truncated = 1;
        }
        return 0;
    }

    if (val == 0) {
        return shakti_diag_putc(buf, '0');
    }

    count = 0;
    while (val > 0 && count < 20) {
        digits[count] = (char)('0' + (char)(val % 10));
        val = val / 10;
        count++;
    }

    all_ok = 1;
    while (count > 0) {
        count--;
        if (!shakti_diag_putc(buf, digits[count])) {
            all_ok = 0;
        }
    }
    return all_ok;
}

int shakti_diag_put_i64(struct shakti_diag_buf *buf, int64_t val)
{
    uint64_t mag;
    int ok_sign;
    int ok_mag;

    if (!buf_valid(buf)) {
        if (buf != NULL) {
            buf->truncated = 1;
        }
        return 0;
    }

    if (val < 0) {
        ok_sign = shakti_diag_putc(buf, '-');
        /*
         * Avoid signed negation overflow on INT64_MIN (-9223372036854775808):
         * compute magnitude by subtracting the unsigned value from zero.
         */
        mag = 0 - (uint64_t)val;
        ok_mag = shakti_diag_put_u64(buf, mag);
        return ok_sign && ok_mag;
    }

    return shakti_diag_put_u64(buf, (uint64_t)val);
}

int shakti_diag_put_hex64(struct shakti_diag_buf *buf, uint64_t val)
{
    char *hex_table;
    hex_table = "0123456789ABCDEF";
    int shift;
    int all_ok;

    if (!buf_valid(buf)) {
        if (buf != NULL) {
            buf->truncated = 1;
        }
        return 0;
    }

    all_ok = 1;
    if (!shakti_diag_putc(buf, '0')) {
        all_ok = 0;
    }
    if (!shakti_diag_putc(buf, 'x')) {
        all_ok = 0;
    }

    for (shift = 60; shift >= 0; shift -= 4) {
        uint8_t nibble;
        nibble = (uint8_t)((val >> (unsigned int)shift) & 0x0F);
        if (!shakti_diag_putc(buf, hex_table[nibble])) {
            all_ok = 0;
        }
    }

    return all_ok;
}

int shakti_diag_format_panic(
    struct shakti_diag_buf *buf,
    char *file,
    uint32_t line,
    uint64_t code,
    char *reason
)
{
    int ok;

    if (!buf_valid(buf)) {
        if (buf != NULL) {
            buf->truncated = 1;
        }
        return 0;
    }

    ok = 1;
    if (!shakti_diag_puts_bounded(buf, "PANIC: file=", 12)) { ok = 0; }
    if (file == NULL) file = "(unknown)";
    if (!shakti_diag_puts_bounded(buf, file, SHAKTI_DIAG_MAX_STR_SCAN)) { ok = 0; }
    if (!shakti_diag_puts_bounded(buf, " line=", 6)) { ok = 0; }
    if (!shakti_diag_put_u64(buf, (uint64_t)line)) { ok = 0; }
    if (!shakti_diag_puts_bounded(buf, " code=", 6)) { ok = 0; }
    if (!shakti_diag_put_hex64(buf, code)) { ok = 0; }
    if (!shakti_diag_puts_bounded(buf, " reason=", 8)) { ok = 0; }
    if (reason == NULL) reason = "(none)";
    if (!shakti_diag_puts_bounded(buf, reason, SHAKTI_DIAG_MAX_STR_SCAN)) { ok = 0; }
    if (!shakti_diag_putc(buf, 13)) { ok = 0; }
    if (!shakti_diag_putc(buf, 10)) { ok = 0; }

    /*
     * If truncation occurred, ensure the line still ends with an explicit
     * visible truncation suffix and CRLF when buffer capacity permits.
     */
    if (!ok || buf->truncated) {
        char *suffix;
        suffix = " [TRUNC]";
        size_t suf_len;
        suf_len = 10; /* 10 chars */
        if (buf->cap > suf_len) {
            size_t start;
            start = buf->cap - 1 - suf_len;
            size_t i;
            for (i = 0; i < suf_len - 2; i++) {
                buf->data[start + i] = suffix[i];
            }
            buf->data[buf->cap - 3] = 13;
            buf->data[buf->cap - 2] = 10;
            buf->data[buf->cap - 1] = '\0';
            buf->len = buf->cap - 1;
        } else if (buf->cap >= 4) {
            buf->data[buf->cap - 4] = '!';
            buf->data[buf->cap - 3] = 13;
            buf->data[buf->cap - 2] = '\n';
            buf->data[buf->cap - 1] = '\0';
            buf->len = buf->cap - 1;
        }
        return 0;
    }

    return 1;
}

int shakti_boot_info_validate(struct shakti_boot_info *info)
{
    if (info == NULL) {
        return 0;
    }
    if (info->loader_kind != SHAKTI_BOOT_LOADER_MULTIBOOT2 &&
        info->loader_kind != SHAKTI_BOOT_LOADER_UEFI_DIRECT) {
        return 0;
    }
    if (info->loader_kind == SHAKTI_BOOT_LOADER_MULTIBOOT2) {
        if (info->bootloader_magic != SHAKTI_MB2_BOOTLOADER_MAGIC) {
            return 0;
        }
        /* Multiboot2 boot info struct must be non-zero and 8-byte aligned */
        if (info->boot_info_phys == 0 || (info->boot_info_phys & 0x07) != 0) {
            return 0;
        }
    }
    if (info->kernel_phys_start == 0 ||
        info->kernel_phys_end <= info->kernel_phys_start) {
        return 0;
    }
    if (info->stack_bottom_phys == 0 ||
        info->stack_top_phys <= info->stack_bottom_phys) {
        return 0;
    }
    /* Stack must lie within the kernel image physical bounds [start, end] */
    if (info->stack_bottom_phys < info->kernel_phys_start ||
        info->stack_top_phys > info->kernel_phys_end) {
        return 0;
    }
    /* Require 16-byte stack alignment per x86-64 System V ABI */
    if ((info->stack_top_phys & 0x0F) != 0) {
        return 0;
    }
    /* Ensure stack contains at least 4 KiB */
    if ((info->stack_top_phys - info->stack_bottom_phys) < 4096) {
        return 0;
    }
    return 1;
}
