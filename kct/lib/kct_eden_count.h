#ifndef EDEN_COUNT_H
#define EDEN_COUNT_H

#define EDEN_COUNT_RADIX 10
#define EDEN_COUNT_LEVELS 10
#define EDEN_COUNT_TEXT_SIZE (EDEN_COUNT_LEVELS + 1)

#define EDEN_PALM_DIGITS 4
#define EDEN_CUBIT_PALMS 6
#define EDEN_CUBIT_DIGITS (EDEN_CUBIT_PALMS * EDEN_PALM_DIGITS)
#define EDEN_LONG_CUBIT_DIGITS (EDEN_CUBIT_DIGITS + EDEN_PALM_DIGITS)
#define EDEN_REED_LONG_CUBITS 6
#define EDEN_REED_DIGITS (EDEN_REED_LONG_CUBITS * EDEN_LONG_CUBIT_DIGITS)
#define EDEN_HEIGHT_DIGITS (EDEN_CUBIT_DIGITS / 2)
#define EDEN_HEIGHT_MIN 3
#define EDEN_HEIGHT_MAX 10

struct eden_count_level {
    unsigned long cells;
    unsigned int x;
    unsigned int y;
    unsigned int z;
    char axis;
};

struct eden_length {
    unsigned long cubits;
    unsigned int palms;
    unsigned int digits;
};

/* The caller owns the storage. Piece arrays hold EDEN_COUNT_LEVELS entries
 * with the units at index 0. Decimal output needs EDEN_COUNT_TEXT_SIZE bytes.
 * The int operations return 1 on success and 0 without writing on failure. */
const char *eden_count_name(unsigned int level);
int eden_count_geometry(unsigned int level, struct eden_count_level *shape);
int eden_count_parse(const char *text, unsigned char *pieces);
int eden_count_decimal(const unsigned char *pieces, char *text);
void eden_length_split(unsigned long digits, struct eden_length *length);
/* Zero signals that h is outside the character height range. */
unsigned int eden_height_in_digits(unsigned int h);

#endif
