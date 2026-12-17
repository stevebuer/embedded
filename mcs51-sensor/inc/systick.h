/*
 * systick.h
 */

#include <mcs51/8051.h>
#include "stdint.h"

void init_systick(void);

uint16_t millis(void);
uint16_t systick_read(void);

void timer0_ISR(void) __interrupt(1);
