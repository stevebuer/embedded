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
#include "fmt.h"

#undef putchar

/* command character from uart */

char cmd_buf = 0;

/* user stack, pointer */

#define UST_SIZE 4

int ust[UST_SIZE];

int *usp = 0;

/* init */

void init_cmd()
{
	putchar('o');
	putchar('k');
	putchar(' ');
}

/* handler */

void process_cmd()
{
	char c = cmd_buf;

	cmd_buf = 0;

	switch (c) {

		/* push a digit on the forth-ish user stack */

		case '0': case '1': case '2': case '3': case '4':
		case '5': case '6': case '7': case '8': case '9':
			ust[*usp] = c - '0';
			usp++;
			break;

		/* toggle led */

		case 'l':
			P1OUT ^= BIT0;
			break;

		/* print stack */

		case 's':
			for (int i = 0; i < *usp + 1; i++)
				print_i16(ust[i]);
			break;

		case '+':
			if (*usp >= 2)  {
				ust[*usp - 1] = ust[*usp] + ust[*usp - 1];
				usp--;
			} else 
				goto error; 
			break;

		/* cmd error */

		error:
		default:
			putchar('?');
			break;
	}

	putchar('\r'); // fixme in putchar
	putchar('\n');
	putchar('o');
	putchar('k');
	putchar(' ');
}

