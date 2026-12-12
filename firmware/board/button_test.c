#include "button.h"
#include "gpio.h"

#include <stdint.h>

#define REG32(address) (*(volatile uint32_t *)(address))
#define SYST_CSR REG32(0xE000E010UL)
#define SYST_RVR REG32(0xE000E014UL)
#define SYST_CVR REG32(0xE000E018UL)
#define SCB_VTOR REG32(0xE000ED08UL)

enum {
    HSI_HZ = 16000000U,
    SYST_ENABLE = 1U << 0,
    SYST_TICKINT = 1U << 1,
    SYST_CLKSOURCE = 1U << 2
};

extern const uint32_t interrupt_vectors[];
static volatile uint32_t short_presses;
static volatile uint32_t long_presses;
static bool red_led;

void SysTick_Handler(void)
{
    switch (button_tick()) {
    case BUTTON_SHORT_PRESS:
        ++short_presses;
        red_led = !red_led;
        break;
    case BUTTON_LONG_PRESS:
        ++long_presses;
        red_led = false;
        break;
    case BUTTON_NONE:
        return;
    }
    gpio_set_alert(red_led);
}

int main(void)
{
    gpio_init_button();
    gpio_set_alert(false);
    SCB_VTOR = (uint32_t)(uintptr_t)interrupt_vectors;
    SYST_RVR = HSI_HZ / 1000U - 1U;
    SYST_CVR = 0U;
    SYST_CSR = SYST_CLKSOURCE | SYST_TICKINT | SYST_ENABLE;
    __asm volatile ("dsb\n\tisb\n\tcpsie i" ::: "memory");

    for (;;) {
        __asm volatile ("wfi");
    }
}
