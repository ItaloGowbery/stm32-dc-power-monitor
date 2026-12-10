#include "acquisition.h"

#include "board.h"
#include "calibration.h"
#include "stm32f411xe.h"

enum {
    CHANNEL_VOUT = 0, CHANNEL_VIN = 2, CHANNEL_VREF = 17,
    ADC_FULL_SCALE = 4095, FACTORY_VDDA_MV = 3300, ADC_TIMEOUT_MS = 2,
    VIN_SETTLE_MS = 5 /* Allow at least 4 ms even across a 1 ms tick boundary. */
};

#define VREFINT_CAL (*(volatile const uint16_t *)0x1FFF7A2AUL)
static uint32_t enabled_since;

void analog_init(void)
{
    GPIOA->PUPDR &= ~((3UL << 0) | (3UL << 4));
    GPIOA->MODER |= (3UL << 0) | (3UL << 4);
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;
    (void)RCC->APB2ENR;
    ADC1->CR1 = 0;
    ADC1->CR2 = 0;
    /* PCLK2 / 2 = 8 MHz. At 144 cycles VREFINT samples for 18 µs. */
    ADC1_COMMON->CCR = ADC_CCR_TSVREFE;
    ADC1->SQR1 = 0;
    ADC1->SMPR1 = 6UL << ADC_SMPR1_SMP17_Pos;
    ADC1->SMPR2 = (5UL << ADC_SMPR2_SMP0_Pos) | (5UL << ADC_SMPR2_SMP2_Pos);
    ADC1->CR2 = ADC_CR2_ADON;
    board_enable_vin_sense();
    enabled_since = board_millis();
}

static bool read_channel(unsigned channel, uint32_t *value)
{
    ADC1->SR = 0;
    ADC1->SQR3 = channel;
    ADC1->CR2 |= ADC_CR2_SWSTART;
    const uint32_t start = board_millis();
    while ((board_millis() - start) < ADC_TIMEOUT_MS) {
        if ((ADC1->SR & ADC_SR_EOC) != 0U) {
            *value = ADC1->DR & ADC_FULL_SCALE;
            return true;
        }
    }
    /* Clear a late conversion before the next diagnostic cycle. */
    ADC1->CR2 = 0;
    ADC1->CR2 = ADC_CR2_ADON;
    return false;
}

static uint32_t pin_tenth_mv(uint32_t adc, uint32_t vdda)
{
    return (adc * vdda * 10U + ADC_FULL_SCALE / 2U) / ADC_FULL_SCALE;
}

acq_status analog_read(analog_sample *sample)
{
    uint32_t reference, vin, vout;
    if ((board_millis() - enabled_since) < VIN_SETTLE_MS ||
        !read_channel(CHANNEL_VREF, &reference) || !read_channel(CHANNEL_VIN, &vin) ||
        !read_channel(CHANNEL_VOUT, &vout)) {
        return ACQ_TIMEOUT;
    }
    const uint32_t calibration = VREFINT_CAL;
    if (reference == 0U || calibration == 0U || calibration > ADC_FULL_SCALE ||
        vin == ADC_FULL_SCALE || vout == ADC_FULL_SCALE) {
        return ACQ_INVALID;
    }
    const uint32_t vdda = (FACTORY_VDDA_MV * calibration + reference / 2U) / reference;
    if (vdda < 3000U || vdda > 3600U) {
        return ACQ_INVALID;
    }
    sample->vdda_mv = vdda;
    sample->vin_mv = (pin_tenth_mv(vin, vdda) * 1599U + 500U) / 1000U;
#ifdef EFUSE_USE_CALIBRATION
    sample->vin_mv = calibration_voltage((int32_t)sample->vin_mv, EFUSE_VIN_GAIN_PPM, EFUSE_VIN_OFFSET_MV);
#endif
    sample->vout_mv = (pin_tenth_mv(vout, vdda) * 78U + 50U) / 100U;
    return ACQ_OK;
}
