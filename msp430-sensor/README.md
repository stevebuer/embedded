# MSP430 Sensor Project

Board: TI Launchpad (MSP430)

<img src="https://energia.nu/pinmaps/img/LaunchPadMSP430G2452-v1.5.jpg" width="200">

Low-power device oriented toward battery-powered applications.

* 16 bit RISC core
* 128K address space
* I2C, SPI, UART, Low Power Modes

## Peripherals (On Board)

* LED0 (PWR)
* LED1 (P1.0) Green
* LED2 (P1.6) Red
* Button S1 (RST)
* Button S2 (P1.3)
* UART Rx (P1.1), Tx (P1.2)
* I2C SDA (P1.7)
* I2C SCL (P1.6)

## Sensors

* DHT11 Temperature and Humidity Sensor (P1.4)

## Communication

* 433 Mhz ASK/OOK 

## Serial Monitor

The jumper block J3 needs to be configured with the TX/RX jumpers in the horizontal orientation for HW UART.

```
mincom -b 9600 -D /dev/ttyACM0
```

### Monitor Commands

* 0-9: push a number onto the user stack
* a: read internal ADC temp sensor
* l: toggle LED1
* s: print user stack
* +: add top 2 stack values
* \*: multiply top 2 stack values
* .: pop top of stack and print

## Toolchain

* [MSP430-GCC-OPENSOURCE](https://www.ti.com/tool/MSP430-GCC-OPENSOURCE)

```bash
7z x msp430-gcc-full-linux-x64-installer-9.3.1.2.7z
```

## IOT Hub

* To Do

## Notes

## References

* [MSP430F2/G2 User Guide](https://www.ti.com/lit/ug/slau144k/slau144k.pdf?ts=1787026635784)
* [MSP430 GCC User Guide](https://www.ti.com/lit/ug/slau646f/slau646f.pdf?ts=1787092217835&ref_url=https%253A%252F%252Fwww.ti.com%252Ftool%252FMSP430-GCC-OPENSOURCE)
* [DHT11 Datasheet](https://www.mouser.com/datasheet/2/758/DHT11-Technical-Data-Sheet-Translated-Version-1143054.pdf)
* [RadioHead 433 Mhz Library](https://www.airspayce.com/mikem/arduino/RadioHead)
* [RadioHead Github Fork](https://github.com/hallard/RadioHead)
