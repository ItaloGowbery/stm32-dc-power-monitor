#ifndef EFUSE_CALIBRATION_H
#define EFUSE_CALIBRATION_H

#include <stdint.h>

#ifdef EFUSE_USE_CALIBRATION
#include "local.h"

#define EFUSE_ASSERT_GAIN(gain) _Static_assert((gain) >= 900000 && (gain) <= 1100000, "Calibration gain out of bounds")
EFUSE_ASSERT_GAIN(EFUSE_VIN_GAIN_PPM);
EFUSE_ASSERT_GAIN(EFUSE_VOUT_GAIN_PPM);
EFUSE_ASSERT_GAIN(EFUSE_I_GAIN_PPM);
#undef EFUSE_ASSERT_GAIN
_Static_assert(EFUSE_VIN_OFFSET_MV >= -500 && EFUSE_VIN_OFFSET_MV <= 500, "VIN offset out of bounds");
_Static_assert(EFUSE_I_OFFSET_UA >= -50000 && EFUSE_I_OFFSET_UA <= 50000, "Current offset out of bounds");

static inline int32_t calibration_apply(int32_t nominal, int32_t gain_ppm, int32_t offset)
{
    const int64_t product = (int64_t)nominal * gain_ppm;
    return (int32_t)((product + (product < 0 ? -500000 : 500000)) / 1000000) + offset;
}

static inline uint32_t calibration_voltage(int32_t nominal, int32_t gain_ppm, int32_t offset_mv)
{
    const int32_t voltage = calibration_apply(nominal, gain_ppm, offset_mv);
    return voltage > 0 ? (uint32_t)voltage : 0U;
}
#else
#define EFUSE_CAL_ID "nominal"
#endif

#endif
