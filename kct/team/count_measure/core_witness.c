#include "kct_eden_count.c"

unsigned char pieces[10];
char decimal[11];
struct eden_count_level shape;
struct eden_length length;

int text_matches(const char *actual, const char *expected)
{
    while (*expected) {
        if (*actual != *expected) return 0;
        actual++;
        expected++;
    }
    return *actual == 0;
}

int geometry_is(unsigned int level, unsigned int x, unsigned int y,
                unsigned int z, char axis)
{
    if (!eden_count_geometry(level, &shape)) return 0;
    return shape.cells == (unsigned long)x * y * z &&
           shape.x == x && shape.y == y && shape.z == z && shape.axis == axis;
}

int round_trip(const char *input, const char *expected)
{
    if (!eden_count_parse(input, pieces)) return 0;
    if (!eden_count_decimal(pieces, decimal)) return 0;
    return text_matches(decimal, expected);
}

int main(void)
{
    unsigned int h;

    if (!geometry_is(0, 1, 1, 1, '-')) return 10;
    if (!geometry_is(1, 10, 1, 1, 'x')) return 11;
    if (!geometry_is(2, 10, 10, 1, 'y')) return 12;
    if (!geometry_is(3, 10, 10, 10, 'z')) return 13;
    if (!geometry_is(4, 100, 10, 10, 'x')) return 14;
    if (!geometry_is(5, 100, 100, 10, 'y')) return 15;
    if (!geometry_is(6, 100, 100, 100, 'z')) return 16;
    if (!geometry_is(7, 1000, 100, 100, 'x')) return 17;
    if (!geometry_is(8, 1000, 1000, 100, 'y')) return 18;
    if (!geometry_is(9, 1000, 1000, 1000, 'z')) return 19;
    if (eden_count_geometry(10, &shape)) return 20;
    if (shape.cells != 1000000000) return 21;
    if (!text_matches(eden_count_name(3), "cube")) return 22;
    if (!text_matches(eden_count_name(9), "billion")) return 23;
    if (eden_count_name(10)) return 24;
    if (!round_trip("0000", "0")) return 25;
    if (!round_trip("2345", "2345")) return 26;
    if (pieces[3] != 2 || pieces[2] != 3 || pieces[1] != 4 || pieces[0] != 5) return 27;
    if (!round_trip("1000000000", "1000000000")) return 28;
    if (!round_trip("9999999999", "9999999999")) return 29;
    if (eden_count_parse("10000000000", pieces)) return 30;
    if (eden_count_parse("12x5", pieces)) return 31;
    if (eden_count_parse("", pieces)) return 32;
    if (!eden_count_decimal(pieces, decimal) || !text_matches(decimal, "9999999999")) return 33;
    pieces[8] = 10;
    if (eden_count_decimal(pieces, decimal) || !text_matches(decimal, "9999999999")) return 34;
    if (EDEN_LONG_CUBIT_DIGITS != 28 || EDEN_REED_DIGITS != 168) return 35;
    eden_length_split(168, &length);
    if (length.cubits != 7 || length.palms != 0 || length.digits != 0) return 36;
    eden_length_split(31, &length);
    if (length.cubits != 1 || length.palms != 1 || length.digits != 3) return 37;
    if (eden_height_in_digits(2) || eden_height_in_digits(11)) return 38;
    for (h = 3; h <= 10; h++) {
        if (eden_height_in_digits(h) != 12 * h) return 39;
    }
    return 0;
}
