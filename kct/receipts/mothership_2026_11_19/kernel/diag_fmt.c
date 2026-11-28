#include "diag_fmt.h"
#include "boot_info.h"

#define SHAKTI_DIAG_MAX_STR_SCAN 512U

static int buf_valid(const struct shakti_diag_buf *buf)
{
    if (buf == NULL || buf->data == NULL || buf->cap == 0U) {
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
    if (backing == NULL || cap == 0U) {
        buf->data = NULL;
        buf->cap = 0U;
        buf->len = 0U;
        buf->dropped_bytes = 0U;
        buf->truncated = 1;
        return 0;
    }
    buf->data = backing;
    buf->cap = cap;
    buf->len = 0U;
    buf->dropped_bytes = 0U;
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
    if (buf->len + 1U >= buf->cap) {
        buf->truncated = 1;
        buf->dropped_bytes++;
        buf->data[buf->cap - 1U] = '\0';
        return 0;
    }
    buf->data[buf->len] = c;
    buf->len++;
    buf->data[buf->len] = '\0';
    return 1;
}

int shakti_diag_puts_bounded(struct shakti_diag_buf *buf, const char *s, size_t max_chars)
{
    const char *src;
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
        limit = 6U;
    } else {
        src = s;
        limit = max_chars;
    }

    all_ok = 1;
    for (i = 0U; i < limit; i++) {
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

    if (val == 0ULL) {
        return shakti_diag_putc(buf, '0');
    }

    count = 0U;
    while (val > 0ULL && count < sizeof(digits)) {
        digits[count] = (char)('0' + (char)(val % 10ULL));
        val /= 10ULL;
        count++;
    }

    all_ok = 1;
    while (count > 0U) {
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
         * compute magnitude in unsigned arithmetic as 0ULL - (uint64_t)val.
         */
        mag = 0ULL - (uint64_t)val;
        ok_mag = shakti_diag_put_u64(buf, mag);
        return (ok_sign && ok_mag) ? 1 : 0;
    }

    return shakti_diag_put_u64(buf, (uint64_t)val);
}

int shakti_diag_put_hex64(struct shakti_diag_buf *buf, uint64_t val)
{
    static const char hex_table[16] = "0123456789ABCDEF";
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
        uint8_t nibble = (uint8_t)((val >> (unsigned int)shift) & 0x0FULL);
        if (!shakti_diag_putc(buf, hex_table[nibble])) {
            all_ok = 0;
        }
    }

    return all_ok;
}

int shakti_diag_format_panic(
    struct shakti_diag_buf *buf,
    const char *file,
    uint32_t line,
    uint64_t code,
    const char *reason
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
    if (!shakti_diag_puts_bounded(buf, "PANIC: file=", 12U)) { ok = 0; }
    if (!shakti_diag_puts_bounded(buf, file != NULL ? file : "(unknown)", SHAKTI_DIAG_MAX_STR_SCAN)) { ok = 0; }
    if (!shakti_diag_puts_bounded(buf, " line=", 6U)) { ok = 0; }
    if (!shakti_diag_put_u64(buf, (uint64_t)line)) { ok = 0; }
    if (!shakti_diag_puts_bounded(buf, " code=", 6U)) { ok = 0; }
    if (!shakti_diag_put_hex64(buf, code)) { ok = 0; }
    if (!shakti_diag_puts_bounded(buf, " reason=", 8U)) { ok = 0; }
    if (!shakti_diag_puts_bounded(buf, reason != NULL ? reason : "(none)", SHAKTI_DIAG_MAX_STR_SCAN)) { ok = 0; }
    if (!shakti_diag_puts_bounded(buf, "\r\n", 2U)) { ok = 0; }

    /*
     * If truncation occurred, ensure the line still ends with an explicit
     * visible truncation suffix and CRLF when buffer capacity permits.
     */
    if (!ok || buf->truncated) {
        static const char suffix[] = " [TRUNC]\r\n";
        size_t suf_len = sizeof(suffix) - 1U; /* 10 chars */
        if (buf->cap > suf_len) {
            size_t start = buf->cap - 1U - suf_len;
            size_t i;
            for (i = 0U; i < suf_len; i++) {
                buf->data[start + i] = suffix[i];
            }
            buf->data[buf->cap - 1U] = '\0';
            buf->len = buf->cap - 1U;
        } else if (buf->cap >= 4U) {
            buf->data[buf->cap - 4U] = '!';
            buf->data[buf->cap - 3U] = '\r';
            buf->data[buf->cap - 2U] = '\n';
            buf->data[buf->cap - 1U] = '\0';
            buf->len = buf->cap - 1U;
        }
        return 0;
    }

    return 1;
}

int shakti_boot_info_validate(const struct shakti_boot_info *info)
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
        if (info->boot_info_phys == 0ULL || (info->boot_info_phys & 0x07ULL) != 0ULL) {
            return 0;
        }
    }
    if (info->kernel_phys_start == 0ULL ||
        info->kernel_phys_end <= info->kernel_phys_start) {
        return 0;
    }
    if (info->stack_bottom_phys == 0ULL ||
        info->stack_top_phys <= info->stack_bottom_phys) {
        return 0;
    }
    /* Stack must lie within the kernel image physical bounds [start, end] */
    if (info->stack_bottom_phys < info->kernel_phys_start ||
        info->stack_top_phys > info->kernel_phys_end) {
        return 0;
    }
    /* Require 16-byte stack alignment per x86-64 System V ABI */
    if ((info->stack_top_phys & 0x0FULL) != 0ULL) {
        return 0;
    }
    /* Ensure stack contains at least 4 KiB */
    if ((info->stack_top_phys - info->stack_bottom_phys) < 4096ULL) {
        return 0;
    }
    return 1;
}
