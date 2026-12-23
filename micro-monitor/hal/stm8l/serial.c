#include <stdint.h>

/*
 * Minimal STM8L serial stub for stdio compatibility.
 * The monitor core can replace this with real UART init later.
 */

int putchar(int c)
{
    (void)c;
    return c;
}

void init_serial(void)
{
}

void init_system(void)
{
}

void init_systick(void)
{
}

void init_gpio(void)
{
}

void init_i2c(void)
{
}

void init_onewire(void)
{
}
