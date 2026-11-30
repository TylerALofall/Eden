#include "kct_eden_count.h"

const char *eden_count_name(unsigned int level)
{
    if (level == 0) return "unit";
    if (level == 1) return "rod";
    if (level == 2) return "flat";
    if (level == 3) return "cube";
    if (level == 4) return "ten thousand";
    if (level == 5) return "hundred thousand";
    if (level == 6) return "million";
    if (level == 7) return "ten million";
    if (level == 8) return "hundred million";
    if (level == 9) return "billion";
    return 0;
}

int eden_count_geometry(unsigned int level, struct eden_count_level *shape)
{
    unsigned int step;

    if (level >= EDEN_COUNT_LEVELS) return 0;
    shape->cells = 1;
    shape->x = 1;
    shape->y = 1;
    shape->z = 1;
    shape->axis = '-';
    for (step = 0; step < level; step++) {
        shape->cells = shape->cells * EDEN_COUNT_RADIX;
        if (step % 3 == 0) {
            shape->x = shape->x * EDEN_COUNT_RADIX;
            shape->axis = 'x';
        } else if (step % 3 == 1) {
            shape->y = shape->y * EDEN_COUNT_RADIX;
            shape->axis = 'y';
        } else {
            shape->z = shape->z * EDEN_COUNT_RADIX;
            shape->axis = 'z';
        }
    }
    return 1;
}

int eden_count_parse(const char *text, unsigned char *pieces)
{
    unsigned int length;
    unsigned int level;

    for (length = 0; text[length]; length++) {
        if (length == EDEN_COUNT_LEVELS) return 0;
        if (text[length] < '0' || text[length] > '9') return 0;
    }
    if (length == 0) return 0;
    for (level = 0; level < length; level++) {
        pieces[level] = (unsigned char)(text[length - 1 - level] - '0');
    }
    for (; level < EDEN_COUNT_LEVELS; level++) pieces[level] = 0;
    return 1;
}

int eden_count_decimal(const unsigned char *pieces, char *text)
{
    unsigned int level;

    for (level = 0; level < EDEN_COUNT_LEVELS; level++) {
        if (pieces[level] >= EDEN_COUNT_RADIX) return 0;
    }
    level = EDEN_COUNT_LEVELS - 1;
    while (level > 0 && pieces[level] == 0) level--;
    while (level > 0) {
        *text = (char)('0' + pieces[level]);
        text++;
        level--;
    }
    text[0] = (char)('0' + pieces[0]);
    text[1] = 0;
    return 1;
}

void eden_length_split(unsigned long digits, struct eden_length *length)
{
    unsigned int remainder;

    length->cubits = digits / EDEN_CUBIT_DIGITS;
    remainder = (unsigned int)(digits % EDEN_CUBIT_DIGITS);
    length->palms = remainder / EDEN_PALM_DIGITS;
    length->digits = remainder % EDEN_PALM_DIGITS;
}

unsigned int eden_height_in_digits(unsigned int h)
{
    if (h < EDEN_HEIGHT_MIN || h > EDEN_HEIGHT_MAX) return 0;
    return h * EDEN_HEIGHT_DIGITS;
}
