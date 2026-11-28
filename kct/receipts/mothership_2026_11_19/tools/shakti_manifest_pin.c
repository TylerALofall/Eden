/*
 * tools/shakti_manifest_pin.c
 *
 * Pure C99, zero-heap, zero-Git, zero-Python revision and manifest gate.
 * Computes 64-bit FNV-1a content pins and byte sizes for each file argument,
 * plus an aggregate tree pin across all listed files in order.
 *
 * Modes:
 *   shakti_manifest_pin selftest
 *   shakti_manifest_pin write <MANIFEST_OUT> <FILE> [FILE ...]
 *   shakti_manifest_pin check <MANIFEST_IN>  <FILE> [FILE ...]
 */

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

#define FNV1A64_OFFSET 14695981039346656037ULL
#define FNV1A64_PRIME  1099511628211ULL

#define MAX_MANIFEST_FILES 256U
#define MAX_PATH_LEN       256U
#define READ_CHUNK_SIZE    4096U

struct manifest_entry {
    uint64_t pin;
    uint64_t size;
    char     path[MAX_PATH_LEN];
};

static struct manifest_entry g_loaded[MAX_MANIFEST_FILES];
static unsigned char         g_io_buf[READ_CHUNK_SIZE];

static uint64_t fnv1a64_Step(uint64_t h, const unsigned char *buf, size_t len)
{
    size_t i;
    for (i = 0U; i < len; i++) {
        h ^= (uint64_t)buf[i];
        h *= FNV1A64_PRIME;
    }
    return h;
}

static int hash_file(const char *path, uint64_t *out_pin, uint64_t *out_size)
{
    FILE *fp;
    uint64_t h;
    uint64_t total;
    size_t n;

    if (path == NULL || out_pin == NULL || out_size == NULL) {
        return 0;
    }

    fp = fopen(path, "rb");
    if (fp == NULL) {
        return 0;
    }

    h = FNV1A64_OFFSET;
    total = 0ULL;

    for (;;) {
        n = fread(g_io_buf, 1U, sizeof(g_io_buf), fp);
        if (n > 0U) {
            h = fnv1a64_Step(h, g_io_buf, n);
            total += (uint64_t)n;
        }
        if (n < sizeof(g_io_buf)) {
            if (ferror(fp)) {
                (void)fclose(fp);
                return 0;
            }
            break;
        }
    }

    if (fclose(fp) != 0) {
        return 0;
    }

    *out_pin = h;
    *out_size = total;
    return 1;
}

static int run_selftest(void)
{
    static const unsigned char abc[3] = { 'a', 'b', 'c' };
    uint64_t h_empty = fnv1a64_Step(FNV1A64_OFFSET, abc, 0U);
    uint64_t h_abc   = fnv1a64_Step(FNV1A64_OFFSET, abc, 3U);

    if (h_empty != 0xCBF29CE484222325ULL) {
        fprintf(stderr, "SELFTEST FAIL: empty vector got %016llX\n",
                (unsigned long long)h_empty);
        return 2;
    }
    if (h_abc != 0xE71FA2190541574BULL) {
        fprintf(stderr, "SELFTEST FAIL: abc vector got %016llX\n",
                (unsigned long long)h_abc);
        return 2;
    }
    printf("SHAKTI_MANIFEST_PIN: selftest=PASS fnv1a64_empty=CBF29CE484222325 fnv1a64_abc=E71FA2190541574B\n");
    return 0;
}

static int compute_tree_pin(int file_count, char **files, uint64_t *out_tree_pin,
                            struct manifest_entry *entries)
{
    int i;
    uint64_t tree_h = FNV1A64_OFFSET;

    if (file_count <= 0 || (size_t)file_count > MAX_MANIFEST_FILES) {
        return 0;
    }

    for (i = 0; i < file_count; i++) {
        size_t plen = strlen(files[i]);
        uint8_t pin_bytes[8];
        int b;

        if (plen == 0U || plen >= MAX_PATH_LEN) {
            return 0;
        }
        if (!hash_file(files[i], &entries[i].pin, &entries[i].size)) {
            fprintf(stderr, "SHAKTI_MANIFEST_PIN: REFUSED (cannot hash '%s')\n", files[i]);
            return 0;
        }
        memcpy(entries[i].path, files[i], plen + 1U);

        /* Fold path and little-endian file pin into aggregate tree pin */
        tree_h = fnv1a64_Step(tree_h, (const unsigned char *)files[i], plen);
        for (b = 0; b < 8; b++) {
            pin_bytes[b] = (uint8_t)((entries[i].pin >> (unsigned int)(b * 8)) & 0xFFULL);
        }
        tree_h = fnv1a64_Step(tree_h, pin_bytes, 8U);
    }

