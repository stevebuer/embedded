/*
 * Internal ADC Temp Sensor (uncalibrated)
 * 
 */

#include <msp430.h>
#include <stdint.h>
#include "adc.h"

#define BUFSIZE 16

static char buf[BUFSIZE];

static void calibrate_adc(void)
{
	/* todo */
}

void init_adc(void)
{
	/* ADC10: channel 10 and clock select */

	ADC10CTL1 = INCH_10 | ADC10SSEL_3;

	calibrate_adc();
}

char *read_adc_temp(void)
{
	/* empty test string */

	buf[0] = '0'; buf[1] = '.'; buf[2] = '0';

	return buf;
}

int32_t adc_read_temperature_milli_c(void)
{
	uint16_t adc;

	/* power on, begin conversion after 30 µs settle */

	ADC10CTL0 = SREF_1 | ADC10SHT_3 | REFON | ADC10ON;

	__delay_cycles(30);

	ADC10CTL0 |= ENC | ADC10SC;

	/* wait for conversion */

	while (ADC10CTL1 & ADC10BUSY);	

	/* read value from register */

	adc = ADC10MEM;

	/* power off */
	
	ADC10CTL0 &= ~ENC;
	ADC10CTL0 &= ~(REFON | ADC10ON);

	/* return result */

	return ((int32_t) adc - 673L) * 1000L / 1423L;
}
