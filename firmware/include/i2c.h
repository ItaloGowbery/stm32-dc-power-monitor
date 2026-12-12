#ifndef I2C_H
#define I2C_H

#include <stddef.h>
#include <stdint.h>

typedef enum { I2C_ACK, I2C_NACK, I2C_TIMEOUT, I2C_ERROR } i2c_result_t;
typedef enum { I2C_PHASE_NONE, I2C_PHASE_ADDRESS, I2C_PHASE_WRITE_DATA, I2C_PHASE_READ_DATA } i2c_phase_t;

extern volatile uint32_t i2c_last_failure_phase;

/* Initialize with APB1 at 16 MHz and external pull-ups to 3.3 V. */
void i2c_init(void);
/* Seven-bit address. A write of zero bytes tests for ACK. */
i2c_result_t i2c_write(uint8_t address, const uint8_t *data, size_t length);
i2c_result_t i2c_read_word(uint8_t address, uint16_t *word);

#endif