    *out_tree_pin = tree_h;
    return 1;
}

static int cmd_write(const char *manifest_path, int file_count, char **files)
{
    uint64_t tree_pin = 0ULL;
    FILE *out;
    int i;

    if (!compute_tree_pin(file_count, files, &tree_pin, g_loaded)) {
        return 2;
    }

    out = fopen(manifest_path, "wb");
    if (out == NULL) {
        fprintf(stderr, "SHAKTI_MANIFEST_PIN: REFUSED (cannot open '%s' for write)\n", manifest_path);
        return 2;
    }

    fprintf(out, "TREE_PIN|%016llX|%d\n", (unsigned long long)tree_pin, file_count);
    for (i = 0; i < file_count; i++) {
        fprintf(out, "FILE|%016llX|%llu|%s\n",
                (unsigned long long)g_loaded[i].pin,
                (unsigned long long)g_loaded[i].size,
                g_loaded[i].path);
    }

    if (fclose(out) != 0) {
        return 2;
    }

    printf("SHAKTI_MANIFEST_PIN: mode=WRITE tree_pin=%016llX files=%d manifest=%s\n",
           (unsigned long long)tree_pin, file_count, manifest_path);
    return 0;
}

static int cmd_check(const char *manifest_path, int file_count, char **files)
{
    uint64_t cur_tree_pin = 0ULL;
    uint64_t exp_tree_pin = 0ULL;
    int exp_count = 0;
    FILE *in;
    int i;
    int diffs = 0;

    if (!compute_tree_pin(file_count, files, &cur_tree_pin, g_loaded)) {
        return 2;
    }

    in = fopen(manifest_path, "rb");
    if (in == NULL) {
        fprintf(stderr, "SHAKTI_MANIFEST_PIN: REFUSED (cannot open '%s' for check)\n", manifest_path);
        return 2;
    }

    if (fscanf(in, "TREE_PIN|%16llX|%d\n", (unsigned long long *)&exp_tree_pin, &exp_count) != 2) {
        (void)fclose(in);
        fprintf(stderr, "SHAKTI_MANIFEST_PIN: REFUSED (malformed header in '%s')\n", manifest_path);
        return 2;
    }

    if (exp_count != file_count) {
        fprintf(stderr, "SHAKTI_MANIFEST_PIN: MISMATCH file_count expected=%d actual=%d\n",
                exp_count, file_count);
        diffs++;
    }

    for (i = 0; i < exp_count && i < file_count; i++) {
        unsigned long long f_pin = 0ULL;
        unsigned long long f_size = 0ULL;
        char f_path[MAX_PATH_LEN];

        if (fscanf(in, "FILE|%16llX|%llu|%255[^\n]\n", &f_pin, &f_size, f_path) != 3) {
            (void)fclose(in);
            fprintf(stderr, "SHAKTI_MANIFEST_PIN: REFUSED (malformed entry %d)\n", i);
            return 2;
        }
        if (strcmp(f_path, g_loaded[i].path) != 0 ||
            (uint64_t)f_pin != g_loaded[i].pin ||
            (uint64_t)f_size != g_loaded[i].size) {
            printf("CHANGED: path=%s expected=%016llX actual=%016llX\n",
                   g_loaded[i].path, f_pin, (unsigned long long)g_loaded[i].pin);
            diffs++;
        }
    }

    (void)fclose(in);

    if (diffs == 0 && exp_tree_pin == cur_tree_pin) {
        printf("SHAKTI_MANIFEST_PIN: mode=CHECK status=PASS tree_pin=%016llX files=%d\n",
               (unsigned long long)cur_tree_pin, file_count);
        return 0;
    }

    printf("SHAKTI_MANIFEST_PIN: mode=CHECK status=CHANGED diffs=%d expected_tree=%016llX actual_tree=%016llX\n",
           diffs, (unsigned long long)exp_tree_pin, (unsigned long long)cur_tree_pin);
    return 1;
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "selftest") == 0) {
        return run_selftest();
    }
    if (argc >= 4 && strcmp(argv[1], "write") == 0) {
        return cmd_write(argv[2], argc - 3, &argv[3]);
    }
    if (argc >= 4 && strcmp(argv[1], "check") == 0) {
        return cmd_check(argv[2], argc - 3, &argv[3]);
    }

    fprintf(stderr, "Usage:\n"
                    "  %s selftest\n"
                    "  %s write <MANIFEST_OUT> <FILE> [FILE ...]\n"
                    "  %s check <MANIFEST_IN>  <FILE> [FILE ...]\n",
            argv[0], argv[0], argv[0]);
    return 2;
}
