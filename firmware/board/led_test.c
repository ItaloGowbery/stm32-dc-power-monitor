#include <stdint.h>

#define REG32(address) (*(volatile uint32_t *)(address))

#define RCC_AHB1ENR   REG32(0x40023830UL)
#define GPIOA_MODER   REG32(0x40020000UL)
#define GPIOA_OTYPER  REG32(0x40020004UL)
#define GPIOA_OSPEEDR REG32(0x40020008UL)
#define GPIOA_PUPDR   REG32(0x4002000CUL)
#define GPIOA_BSRR    REG32(0x40020018UL)
#define SYST_CSR      REG32(0xE000E010UL)
#define SYST_RVR      REG32(0xE000E014UL)
#define SYST_CVR      REG32(0xE000E018UL)
#define SCB_VTOR      REG32(0xE000ED08UL)

enum {
    GPIOAEN = 1U << 0,
    LED_GREEN = 1U << 0,
    LED_RED = 1U << 1,
    LED_PINS = LED_GREEN | LED_RED,
    LED_CONFIG_MASK = 0xFU,
    LED_OUTPUT_MODE = 0x5U,
    SYST_ENABLE = 1U << 0,
    SYST_TICKINT = 1U << 1,
    SYST_CLKSOURCE = 1U << 2,
    HSI_HZ = 16000000U,
    LED_INTERVAL_CYCLES = HSI_HZ / 2U
};

extern const uint32_t interrupt_vectors[];
static uint32_t active_led;

/* Called by the shared startup before RAM initialization and on faults. */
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

void SysTick_Handler(void)
{
    const uint32_t previous_led = active_led;
    active_led ^= LED_PINS;
    GPIOA_BSRR = (previous_led << 16U) | active_led;
}

int main(void)
{
    SCB_VTOR = (uint32_t)(uintptr_t)interrupt_vectors;
    SYST_RVR = LED_INTERVAL_CYCLES - 1U;
    SYST_CVR = 0U;

    active_led = LED_GREEN;
    GPIOA_BSRR = active_led;
    SYST_CSR = SYST_CLKSOURCE | SYST_TICKINT | SYST_ENABLE;
    __asm volatile ("dsb\n\tisb\n\tcpsie i" ::: "memory");

    for (;;) {
        __asm volatile ("wfi");
    }
}
