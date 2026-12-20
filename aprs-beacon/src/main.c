#include <stdint.h>

#include "dsp.h"
#include "i2c.h"

#define RCC_BASE            0x40021000UL
#define RCC_CR              (*(volatile uint32_t *)(RCC_BASE + 0x00))
#define RCC_CFGR            (*(volatile uint32_t *)(RCC_BASE + 0x04))
#define RCC_AHBENR          (*(volatile uint32_t *)(RCC_BASE + 0x14))
#define RCC_APB1ENR         (*(volatile uint32_t *)(RCC_BASE + 0x1C))

#define TIM3_BASE           0x40000400UL
#define TIM3_CR1            (*(volatile uint32_t *)(TIM3_BASE + 0x00))
#define TIM3_DIER           (*(volatile uint32_t *)(TIM3_BASE + 0x0C))
#define TIM3_SR             (*(volatile uint32_t *)(TIM3_BASE + 0x10))
#define TIM3_EGR            (*(volatile uint32_t *)(TIM3_BASE + 0x14))
#define TIM3_PSC            (*(volatile uint32_t *)(TIM3_BASE + 0x28))
#define TIM3_ARR            (*(volatile uint32_t *)(TIM3_BASE + 0x2C))

#define NVIC_ISER           (*(volatile uint32_t *)0xE000E100UL)
#define TIM3_IRQ_BIT        (1UL << 16U)

#define HSI_ON              (1UL << 0U)
#define HSI_READY           (1UL << 1U)
#define PLL_ON              (1UL << 24U)
#define PLL_READY           (1UL << 25U)
#define PLLSRC_HSI_DIV2     (1UL << 16U)
#define PLLMUL12            (10UL << 18U)
#define SYSCLK_PLL          (2UL << 0U)
#define SYSCLK_STATUS_PLL   (2UL << 2U)

#define GPIOA_CLOCK         (1UL << 17U)
#define TIM3_CLOCK          (1UL << 1U)
#define TIMER_UPDATE_IRQ    (1UL << 0U)

#define TONE_SWITCH_SAMPLES 5000U

static volatile uint32_t sample_count;
static volatile uint32_t i2c_error_count;

static void clock_init(void)
{
    RCC_CR |= HSI_ON;
    while ((RCC_CR & HSI_READY) == 0U) {
    }

    RCC_CFGR &= ~((15UL << 18U) | PLLSRC_HSI_DIV2);
    RCC_CFGR |= PLLSRC_HSI_DIV2 | PLLMUL12;
    RCC_CR |= PLL_ON;

    while ((RCC_CR & PLL_READY) == 0U) {
    }

    RCC_CFGR = (RCC_CFGR & ~3UL) | SYSCLK_PLL;
    while ((RCC_CFGR & (3UL << 2U)) != SYSCLK_STATUS_PLL) {
    }

    RCC_AHBENR |= GPIOA_CLOCK;
    RCC_APB1ENR |= TIM3_CLOCK;
}

static void timer_init(void)
{
    TIM3_CR1 = 0U;
    TIM3_PSC = 0U;
    TIM3_ARR = 4799U;
    TIM3_EGR = TIMER_UPDATE_IRQ;
    TIM3_SR = 0U;
    TIM3_DIER = TIMER_UPDATE_IRQ;
    TIM3_CR1 = 1U;
    NVIC_ISER |= TIM3_IRQ_BIT;
}

void SystemInit(void)
{
}

void TIM3_Handler(void)
{
    uint16_t dac_value;

    TIM3_SR &= ~TIMER_UPDATE_IRQ;
    sample_count++;

    if ((sample_count % TONE_SWITCH_SAMPLES) == 0U) {
        if ((sample_count / TONE_SWITCH_SAMPLES) & 1U) {
            dsp_set_frequency(2200U);
        } else {
            dsp_set_frequency(1200U);
        }
    }

    dac_value = dsp_next_sample();
    if (mcp4725_write(dac_value) == 0) {
        i2c_error_count++;
    }
}

int main(void)
{
    clock_init();
    mcp4725_init();
    dsp_init();
    timer_init();

    while (1) {
        __asm__ volatile ("wfi");
    }
}
