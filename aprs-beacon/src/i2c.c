#include "i2c.h"

#define GPIOA_BASE          0x48000000UL
#define GPIOA_MODER         (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_OTYPER        (*(volatile uint32_t *)(GPIOA_BASE + 0x04))
#define GPIOA_OSPEEDR       (*(volatile uint32_t *)(GPIOA_BASE + 0x08))
#define GPIOA_PUPDR         (*(volatile uint32_t *)(GPIOA_BASE + 0x0C))
#define GPIOA_IDR           (*(volatile uint32_t *)(GPIOA_BASE + 0x10))
#define GPIOA_ODR           (*(volatile uint32_t *)(GPIOA_BASE + 0x14))

#define I2C_SCL_PIN         9U
#define I2C_SDA_PIN         10U
#define I2C_SCL_MASK        (1UL << I2C_SCL_PIN)
#define I2C_SDA_MASK        (1UL << I2C_SDA_PIN)
#define MCP4725_ADDRESS     0x62U

static void delay_half_period(void)
{
    __asm__ volatile (
        "movs r3, #10\n"
        "1: nop\n"
        "sub r3, #1\n"
        "cmp r3, #0\n"
        "beq 2f\n"
        "b 1b\n"
        "2:\n"
        :
        :
        : "r3", "cc"
    );
}

static void scl_high(void)
{
    GPIOA_ODR |= I2C_SCL_MASK;
}

static void scl_low(void)
{
    GPIOA_ODR &= ~I2C_SCL_MASK;
}

static void sda_high(void)
{
    GPIOA_ODR |= I2C_SDA_MASK;
}

static void sda_low(void)
{
    GPIOA_ODR &= ~I2C_SDA_MASK;
}

static void sda_input(void)
{
    GPIOA_MODER &= ~(3UL << (I2C_SDA_PIN * 2U));
}

static void sda_output(void)
{
    GPIOA_MODER = (GPIOA_MODER & ~(3UL << (I2C_SDA_PIN * 2U))) |
                  (1UL << (I2C_SDA_PIN * 2U));
}

static void i2c_start(void)
{
    sda_output();
    scl_high();
    sda_high();
    delay_half_period();
    sda_low();
    delay_half_period();
    scl_low();
}

static void i2c_stop(void)
{
    sda_output();
    scl_low();
    sda_low();
    delay_half_period();
    scl_high();
    delay_half_period();
    sda_high();
}

static int i2c_write_byte(uint8_t byte)
{
    uint8_t bit;

    sda_output();

    for (bit = 0U; bit < 8U; bit++) {
        scl_low();

        if ((byte & (0x80U >> bit)) != 0U) {
            sda_high();
        } else {
            sda_low();
        }

        delay_half_period();
        scl_high();
        delay_half_period();
    }

    scl_low();
    sda_input();
    delay_half_period();
    scl_high();
    delay_half_period();

    if ((GPIOA_IDR & I2C_SDA_MASK) != 0U) {
        scl_low();
        sda_output();
        return 0;
    }

    scl_low();
    sda_output();
    return 1;
}

void mcp4725_init(void)
{
    GPIOA_MODER = (GPIOA_MODER & ~((3UL << (I2C_SCL_PIN * 2U)) |
                                   (3UL << (I2C_SDA_PIN * 2U)))) |
                  (1UL << (I2C_SCL_PIN * 2U)) |
                  (1UL << (I2C_SDA_PIN * 2U));
    GPIOA_OTYPER |= I2C_SCL_MASK | I2C_SDA_MASK;
    GPIOA_OSPEEDR |= (3UL << (I2C_SCL_PIN * 2U)) |
                     (3UL << (I2C_SDA_PIN * 2U));
    GPIOA_PUPDR = (GPIOA_PUPDR & ~((3UL << (I2C_SCL_PIN * 2U)) |
                                    (3UL << (I2C_SDA_PIN * 2U)))) |
                  (1UL << (I2C_SCL_PIN * 2U)) |
                  (1UL << (I2C_SDA_PIN * 2U));
    GPIOA_ODR |= I2C_SCL_MASK | I2C_SDA_MASK;
}

int mcp4725_write(uint16_t value)
{
    int ok;

    value &= 0x0FFFU;
    i2c_start();

    ok = i2c_write_byte((uint8_t)(MCP4725_ADDRESS << 1U));
    ok &= i2c_write_byte((uint8_t)(value >> 8U));
    ok &= i2c_write_byte((uint8_t)value);
    i2c_stop();

    return ok;
}