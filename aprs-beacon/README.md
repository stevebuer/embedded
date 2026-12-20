# Microcontroller APRS Beacon

## STM32F030F4P6 audio-output test

The current firmware is a minimal MCP4725 output test. It alternates between
1200 Hz and 2200 Hz every half second at a 10 kHz DAC update rate.

### Wiring

- STM32F030F4P6 PA9 -> MCP4725 SCL
- STM32F030F4P6 PA10 -> MCP4725 SDA
- MCP4725 VDD -> 3.3 V
- MCP4725 GND -> ground
- MCP4725 VOUT -> oscilloscope or radio interface

The firmware uses software I2C and assumes the Adafruit MCP4725 address
`0x62`. The pins are configured with internal pull-ups; external 4.7 kOhm
pull-ups are also suitable.

The MCP4725 output is DC-coupled. Use a series capacitor and attenuation
before connecting it to a radio microphone input. Check the Icom V-86
accessory pinout and expected microphone level before making that connection.

### Build

```sh
make -C aprs-beacon clean all
```

The output is:

```text
aprs-beacon/build/stm32f030f4p6-aprs-audio.bin
```

This target is sized for the STM32F030F4P6 16 KB flash and 4 KB RAM. It
requires the existing `ax25-decoder` startup and linker files in this repository.
