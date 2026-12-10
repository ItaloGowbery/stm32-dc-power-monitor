#include "board.h"
#include "stm32f411xe.h"
#ifdef EFUSE_CONTROL
#include "control.h"
#endif

enum {
    LOAD_EN = 8,
    VIN_SENSE_EN = 3,
    LED_OK = 8,
    LED_FAULT = 9,
    BUZZER_EN = 10,
    UART_TX = 9,
    UART_RX = 10,
    HSI_HZ = 16000000,
    UART_BAUD = 115200,
    CLOCK_READY_POLLS = 20000
};

static volatile uint32_t milliseconds;
extern const uint32_t interrupt_vectors[];

static uint32_t mode_mask(unsigned pin)
{
    return 3UL << (pin * 2U);
}

void board_hold_outputs_low(void)
{
    const uint32_t pins_a = (1UL << LOAD_EN) | (1UL << VIN_SENSE_EN);
    const uint32_t pins_b = (1UL << LED_OK) | (1UL << LED_FAULT) | (1UL << BUZZER_EN);

    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN;
    (void)RCC->AHB1ENR;
    /* BSRR reset half sets each output latch low before changing MODER. */
    GPIOA->BSRR = pins_a << 16U;
    GPIOB->BSRR = pins_b << 16U;

    GPIOA->OTYPER &= ~pins_a;
    GPIOB->OTYPER &= ~pins_b;
    GPIOA->MODER = (GPIOA->MODER & ~(mode_mask(LOAD_EN) | mode_mask(VIN_SENSE_EN))) |
                   (1UL << (2U * LOAD_EN)) | (1UL << (2U * VIN_SENSE_EN));
    GPIOB->MODER = (GPIOB->MODER & ~(mode_mask(LED_OK) | mode_mask(LED_FAULT) |
                                     mode_mask(BUZZER_EN))) |
                   (1UL << (2U * LED_OK)) | (1UL << (2U * LED_FAULT)) |
                   (1UL << (2U * BUZZER_EN));
}

static bool wait_for_clock(volatile const uint32_t *reg, uint32_t mask, uint32_t expected)
{
    for (unsigned poll = 0; poll < CLOCK_READY_POLLS; ++poll) {
        if ((*reg & mask) == expected) {
            return true;
        }
    }
    return false;
}

void board_enable_vin_sense(void)
{
    GPIOA->BSRR = 1UL << VIN_SENSE_EN;
}

bool board_init(void)
{
    RCC->CR |= RCC_CR_HSION;
    if (!wait_for_clock(&RCC->CR, RCC_CR_HSIRDY, RCC_CR_HSIRDY)) {
        return false;
    }
    RCC->CFGR &= ~RCC_CFGR_SW;
    if (!wait_for_clock(&RCC->CFGR, RCC_CFGR_SWS, RCC_CFGR_SWS_HSI)) {
        return false;
    }
    RCC->CFGR &= ~(RCC_CFGR_HPRE | RCC_CFGR_PPRE1 | RCC_CFGR_PPRE2);

    SCB->VTOR = (uint32_t)(uintptr_t)interrupt_vectors;
    __DSB();
    __ISB();

    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    (void)RCC->APB2ENR;
    USART1->CR1 = 0;
    USART1->CR2 = 0;
    USART1->CR3 = 0;
    /* OVER8=0, 115200 8N1, PCLK2=16 MHz. TX starts at UART idle level. */
    USART1->BRR = (HSI_HZ + UART_BAUD / 2U) / UART_BAUD;
    USART1->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;

    const unsigned tx_shift = (UART_TX - 8U) * 4U;
    const unsigned rx_shift = (UART_RX - 8U) * 4U;
    GPIOA->AFR[1] = (GPIOA->AFR[1] & ~((15UL << tx_shift) | (15UL << rx_shift))) |
                    (7UL << tx_shift) | (7UL << rx_shift);
    GPIOA->OTYPER &= ~(1UL << UART_TX);
    GPIOA->PUPDR = (GPIOA->PUPDR & ~(mode_mask(UART_TX) | mode_mask(UART_RX))) |
                   (1UL << (2U * UART_RX));
    GPIOA->MODER = (GPIOA->MODER & ~(mode_mask(UART_TX) | mode_mask(UART_RX))) |
                   (2UL << (2U * UART_TX)) | (2UL << (2U * UART_RX));

    if (SysTick_Config(HSI_HZ / 1000U) != 0U) {
        return false;
    }
    __enable_irq();
    return true;
}

uint32_t board_take_reset_flags(void)
{
    const uint32_t flags = RCC->CSR;
    RCC->CSR |= RCC_CSR_RMVF;
    return flags;
}

void SysTick_Handler(void)
{
    ++milliseconds;
#ifdef EFUSE_CONTROL
    control_tick(milliseconds);
#endif
}

uint32_t board_millis(void)
{
    return milliseconds;
}

bool board_uart_putc(char character, uint32_t start_ms, uint32_t timeout_ms)
{
    while ((board_millis() - start_ms) < timeout_ms) {
        if ((USART1->SR & USART_SR_TXE) != 0U) {
            USART1->DR = (uint8_t)character;
            return true;
        }
    }
    return false;
}

void board_idle(void)
{
    __WFI();
}

#ifdef EFUSE_CONTROL
void board_apply_control(bool enable, bool confirmed, bool fault)
{
    GPIOA->BSRR = enable ? (1UL << LOAD_EN) : (1UL << (LOAD_EN + 16));
    GPIOB->BSRR = (confirmed ? (1UL << LED_OK) : (1UL << (LED_OK + 16))) |
                  (fault ? (1UL << LED_FAULT) : (1UL << (LED_FAULT + 16)));
}

bool board_load_is_low(void)
{
    return (GPIOA->ODR & (1UL << LOAD_EN)) == 0U;
}

bool board_watchdog_start(void)
{
    RCC->CSR |= RCC_CSR_LSION;
    if (!wait_for_clock(&RCC->CSR, RCC_CSR_LSIRDY, RCC_CSR_LSIRDY)) return false;
    IWDG->KR = 0xCCCC;
    IWDG->KR = 0x5555;
    IWDG->PR = 3U; /* Divide LSI by 32. */
    IWDG->RLR = 99U; /* 100 ms nominal at 32 kHz. */
    if (!wait_for_clock(&IWDG->SR, IWDG_SR_PVU | IWDG_SR_RVU, 0U)) return false;
    board_watchdog_refresh();
    return true;
}

void board_watchdog_refresh(void)
{
    IWDG->KR = 0xAAAA;
}

bool board_uart_try_putc(char character)
{
    if ((USART1->SR & USART_SR_TXE) == 0U) return false;
    USART1->DR = (uint8_t)character;
    return true;
}
#endif
