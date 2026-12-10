#ifndef EFUSE_I2C_H
#define EFUSE_I2C_H

#include <stddef.h>
#include <stdint.h>

typedef enum { I2C_OK, I2C_NACK, I2C_TIMEOUT, I2C_BUS_ERROR } i2c_result;

void i2c_init(void);
/* Addresses are 7-bit. A zero-length write performs an address probe. */
i2c_result i2c_write(uint8_t address, const uint8_t *bytes, size_t length);
/* The same deadline covers START, all bytes, and STOP. */
i2c_result i2c_write_bounded(uint8_t address, const uint8_t *bytes, size_t length, uint32_t timeout_ms);
i2c_result i2c_read_word(uint8_t address, uint16_t *value);

#endif
