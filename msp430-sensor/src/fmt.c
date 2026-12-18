/* 
 * 16-bit Formatted Output for MSP430
 *
 * Steve Buer
 * Olympic College 
 * 
 */

#include <stdint.h>
#include "uart.h"

void print_u16(uint16_t val) 
{
	const uint16_t tens[] = { 10000, 1000, 100, 10 };

	uint8_t started = 0;

	for (uint8_t i = 0; i < 4; i++) {

		char digit = '0';
		uint16_t sub = tens[i];
        
		while (val >= sub) {
			
			val -= sub;
			digit++;
		}
        
		if (digit != '0' || started) {

			putchar(digit);
			started = 1;
		}
	}
    
	/* always print the final ones digit (handles val == 0 automatically) */

	putchar((char) val + '0');
}

void print_i16(int16_t val) 
{
	if (val < 0) {

		putchar('-');

		/* 0u - (uint16_t)(-32768) evaluates cleanly to 32768u in 16-bit math */

		print_u16(0u - (uint16_t) val);
    	} else
        	print_u16((uint16_t) val);
}
