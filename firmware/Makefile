CROSS_COMPILE ?= arm-none-eabi-
OPENOCD ?= openocd
SHUNT_MOHM ?= 100
ALERT_MA ?= 100
OLED_ROWS ?= 64

CC := $(CROSS_COMPILE)gcc
OBJCOPY := $(CROSS_COMPILE)objcopy
SIZE := $(CROSS_COMPILE)size
ARCH := -mcpu=cortex-m4 -mthumb -mfloat-abi=soft
CFLAGS := $(ARCH) -std=c11 -Os -g3 -Wall -Wextra -Werror -Wconversion \
	-ffreestanding -ffunction-sections -fdata-sections -MMD -MP \
	-fno-if-conversion -fno-if-conversion2
LINKER_SCRIPT := board/stm32f411xe.ld
LED_BUILD := build/led-test
LED_ELF := $(LED_BUILD)/led-test.elf
BUTTON_BUILD := build/button-test
BUTTON_ELF := $(BUTTON_BUILD)/button-test.elf
SCAN_BUILD := build/i2c-scan
SCAN_ELF := $(SCAN_BUILD)/i2c-scan.elf
PERIPHERAL_BUILD := build/peripheral-test
PERIPHERAL_ELF := $(PERIPHERAL_BUILD)/peripheral-test.elf
MONITOR_BUILD := build/monitor-$(SHUNT_MOHM)-$(ALERT_MA)-$(OLED_ROWS)
MONITOR_ELF := $(MONITOR_BUILD)/monitor.elf
BUILD_DIRS := $(LED_BUILD) $(BUTTON_BUILD) $(SCAN_BUILD) $(PERIPHERAL_BUILD) $(MONITOR_BUILD)
OPENOCD_CONFIG := -f interface/stlink.cfg -f target/stm32f4x.cfg

.PHONY: all led-test button-test i2c-scan peripheral-test monitor flash-led-test flash-button-test flash-i2c-scan flash-peripheral-test flash-monitor debug
all: led-test
led-test: $(LED_ELF) $(LED_BUILD)/led-test.bin
button-test: $(BUTTON_ELF) $(BUTTON_BUILD)/button-test.bin
i2c-scan: $(SCAN_ELF) $(SCAN_BUILD)/i2c-scan.bin
peripheral-test: $(PERIPHERAL_ELF) $(PERIPHERAL_BUILD)/peripheral-test.bin
monitor: $(MONITOR_ELF) $(MONITOR_BUILD)/monitor.bin

$(BUILD_DIRS):
	mkdir -p $@

.SECONDEXPANSION:
$(addsuffix /reset.o,$(BUILD_DIRS)): startup/reset.S | $$(@D)
	$(CC) $(ARCH) -g3 -c $< -o $@

build/%.o: board/$$(notdir $$*).c Makefile | $$(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -Iinclude -c $< -o $@

$(MONITOR_BUILD)/app.o: CPPFLAGS += -DSHUNT_MOHM=$(SHUNT_MOHM) -DALERT_MA=$(ALERT_MA) -DOLED_ROWS=$(OLED_ROWS)

$(LED_ELF): $(addprefix $(LED_BUILD)/,reset.o led_test.o) $(LINKER_SCRIPT)
$(BUTTON_ELF): $(addprefix $(BUTTON_BUILD)/,reset.o gpio.o button.o button_test.o) $(LINKER_SCRIPT)
$(SCAN_ELF): $(addprefix $(SCAN_BUILD)/,reset.o gpio.o timebase.o i2c.o i2c_scan.o) $(LINKER_SCRIPT)
$(PERIPHERAL_ELF): $(addprefix $(PERIPHERAL_BUILD)/,reset.o gpio.o timebase.o i2c.o ina219.o ssd1306.o peripheral_test.o) $(LINKER_SCRIPT)
$(MONITOR_ELF): $(addprefix $(MONITOR_BUILD)/,reset.o gpio.o button.o timebase.o i2c.o ina219.o ssd1306.o oled_text.o monitor.o app.o) $(LINKER_SCRIPT)
$(LED_ELF) $(BUTTON_ELF) $(SCAN_ELF) $(PERIPHERAL_ELF) $(MONITOR_ELF):
	$(CC) $(ARCH) -nostdlib -Wl,--gc-sections,-Map=$(@:.elf=.map) -T $(LINKER_SCRIPT) $(filter %.o,$^) -lgcc -o $@
	$(SIZE) $@

%.bin: %.elf
	$(OBJCOPY) -O binary $< $@

flash-led-test: $(LED_ELF)
	$(OPENOCD) $(OPENOCD_CONFIG) -c "program $(LED_ELF) verify reset exit"

flash-button-test: $(BUTTON_ELF)
	$(OPENOCD) $(OPENOCD_CONFIG) -c "program $(BUTTON_ELF) verify reset exit"

flash-i2c-scan: $(SCAN_ELF)
	$(OPENOCD) $(OPENOCD_CONFIG) -c "program $(SCAN_ELF) verify reset exit"

flash-peripheral-test: $(PERIPHERAL_ELF)
	$(OPENOCD) $(OPENOCD_CONFIG) -c "program $(PERIPHERAL_ELF) verify reset exit"

flash-monitor: $(MONITOR_ELF)
	$(OPENOCD) $(OPENOCD_CONFIG) -c "program $(MONITOR_ELF) verify reset exit"

debug:
	$(OPENOCD) $(OPENOCD_CONFIG)

-include $(wildcard $(addsuffix /*.d,$(BUILD_DIRS)))
