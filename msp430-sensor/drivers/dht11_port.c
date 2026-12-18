#include <stdarg.h>
#include <stdio.h>

#include <msp430.h>

#include "dht11_port.h"

#define DHT11_PORT_PIN BIT4

static uint8_t dht11_port_irq_was_enabled;

static uint8_t dht11_port_bus_init(void)
{
    BCSCTL1 = CALBC1_1MHZ;
    DCOCTL = CALDCO_1MHZ;

    P1SEL &= ~DHT11_PORT_PIN;
    P1SEL2 &= ~DHT11_PORT_PIN;
    P1REN &= ~DHT11_PORT_PIN;
    P1OUT |= DHT11_PORT_PIN;
    P1DIR |= DHT11_PORT_PIN;

    return 0;
}

static uint8_t dht11_port_bus_read(uint8_t *value)
{
    if (value == NULL)
    {
        return 1;
    }

    P1DIR &= ~DHT11_PORT_PIN;
    P1REN |= DHT11_PORT_PIN;
    P1OUT |= DHT11_PORT_PIN;
    *value = (P1IN & DHT11_PORT_PIN) ? 1 : 0;

    return 0;
}

static uint8_t dht11_port_bus_write(uint8_t value)
{
    P1REN &= ~DHT11_PORT_PIN;
    P1DIR |= DHT11_PORT_PIN;

    if (value != 0)
    {
        P1OUT |= DHT11_PORT_PIN;
    }
    else
    {
        P1OUT &= ~DHT11_PORT_PIN;
    }

    return 0;
}

static uint8_t dht11_port_bus_deinit(void)
{
    P1DIR &= ~DHT11_PORT_PIN;
    P1REN |= DHT11_PORT_PIN;
    P1OUT |= DHT11_PORT_PIN;

    return 0;
}

static void dht11_port_delay_ms(uint32_t ms)
{
    while (ms-- > 0)
    {
        __delay_cycles(1000);
    }
}

static void dht11_port_delay_us(uint32_t us)
{
    while (us > 0)
    {
        uint16_t ticks = us > 65535UL ? 65535U : (uint16_t)us;

        TA0CTL = TASSEL_2 | MC_0 | TACLR;
        TA0CCR0 = ticks;
        TA0CCTL0 &= ~CCIFG;
        TA0CTL |= MC_1;

        while ((TA0CCTL0 & CCIFG) == 0)
        {
        }

        TA0CTL &= ~MC_3;
        TA0CCTL0 &= ~CCIFG;
        us -= ticks;
    }
}

static void dht11_port_enable_irq(void)
{
    if (dht11_port_irq_was_enabled != 0)
    {
        __bis_SR_register(GIE);
    }
}

static void dht11_port_disable_irq(void)
{
    dht11_port_irq_was_enabled = (__get_SR_register() & GIE) != 0;
    __bic_SR_register(GIE);
}

static void dht11_port_debug_print(const char *const fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    (void)vprintf(fmt, args);
    va_end(args);
}

uint8_t dht11_port_init(dht11_handle_t *handle)
{
    if (handle == NULL)
    {
        return 2;
    }

    DRIVER_DHT11_LINK_INIT(handle, dht11_handle_t);
    DRIVER_DHT11_LINK_BUS_INIT(handle, dht11_port_bus_init);
    DRIVER_DHT11_LINK_BUS_READ(handle, dht11_port_bus_read);
    DRIVER_DHT11_LINK_BUS_WRITE(handle, dht11_port_bus_write);
    DRIVER_DHT11_LINK_BUS_DEINIT(handle, dht11_port_bus_deinit);
    DRIVER_DHT11_LINK_DELAY_MS(handle, dht11_port_delay_ms);
    DRIVER_DHT11_LINK_DELAY_US(handle, dht11_port_delay_us);
    DRIVER_DHT11_LINK_ENABLE_IRQ(handle, dht11_port_enable_irq);
    DRIVER_DHT11_LINK_DISABLE_IRQ(handle, dht11_port_disable_irq);
    DRIVER_DHT11_LINK_DEBUG_PRINT(handle, dht11_port_debug_print);

    return 0;
}
