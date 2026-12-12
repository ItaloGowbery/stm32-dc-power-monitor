#include "i2c.h"
#include "timebase.h"

#include <stdbool.h>

#define REG32(address) (*(volatile uint32_t *)(address))
#define RCC_AHB1ENR   REG32(0x40023830UL)
#define RCC_APB1ENR   REG32(0x40023840UL)
#define GPIOB_MODER   REG32(0x40020400UL)
#define GPIOB_OTYPER  REG32(0x40020404UL)
#define GPIOB_OSPEEDR REG32(0x40020408UL)
#define GPIOB_PUPDR   REG32(0x4002040CUL)
#define GPIOB_IDR     REG32(0x40020410UL)
#define GPIOB_BSRR    REG32(0x40020418UL)
#define GPIOB_AFRL    REG32(0x40020420UL)
#define I2C1_CR1      REG32(0x40005400UL)
#define I2C1_CR2      REG32(0x40005404UL)
#define I2C1_OAR1     REG32(0x40005408UL)
#define I2C1_DR       REG32(0x40005410UL)
#define I2C1_SR1      REG32(0x40005414UL)
#define I2C1_SR2      REG32(0x40005418UL)
#define I2C1_CCR      REG32(0x4000541CUL)
#define I2C1_TRISE    REG32(0x40005420UL)

enum {
    SCL = 1U << 6,
    SDA = 1U << 7,
    I2C_PIN_FIELDS = (3U << 12) | (3U << 14),
    PIN_GPIO_OUTPUT = (1U << 12) | (1U << 14),
    PIN_AF = (2U << 12) | (2U << 14),
    CR1_PE = 1U << 0,
    CR1_START = 1U << 8,
    CR1_STOP = 1U << 9,
    CR1_POS = 1U << 11,
    CR1_SWRST = 1U << 15,
    SR1_SB = 1U << 0,
    SR1_ADDR = 1U << 1,
    SR1_BTF = 1U << 2,
    SR1_TXE = 1U << 7,
    SR1_BERR = 1U << 8,
    SR1_ARLO = 1U << 9,
    SR1_AF = 1U << 10,
    SR1_OVR = 1U << 11,
    SR1_TIMEOUT = 1U << 14,
    SR1_FAILURE = SR1_ARLO | SR1_OVR | SR1_TIMEOUT,
    SR2_MSL = 1U << 0,
    SR2_BUSY = 1U << 1,
    PCLK1_MHZ = 16,
    /* Standard mode: 16 MHz / (2 * CCR 160) = 50 kHz. */
    STANDARD_CCR = 160,
    TIMEOUT_MS = 10
};

volatile uint32_t i2c_last_failure_phase;

static void configure_i2c(void)
{
    I2C1_CR1 = CR1_SWRST;
    I2C1_CR1 = 0;
    I2C1_CR2 = PCLK1_MHZ;
    I2C1_OAR1 = 1U << 14;
    I2C1_CCR = STANDARD_CCR;
    I2C1_TRISE = PCLK1_MHZ + 1U;
    I2C1_CR1 = CR1_PE;
}

static void line_delay(void)
{
    const uint32_t start = board_millis();
    while (board_millis() - start < 2U) {
        __asm volatile ("wfi");
    }
}

static void clear_bus(void)
{
    if ((GPIOB_IDR & (SCL | SDA)) != SCL) {
        return;
    }
    I2C1_CR1 = 0;
    GPIOB_BSRR = SCL | SDA;
    GPIOB_MODER = (GPIOB_MODER & ~(uint32_t)I2C_PIN_FIELDS) | PIN_GPIO_OUTPUT;

    /* The targets release SDA after receiving the remaining clocks of an interrupted byte. */
    for (unsigned pulse = 0; pulse < 9U && (GPIOB_IDR & SDA) == 0U; ++pulse) {
        GPIOB_BSRR = (uint32_t)SCL << 16U;
        line_delay();
        GPIOB_BSRR = SCL;
        line_delay();
        if ((GPIOB_IDR & SCL) == 0U) {
            break;
        }
    }
    if ((GPIOB_IDR & SCL) != 0U) {
        GPIOB_BSRR = (uint32_t)SCL << 16U;
        GPIOB_BSRR = (uint32_t)SDA << 16U;
        line_delay();
        GPIOB_BSRR = SCL;
        line_delay();
    }
    GPIOB_BSRR = SDA;
    line_delay();
    GPIOB_MODER = (GPIOB_MODER & ~(uint32_t)I2C_PIN_FIELDS) | PIN_AF;
}

