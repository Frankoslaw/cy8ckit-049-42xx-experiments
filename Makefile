TOOLCHAIN ?= arm-none-eabi-
CC := $(TOOLCHAIN)gcc
OBJCOPY := $(TOOLCHAIN)objcopy
SIZE := $(TOOLCHAIN)size

BUILD := build
TARGET := $(BUILD)/minimal
OBJECTS := $(BUILD)/startup.o $(BUILD)/main.o $(BUILD)/uart.o

CFLAGS := -mcpu=cortex-m0 -mthumb -std=c11 -Os -g3 -Wall -Wextra \
          -ffreestanding -fno-builtin -ffunction-sections -fdata-sections \
          -Ivendor/cmsis
LDFLAGS := -mcpu=cortex-m0 -mthumb -nostdlib \
           -Wl,--gc-sections,-Map=$(TARGET).map,--print-memory-usage \
           -T linker.ld

.PHONY: all clean
all: $(TARGET).elf $(TARGET).hex $(TARGET).bin
	$(SIZE) $(TARGET).elf

$(BUILD):
	mkdir -p $@

$(BUILD)/%.o: src/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJECTS) linker.ld
	$(CC) $(OBJECTS) $(LDFLAGS) -lgcc -o $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -rf $(BUILD)
