#ifndef APRS_BEACON_DSP_H
#define APRS_BEACON_DSP_H

#include <stdint.h>

void dsp_init(void);
void dsp_set_frequency(uint16_t frequency_hz);
uint16_t dsp_next_sample(void);

#endif
