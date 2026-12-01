/* kct_elf_gate.c - Shakti OS Day/Night Elf Gate & Immutable Dark Lock (3-Way Covenant).
 *
 * THREAT MODEL:
 *   A stable pair exposes damage whenever a Light byte and its Night twin
 *   cease to be complements. Consistently changed twins still agree. Step 3
 *   checks the pair against the independent TREE_PIN / MANIFEST.sha256
 *   anchor (Ledger A-7). The immutable-image path also relies on the boot
 *   mapper to enforce RO and NX, including aliases. Gate 3 tests that path.
 *
 * ALIASING & LANE CONTRACT:
 *   The byte-loop implementation below is the canonical KCT lane source (zero
 *   casts, zero standard headers, zero heap, zero float/SIMD, char unsigned).
 *   Do NOT replace the canonical byte loop with unaligned pointer casts; any
 *   hosted x86-64 u64 fast path must live in a separate arch-specific module
 *   guarded by strict alignment checks.
 *
 * GATE 0 (LAW-BY-GREP):
 *   elf_seal_write() is the writer for guarded mutable Day slots.
 *   elf_seal_pair() reads an existing Day and initializes its writable Night.
 *   Gate 0 lints single-line named stores in kernel and tests. Review aliases
 *   and other write paths separately.
 *
 * CALLER CONTRACT:
 *   len is nonnegative; each supplied range spans at least len bytes.
 *   Keep Day and Night disjoint. An output may share its exact range with
 *   an input; avoid partial overlaps. The diff destination may be zero.
 *   Readers need a stable pair; the two stores are separate. Serialize
 *   mutation and inspection when a pair is shared. Initialize image Night
 *   before locking it; mutable slots need their own writable twins.
 */

/* Verify every byte satisfies (day ^ night) == 255.
 * Returns 0 if pristine, or (byte_offset + 1) of the first mismatch. */
long elf_verify_range(char *day, char *night, long len)
{
    long i;
    long d;
    long n;
    i = 0;
    while (i < len) {
        d = day[i] & 255;
        n = night[i] & 255;
        if ((d ^ n) != 255) return i + 1;
        i++;
    }
    return 0;
}

/* Compute exact bit-level diff mask between old Dark and new Light:
 *   mask = (~(old_night ^ new_day)) & 255 == (old_day ^ new_day) & 255.
 * Writes diff_out[i] if diff_out != 0. Returns count of changed bytes. */
long elf_diff_count(char *old_night, char *new_day, char *diff_out, long len)
{
    long i;
    long o;
    long d;
    long mask;
    long changed;
    i = 0;
    changed = 0;
    while (i < len) {
        o = old_night[i] & 255;
        d = new_day[i] & 255;
        mask = (255 - (o ^ d)) & 255;
        if (diff_out) diff_out[i] = mask;
        if (mask != 0) changed++;
        i++;
    }
    return changed;
}

/* Seal an existing Light buffer into its Night twin (night[i] = ~day[i]). */
void elf_seal_pair(char *day, char *night, long len)
{
    long i;
    i = 0;
    while (i < len) {
        night[i] = (255 - (day[i] & 255)) & 255;
        i++;
    }
}

/* The ONLY legal writer for mutable guarded slot buffers (enforced by Gate 0).
 * Copies src[0..len) into dst_day and writes exact complement into dst_night. */
void elf_seal_write(char *dst_day, char *dst_night, char *src, long len)
{
    long i;
    long b;
    i = 0;
    while (i < len) {
        b = src[i] & 255;
        dst_day[i] = b;
        dst_night[i] = (255 - b) & 255;
        i++;
    }
}
