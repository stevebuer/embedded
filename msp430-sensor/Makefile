# MSP430 Project Makefile

TI_TOOLCHAIN ?= $(HOME)/ti/msp430
CC = $(TI_TOOLCHAIN)/bin/msp430-elf-gcc
MCU ?= msp430g2553
FLASHER ?= mspdebug
FLASH_DRIVER ?= rf2500

TARGET = build/msp430-sensor
SOURCES = $(wildcard src/*.c)
DRIVER_SOURCES = $(wildcard drivers/*.c)
OBJECTS = $(SOURCES:src/%.c=build/%.o) \
	$(DRIVER_SOURCES:drivers/%.c=build/%.o)

CFLAGS = -mmcu=$(MCU) -Iinc -Idrivers -I$(TI_TOOLCHAIN)/include -Wall
LDFLAGS = -L$(TI_TOOLCHAIN)/include

all: $(TARGET).elf

$(TARGET).elf: $(OBJECTS)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJECTS) -o $@

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build/%.o: drivers/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p $@

clean:
	rm -rf build

flash: $(TARGET).elf
	$(FLASHER) $(FLASH_DRIVER) "prog $(TARGET).elf"

.PHONY: all clean flash