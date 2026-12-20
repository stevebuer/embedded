# STM32F030F4P6 audio-output test

ARM_GCC = arm-none-eabi-gcc
ARM_OBJCOPY = arm-none-eabi-objcopy
ARM_SIZE = arm-none-eabi-size

TARGET = stm32f030f4p6-aprs-audio
DEVICE = STM32F030x6

CFLAGS = -mcpu=cortex-m0 -mthumb -mfloat-abi=soft
CFLAGS += -Wall -Wextra -Werror -O2 -g -std=c11
CFLAGS += -D$(DEVICE) -ffunction-sections -fdata-sections
CFLAGS += -Iinc -Isrc

LDFLAGS = -mcpu=cortex-m0 -mthumb -mfloat-abi=soft
LDFLAGS += --specs=nosys.specs -nostartfiles
LDFLAGS += -Wl,--gc-sections -Wl,-Map=build/output.map
LDFLAGS += -T../ax25-decoder/stm32f030f4p6.ld

SRC_C = src/main.c src/i2c.c src/dsp.c
SRC_S = ../ax25-decoder/src/startup.s
OBJ_C = $(SRC_C:src/%.c=build/%.o)
OBJ_S = $(SRC_S:../ax25-decoder/src/%.s=build/%.o)
OBJ = $(OBJ_C) $(OBJ_S)

ELF = build/$(TARGET).elf
BIN = build/$(TARGET).bin
HEX = build/$(TARGET).hex

.PHONY: all clean size

all: $(BIN) $(HEX) size

build:
	mkdir -p $@

build/%.o: src/%.c | build
	$(ARM_GCC) $(CFLAGS) -c $< -o $@

build/startup.o: $(SRC_S) | build
	$(ARM_GCC) $(CFLAGS) -c $< -o $@

$(ELF): $(OBJ)
	$(ARM_GCC) $(LDFLAGS) $(OBJ) -o $@

$(BIN): $(ELF)
	$(ARM_OBJCOPY) -O binary $< $@

$(HEX): $(ELF)
	$(ARM_OBJCOPY) -O ihex $< $@

size: $(ELF)
	$(ARM_SIZE) $<

clean:
	rm -rf build
