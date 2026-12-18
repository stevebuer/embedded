/*
 * MSP430 Sensor Controller
 * Steve Buer
 * Olympic College
 *
 */

#include <msp430.h>
#include <stdint.h>
#include "uart.h"
#include "command.h"

#define DELAY 250

void delay_ms(uint16_t ms)
{
	for (int i = 0; i < ms; i++)
		__delay_cycles(1000);
}

void init_gpio()
{
	/* LED1 pin mode output, set low */
	
	P1DIR |= BIT0;
	P1OUT &= ~BIT0;

	/* LED2 pin mode output, set high */

	P1DIR |= BIT6;
	P1OUT |= BIT6;

	/* S2 is active-low; enable internal pull-up */

	P1DIR &= ~BIT3;
	P1REN |= BIT3;
	P1OUT |= BIT3;
}

uint8_t button_pressed()
{
	return (P1IN & BIT3) == 0;
}

int main()
{
	/* stop watchdog timer */

	WDTCTL = WDTPW | WDTHOLD;

	/* init */

	init_gpio();
	init_uart();
	init_cmd();

	while (1) {

		cmd_buf = uart_getchar();

		if (cmd_buf)
			process_cmd();
		
		P1OUT ^= BIT6;

		if (button_pressed())
			P1OUT ^= BIT0;

		delay_ms(DELAY);
	}
}
