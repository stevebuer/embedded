#include "dsp.h"

#define AUDIO_SAMPLE_RATE 10000U
#define DAC_MIDPOINT      2048U

static const int16_t sine_table[16] = {
     0,  96, 177, 231, 250, 231, 177,  96,
     0, -96, -177, -231, -250, -231, -177, -96
};

static uint32_t phase_accumulator;
static uint32_t phase_step;

void dsp_init(void)
{
    phase_accumulator = 0U;
    dsp_set_frequency(1200U);
}

void dsp_set_frequency(uint16_t frequency_hz)
{
    phase_step = ((uint32_t)frequency_hz * 65536U) / AUDIO_SAMPLE_RATE;
}

uint16_t dsp_next_sample(void)
{
    uint16_t table_index;

    phase_accumulator += phase_step;
    table_index = (uint16_t)(phase_accumulator >> 12U) & 0x0FU;

    return (uint16_t)(DAC_MIDPOINT + sine_table[table_index]);
}
