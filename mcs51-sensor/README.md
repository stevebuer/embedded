# MCS-51 read DS18B20 sensor

Firmware to read a Dallas DS18B20 1-Wire temperature sensor with an MCS-51 family microcontroller.

<img src="1wire-breadboard.jpg" width="300">

## Hardware

This project was developed on a C51 development board built from a kit.

The MCU is an STC89C52RC programmed over the serial port using the [stcgal](https://github.com/grigorig/stcgal) serial programmer.

The DS18B20 was initially breadboarded and then soldered into a plug-in daughter board.

Onewire **DQ** pin is connceted to MCU P1.0.

### DS18B20 Pinout

| Pin | Signal |
|:--- | :---   |
| 1   | GND    |
| 2   | DQ     |
| 3   | VCC    |

DQ is pulled up to Vcc via 4.7k Ω.

## Operation

* Button S2 will turn on/off LED D1 (P2.0) and print 's2' to the console for a basic alive test.
* Button S3 will perform a Dallas 1-Wire bus scan. If no devices are detected a message: 'no presence pulse detected' is displayed on the console. Otherwise the device ID is displayed.
* Button S4 will initiate a temperature reading.
* Button S5 will initiate a calibration mode for delay time measurements with an oscilloscope on P1.7

## Temperature Conversion

Default temperature resolution is 12-bit requiring 750 ms for conversion.

Result is **Q8.4 Fixed Point**: 1 sign bit + 7 magnitude bits + 4 fractional.

### Temperature Byte Decoding

The DS18B20 outputs temperature as a 16-bit signed (2's complement) integer in the scratchpad with byte 0 as LSB and byte 1 as MSB.

1. **Combine bytes**: Shift MSB left by 8 bits and OR with LSB (`raw = (MSB << 8) | LSB`).
2. **Handle sign:** Bits 15–11 represent the sign (`0` = positive, `1` = negative). If bit 15 is `1`, convert from 16-bit two's complement (`raw -= 65536`).
3. **Scale to Celsius:** Multiply the signed integer by **0.0625 °C** per LSB at the default 12-bit resolution).

A [TCL script](hex2temp.tcl) is available to perform the conversion on the host connected to the MCU.

## Debugging

Debugging at various stages was performed via serial and with a DSO.

<img src="1wire-scope.jpg" width="300"> <img src="1wire-terminal.jpg" width="300">

# References

1. [DS18B20 Datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/ds18b20.pdf)
2. [MCS 51 User Manual](https://web.mit.edu/6.115/www/document/8051.pdf)
3. [Using the MCS-51 Microcontroller: Huang, Han-Way](https://global.oup.com/academic/product/using-the-mcs-51-microcontroller-9780195125139?cc=us&lang=en&)
4. [STC89C52 Datasheet](https://stcmicro.com/datasheet/STC89C51RC-en.pdf)
