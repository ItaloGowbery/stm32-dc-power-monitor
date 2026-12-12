#include "gpio.h"

#include <stdint.h>

#define REG32(address) (*(volatile uint32_t *)(address))
#define RCC_AHB1ENR   REG32(0x40023830UL)
#define GPIOA_MODER   REG32(0x40020000UL)
#define GPIOA_OTYPER  REG32(0x40020004UL)
#define GPIOA_OSPEEDR REG32(0x40020008UL)
#define GPIOA_PUPDR   REG32(0x4002000CUL)
#define GPIOA_IDR     REG32(0x40020010UL)
#define GPIOA_BSRR    REG32(0x40020018UL)

enum {
    GPIOAEN = 1U << 0,
    LED_GREEN = 1U << 0,
    LED_RED = 1U << 1,
    LED_PINS = LED_GREEN | LED_RED,
    LED_CONFIG_MASK = 0xFU,
    LED_OUTPUT_MODE = 0x5U,
    BUTTON = 1U << 2,
    BUTTON_CONFIG_MASK = 3U << 4,
    BUTTON_PULLUP = 1U << 4
};

/* Called by startup and the fault handler. */
void board_hold_outputs_low(void)
{
    RCC_AHB1ENR |= GPIOAEN;
    (void)RCC_AHB1ENR;
    GPIOA_BSRR = (uint32_t)LED_PINS << 16U;
    GPIOA_OTYPER &= ~(uint32_t)LED_PINS;
    GPIOA_OSPEEDR &= ~(uint32_t)LED_CONFIG_MASK;
    GPIOA_PUPDR &= ~(uint32_t)LED_CONFIG_MASK;
    GPIOA_MODER = (GPIOA_MODER & ~(uint32_t)LED_CONFIG_MASK) | LED_OUTPUT_MODE;
}

void gpio_set_alert(bool alert)
{
    const uint32_t active = alert ? LED_RED : LED_GREEN;
    GPIOA_BSRR = ((LED_PINS ^ active) << 16U) | active;
}

void gpio_init_button(void)
{
    GPIOA_PUPDR = (GPIOA_PUPDR & ~(uint32_t)BUTTON_CONFIG_MASK) | BUTTON_PULLUP;
    GPIOA_MODER &= ~(uint32_t)BUTTON_CONFIG_MASK;
}

bool gpio_button_pressed(void)
{
    return (GPIOA_IDR & BUTTON) == 0U;
}
