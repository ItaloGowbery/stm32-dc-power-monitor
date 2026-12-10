#include "number.h"

char *text_append(char *out, const char *text)
{
    while (*text) *out++ = *text++;
    return out;
}

char *number_unsigned(char *out, uint64_t value)
{
    char digits[20];
    unsigned count = 0;
    do {
        digits[count++] = (char)('0' + value % 10U);
        value /= 10U;
    } while (value != 0U);
    while (count != 0U) *out++ = digits[--count];
    return out;
}

char *number_fixed_milli(char *out, int32_t value)
{
    uint32_t magnitude = (uint32_t)value;
    if (value < 0) {
        *out++ = '-';
        magnitude = 0U - magnitude;
    }
    out = number_unsigned(out, magnitude / 1000U);
    *out++ = '.';
    *out++ = (char)('0' + (magnitude / 100U) % 10U);
    *out++ = (char)('0' + (magnitude / 10U) % 10U);
    *out++ = (char)('0' + magnitude % 10U);
    return out;
}
