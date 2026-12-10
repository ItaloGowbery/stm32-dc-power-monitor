#ifndef EFUSE_NUMBER_H
#define EFUSE_NUMBER_H

#include <stdint.h>

/* Append to caller-owned storage, returning the new end without a terminator. */
char *text_append(char *out, const char *text);
char *number_unsigned(char *out, uint64_t value);
char *number_fixed_milli(char *out, int32_t value);

#endif
