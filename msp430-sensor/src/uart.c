/*
 * MSP430 UART routines
 */

#include <stdio.h>
#include <msp430.h>

#undef putchar

void init_uart()
{
        /* set DCO to calibrated 1 MHz */

        BCSCTL1 = CALBC1_1MHZ;
        DCOCTL = CALDCO_1MHZ;

        /* Route P1.1 (RX) and P1.2 (TX) to USCI_A0 */

        P1DIR &= ~BIT1;               /* P1.1 RX input */
        P1DIR |= BIT2;                /* P1.2 TX output */
        P1SEL  |= BIT1 | BIT2;
        P1SEL2 |= BIT1 | BIT2;

        /* put USCI_A0 into reset state to allow configuration */

        UCA0CTL1 |= UCSWRST;

        /* select SMCLK (1 MHz) as clock source & configure 9600 baud */

        UCA0CTL1 |= UCSSEL_2;         /* SMCLK source */
        UCA0BR0 = 104;                /* Baud divider */
        UCA0BR1 = 0;
        UCA0MCTL = UCBRS0;            /* Modulation UCBRSx = 1 (fine-tunes timing) */

        /* release USCI_A0 from reset */

        UCA0CTL1 &= ~UCSWRST;
}

unsigned char uart_getchar()
{
	if (!(IFG2 & UCA0RXIFG))
		return 0;

	return UCA0RXBUF;
}

int putchar(int c) 
{
	/* Wait until TX buffer is ready */

	while (!(IFG2 & UCA0TXIFG));  

	/* Load character into transmit buffer */

	UCA0TXBUF = c;

	return c;
}
