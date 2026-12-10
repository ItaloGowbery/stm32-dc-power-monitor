#include "board.h"
#include "calibration.h"
#include "diagnostics.h"
#include "stm32f411xe.h"
#ifdef EFUSE_CONTROL
#include "control.h"
#endif

enum { UART_BOOT_TIMEOUT_MS = 50, DIAGNOSTIC_INTERVAL_MS = 1000 };

static bool write_text(const char *text, uint32_t start_ms)
{
    for (; *text != '\0'; ++text) {
        if (!board_uart_putc(*text, start_ms, UART_BOOT_TIMEOUT_MS)) {
            return false;
        }
    }
    return true;
}

static bool write_reset_causes(uint32_t flags, uint32_t start)
{
    static const struct {
        uint32_t mask;
        const char *name;
    } causes[] = {
        { RCC_CSR_PORRSTF, "POR" }, { RCC_CSR_BORRSTF, "BOR" },
        { RCC_CSR_PINRSTF, "PIN" }, { RCC_CSR_SFTRSTF, "SOFTWARE" },
        { RCC_CSR_IWDGRSTF, "IWDG" }, { RCC_CSR_WWDGRSTF, "WWDG" },
        { RCC_CSR_LPWRRSTF, "LOW_POWER" }
    };
    bool first = true;
    for (unsigned i = 0; i < sizeof(causes) / sizeof(causes[0]); ++i) {
        if ((flags & causes[i].mask) != 0U) {
            if ((!first && !write_text("+", start)) || !write_text(causes[i].name, start)) {
                return false;
            }
            first = false;
        }
    }
    return !first || write_text("UNKNOWN", start);
}

static void write_boot_record(uint32_t reset_flags)
{
    const uint32_t start = board_millis();
    const char hex_digits[] = "0123456789abcdef";
    char value[9];
    for (unsigned i = 0; i < 8U; ++i) {
        value[i] = hex_digits[(reset_flags >> (28U - i * 4U)) & 15U];
    }
    value[8] = '\0';

    if (write_text("BOOT fw=" EFUSE_FIRMWARE_VERSION " hw=" EFUSE_HARDWARE_REVISION
                   " phase=" EFUSE_PHASE " load=OFF reset=", start) && write_reset_causes(reset_flags, start) &&
#ifdef EFUSE_CONTROL
        write_text(" csv=1 cal=" EFUSE_CAL_ID, start) &&
#elif defined(EFUSE_USE_CALIBRATION)
        write_text(" cal=" EFUSE_CAL_ID, start) &&
#endif
        write_text(" rcc_csr=0x", start) && write_text(value, start)) {
        (void)write_text("\r\n", start);
    }
}

int main(void)
{
    const uint32_t reset_flags = board_take_reset_flags();
    if (board_init()) {
        write_boot_record(reset_flags);
#ifdef EFUSE_CONTROL
        if (control_init()) {
            for (;;) {
                const uint32_t before = board_millis();
                control_foreground();
                if (board_millis() == before) board_idle();
            }
        }
#else
        diagnostics_init();
        uint32_t last = board_millis();
        for (;;) {
            const uint32_t now = board_millis();
            if ((now - last) >= DIAGNOSTIC_INTERVAL_MS) {
                diagnostics_report(now);
                last = now;
            }
            board_idle();
        }
#endif
    }
    for (;;) {
        board_idle();
    }
}
