#include "timebase.h"

#include <stddef.h>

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
static volatile uint32_t milliseconds;
static void (*tick_callback)(void);

uint32_t board_millis(void)
{
    return milliseconds;
}

void SysTick_Handler(void)
{
    ++milliseconds;
    if (tick_callback != NULL) {
        tick_callback();
    }
}

void board_start_timebase(void (*on_tick)(void))
{
    tick_callback = on_tick;
    SCB_VTOR = (uint32_t)(uintptr_t)interrupt_vectors;
    SYST_RVR = HSI_HZ / 1000U - 1U;
    SYST_CVR = 0U;
    SYST_CSR = SYST_CLKSOURCE | SYST_TICKINT | SYST_ENABLE;
    __asm volatile ("dsb\n\tisb\n\tcpsie i" ::: "memory");
}
