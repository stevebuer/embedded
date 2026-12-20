# MSP430 ADC Notes

## Hardware

The MSP430G2553 has two ADC peripherals.

ADC10 has the internal temperatures sensor on channel 10.

## Registers

16-bit ADC control registers

* ADC10CTL0: Control 0
* ADC10CTL1: Control 1
* ADC10EA0: Input Enable 0
* ADC10EA1: Input Enable 1
* ADC10MEM: 10-bit conversion result in a format controlled by ADC10DF bit in ADC10CTL1 register
* ADC10DTC0: Data Transfer Control 0
* ADC10DTC1: Data Transfer Control 1
* ADC10SA: Data Transfer Start Address

## Temperature Conversion

10-bit result in ADC10MEM (bits 0-9) gives a range of 0-1023 decimal.

There are two options for calulating temperature:

1. Use two point factory calibration values. **Todo**
2. Nominal data sheet values **Todo**

*Measures silicon temp, not air!*