void i2c_init(void)
{
    RCC_AHB1ENR |= 1UL << 1;
    (void)RCC_AHB1ENR;
    GPIOB_OTYPER |= SCL | SDA;
    GPIOB_OSPEEDR = (GPIOB_OSPEEDR & ~(uint32_t)I2C_PIN_FIELDS) | (1UL << 12) | (1UL << 14);
    GPIOB_PUPDR &= ~(uint32_t)I2C_PIN_FIELDS;
    GPIOB_AFRL = (GPIOB_AFRL & 0x00FFFFFFUL) | 0x44000000UL;
    GPIOB_MODER = (GPIOB_MODER & ~(uint32_t)I2C_PIN_FIELDS) | PIN_AF;
    RCC_APB1ENR |= 1UL << 21;
    (void)RCC_APB1ENR;
    clear_bus();
    configure_i2c();
}

static bool within_timeout(uint32_t start)
{
    return board_millis() - start < TIMEOUT_MS;
}

static bool wait_idle(uint32_t start)
{
    while (within_timeout(start)) {
        if ((I2C1_SR2 & SR2_BUSY) == 0U && (I2C1_CR1 & CR1_STOP) == 0U) {
            return true;
        }
    }
    return false;
}

static i2c_result_t wait_flag(uint32_t flag, uint32_t start)
{
    while (within_timeout(start)) {
        const uint32_t status = I2C1_SR1;
        if ((status & SR1_FAILURE) != 0U) {
            return I2C_ERROR;
        }
        if ((status & SR1_AF) != 0U) {
            return I2C_NACK;
        }
        if ((status & SR1_BERR) != 0U) {
            /* ES0287: a spurious controller BERR does not end the frame. */
            I2C1_SR1 = (uint16_t)~SR1_BERR;
        }
        if ((status & flag) != 0U) {
            return I2C_ACK;
        }
    }
    return I2C_TIMEOUT;
}

static i2c_result_t start_transfer(uint32_t address_byte, uint32_t start)
{
    i2c_last_failure_phase = I2C_PHASE_ADDRESS;
    if (!wait_idle(start)) {
        return I2C_TIMEOUT;
    }

    I2C1_CR1 |= CR1_START;
    i2c_result_t result = wait_flag(SR1_SB, start);
    if (result == I2C_ACK) {
        I2C1_DR = address_byte;
        result = wait_flag(SR1_ADDR, start);
    }
    return result;
}

static void clear_addr(void)
{
    (void)I2C1_SR1;
    (void)I2C1_SR2;
}

static i2c_result_t finish(i2c_result_t result, uint32_t start)
{
    I2C1_SR1 = (uint16_t)~(SR1_FAILURE | SR1_AF | SR1_BERR);
    if (!wait_idle(start)) {
        clear_bus();
        configure_i2c();
        return I2C_TIMEOUT;
    }
    I2C1_CR1 &= ~(uint32_t)CR1_POS;
    if (result == I2C_ACK) {
        i2c_last_failure_phase = I2C_PHASE_NONE;
    }
    return result;
}

i2c_result_t i2c_write(uint8_t address, const uint8_t *data, size_t length)
{
    const uint32_t start = board_millis();
    i2c_result_t result = start_transfer((uint32_t)address << 1U, start);
    if (result == I2C_ACK) {
        clear_addr();
        for (size_t i = 0; i < length && result == I2C_ACK; ++i) {
            if (i == 0U) {
                i2c_last_failure_phase = I2C_PHASE_WRITE_DATA;
            }
            result = wait_flag(SR1_TXE, start);
            if (result == I2C_ACK) {
                i2c_last_failure_phase = I2C_PHASE_WRITE_DATA;
                I2C1_DR = data[i];
            }
        }
        if (length != 0U && result == I2C_ACK) {
            result = wait_flag(SR1_BTF, start);
        }
    }
    if ((I2C1_SR2 & SR2_MSL) != 0U) {
        I2C1_CR1 |= CR1_STOP;
    }
    return finish(result, start);
}

i2c_result_t i2c_read_word(uint8_t address, uint16_t *word)
{
    const uint32_t start = board_millis();
    i2c_result_t result = start_transfer(((uint32_t)address << 1U) | 1U, start);
    uint16_t data = 0;
    if (result == I2C_ACK) {
        /* ACK stays clear. With POS set, the NACK applies to byte two. */
        I2C1_CR1 |= CR1_POS;
        clear_addr();
        i2c_last_failure_phase = I2C_PHASE_READ_DATA;
        result = wait_flag(SR1_BTF, start);
        if (result == I2C_ACK) {
            I2C1_CR1 |= CR1_STOP;
            data = (uint16_t)(I2C1_DR << 8U);
            data |= (uint16_t)I2C1_DR;
        }
    }
    if (result != I2C_ACK && (I2C1_SR2 & SR2_MSL) != 0U) {
        I2C1_CR1 |= CR1_STOP;
    }
    result = finish(result, start);
    if (result == I2C_ACK) {
        *word = data;
    }
    return result;
}
