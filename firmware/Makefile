CROSS_COMPILE ?= arm-none-eabi-
PYTHON ?= python
OPENOCD ?= openocd
OLED_ROWS ?= 64
CMSIS_CORE ?=
CMSIS_DEVICE ?=

CC := $(CROSS_COMPILE)gcc
OBJCOPY := $(CROSS_COMPILE)objcopy
SIZE := $(CROSS_COMPILE)size
CONTROL_BUILD := build/control
ifneq ($(OLED_ROWS),64)
CONTROL_BUILD := build/control-$(OLED_ROWS)
endif
BUILD := build
ifeq ($(CONTROL),1)
BUILD := $(CONTROL_BUILD)
endif
ifeq ($(CALIBRATED),1)
ifeq ($(CONTROL),1)
BUILD := $(BUILD)-cal
else
BUILD := build/cal
endif
CAL_INPUT := calibration/local.h
endif
ELF := $(BUILD)/efuse-stm32.elf
HEX := $(BUILD)/efuse-stm32.hex
BIN := $(BUILD)/efuse-stm32.bin
OBJECTS := $(addprefix $(BUILD)/,reset.o board.o boot.o i2c.o analog.o ina219.o diagnostics.o)
ARCH := -mcpu=cortex-m4 -mthumb -mfloat-abi=soft
CPPFLAGS := -DSTM32F411xE -Iinclude -isystem "$(CMSIS_CORE)" -isystem "$(CMSIS_DEVICE)"
ifeq ($(CALIBRATED),1)
CPPFLAGS += -DEFUSE_USE_CALIBRATION -Icalibration
endif
ifeq ($(CONTROL),1)
CPPFLAGS += -DEFUSE_CONTROL -DEFUSE_OLED_ROWS=$(OLED_ROWS)
OBJECTS += $(addprefix $(BUILD)/,control.o protection.o monitor.o oled.o number.o)
endif
CFLAGS := $(ARCH) -std=c11 -Os -g3 -Wall -Wextra -Werror -Wconversion \
  -ffreestanding -ffunction-sections -fdata-sections -MMD -MP \
  -fno-if-conversion -fno-if-conversion2
LDFLAGS := $(ARCH) -nostdlib -Wl,--gc-sections,-Map=$(BUILD)/efuse-stm32.map -T board/stm32f411xe.ld

.PHONY: all build control check-deps test flash debug
all: build
build: $(ELF) $(HEX) $(BIN)
control:
	$(MAKE) CONTROL=1 build

check-deps:
	$(PYTHON) -c "from pathlib import Path; import sys; sys.exit(0 if all(Path(p).is_file() for p in sys.argv[1:]) else 'Defina CMSIS_CORE e CMSIS_DEVICE conforme o README.')" "$(CMSIS_CORE)/core_cm4.h" "$(CMSIS_DEVICE)/stm32f411xe.h"
	$(CC) --version

$(BUILD)/.dir:
	$(PYTHON) -c "from pathlib import Path; p=Path('$@'); p.parent.mkdir(parents=True, exist_ok=True); p.touch()"

$(BUILD)/reset.o: startup/reset.S | $(BUILD)/.dir
	$(CC) $(ARCH) -g3 -c $< -o $@

$(BUILD)/board.o: board/board.c Makefile $(CAL_INPUT) | $(BUILD)/.dir check-deps
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: src/%.c Makefile $(CAL_INPUT) | $(BUILD)/.dir check-deps
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(ELF): $(OBJECTS) board/stm32f411xe.ld
	$(CC) $(LDFLAGS) $(OBJECTS) -lgcc -o $@
	$(SIZE) $@

$(HEX): $(ELF)
	$(OBJCOPY) -O ihex $< $@

$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

test: export EFUSE_TEST_CONTROL_BUILD := $(CONTROL_BUILD)
test:
	$(MAKE) CONTROL=0 CALIBRATED=0 build control
	$(PYTHON) -m unittest discover -s tests -v

flash: $(ELF)
	$(OPENOCD) -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program $(ELF) verify reset exit"

debug: $(ELF)
	$(OPENOCD) -f interface/stlink.cfg -f target/stm32f4x.cfg

-include $(OBJECTS:.o=.d)
