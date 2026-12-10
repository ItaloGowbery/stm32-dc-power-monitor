#ifndef EFUSE_DIAGNOSTICS_H
#define EFUSE_DIAGNOSTICS_H

#include <stdint.h>

void diagnostics_init(void);
void diagnostics_report(uint32_t timestamp);

#endif
