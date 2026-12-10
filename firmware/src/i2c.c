#include "i2c.h"

#include "board.h"
#include "stm32f411xe.h"

enum { PCLK_MHZ = 16, STANDARD_RATE_DIVISOR = 80, TRANSFER_TIMEOUT_MS = 3 };
#define ERROR_FLAGS (I2C_SR1_AF | I2C_SR1_ARLO | I2C_SR1_OVR | I2C_SR1_TIMEOUT)

static void configure_peripheral(void)
{
    I2C1->CR1 = I2C_CR1_SWRST;
    I2C1->CR1 = 0;
    I2C1->CR2 = PCLK_MHZ;
    I2C1->OAR1 = 1UL << 14; /* Required by RM0383, even in controller mode. */
    I2C1->CCR = STANDARD_RATE_DIVISOR;
    I2C1->TRISE = PCLK_MHZ + 1U;
    I2C1->CR1 = I2C_CR1_PE;
}

void i2c_init(void)
{
    const uint32_t pins = (1UL << 6) | (1UL << 7);
    const uint32_t mode = (3UL << 12) | (3UL << 14);
    GPIOB->OTYPER |= pins;
    GPIOB->PUPDR &= ~mode; /* Pull-ups are on the PCB or display. */
    GPIOB->AFR[0] = (GPIOB->AFR[0] & 0x00FFFFFFUL) | 0x44000000UL;
    GPIOB->MODER = (GPIOB->MODER & ~mode) | (2UL << 12) | (2UL << 14);
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
    (void)RCC->APB1ENR;
    configure_peripheral();
}

static bool within(uint32_t start)
{
    return (board_millis() - start) < TRANSFER_TIMEOUT_MS;
}

static bool wait_idle(uint32_t start)
{
    while (within(start)) {
        if ((I2C1->SR2 & I2C_SR2_BUSY) == 0U && (I2C1->CR1 & I2C_CR1_STOP) == 0U) {
            return true;
        }
    }
    return false;
}

static i2c_result wait_for_flag(uint32_t flag, uint32_t start)
{
    while (within(start)) {
        const uint32_t sr = I2C1->SR1;
        if ((sr & (I2C_SR1_ARLO | I2C_SR1_OVR | I2C_SR1_TIMEOUT)) != 0U) {
            return I2C_BUS_ERROR;
        }
        if ((sr & I2C_SR1_AF) != 0U) {
            return I2C_NACK;
        }
        if ((sr & I2C_SR1_BERR) != 0U) {
            /* ES0287 2.9.1: clear a spurious controller BERR and keep polling. */
            I2C1->SR1 = (uint16_t)~I2C_SR1_BERR;
        }
        if ((sr & flag) != 0U) {
            return I2C_OK;
        }
    }
    return I2C_TIMEOUT;
}

static i2c_result address_target(uint8_t address_byte, uint32_t start)
{
    if (!wait_idle(start)) {
        return I2C_TIMEOUT;
    }
    I2C1->CR1 |= I2C_CR1_START;
    i2c_result result = wait_for_flag(I2C_SR1_SB, start);
    if (result != I2C_OK) {
        return result;
    }
    I2C1->DR = address_byte;
    return wait_for_flag(I2C_SR1_ADDR, start);
}

static void clear_addr(void)
{
    (void)I2C1->SR1;
    (void)I2C1->SR2;
}

static i2c_result finish(i2c_result result, uint32_t start)
{
    if (result != I2C_OK) {
        if ((I2C1->SR2 & I2C_SR2_MSL) != 0U && (I2C1->SR1 & I2C_SR1_ARLO) == 0U) {
            I2C1->CR1 |= I2C_CR1_STOP;
        }
        I2C1->SR1 = (uint16_t)~(ERROR_FLAGS | I2C_SR1_BERR);
    }
    if (!wait_idle(start)) {
        /* Release/reset our controller. A target holding a line still needs bench diagnosis. */
        configure_peripheral();
        return I2C_TIMEOUT;
    }
    I2C1->CR1 &= ~(I2C_CR1_ACK | I2C_CR1_POS);
    return result;
}

i2c_result i2c_write(uint8_t address, const uint8_t *bytes, size_t length)
{
    const uint32_t start = board_millis();
    i2c_result result = address_target((uint8_t)(address << 1), start);
    if (result == I2C_OK) {
        clear_addr();
        for (size_t i = 0; i < length && result == I2C_OK; ++i) {
            result = wait_for_flag(I2C_SR1_TXE, start);
            if (result == I2C_OK) {
                I2C1->DR = bytes[i];
            }
        }
        if (result == I2C_OK && length != 0U) {
            result = wait_for_flag(I2C_SR1_BTF, start);
        }
        if (result == I2C_OK) {
            I2C1->CR1 |= I2C_CR1_STOP;
        }
    }
    return finish(result, start);
}

i2c_result i2c_read_word(uint8_t address, uint16_t *value)
{
    const uint32_t start = board_millis();
    /* Two-byte RM0383 EV6_1 sequence: the POS bit moves the NACK to byte 2. */
    i2c_result result = address_target((uint8_t)(((unsigned)address << 1) | 1U), start);
    uint16_t word = 0;
    if (result == I2C_OK) {
        I2C1->CR1 = (I2C1->CR1 & ~I2C_CR1_ACK) | I2C_CR1_POS;
        clear_addr();
        result = wait_for_flag(I2C_SR1_BTF, start);
        if (result == I2C_OK) {
            I2C1->CR1 |= I2C_CR1_STOP;
            word = (uint16_t)(I2C1->DR << 8);
            word |= (uint16_t)I2C1->DR;
        }
    }
    result = finish(result, start);
    if (result == I2C_OK) {
        *value = word;
    }
    return result;
}
