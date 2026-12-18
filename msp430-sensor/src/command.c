/* 
 * Simple serial command processor for MSP430
 *
 * Steve Buer
 * Olympic College 
 * 
 */

#include <msp430.h>
#include <stdio.h>
#include "uart.h"

#undef putchar

char cmd_buf = 0;

void init_cmd()
{
	putchar('o');
	putchar('k');
	putchar(' ');
}

void process_cmd()
{
	char c = cmd_buf;

	cmd_buf = 0;

	switch (c) {

		case 'l':
			P1OUT ^= BIT0;
			break;
		default:
			putchar('?');
			break;
	}

	putchar('o');
	putchar('k');
	putchar(' ');
}
