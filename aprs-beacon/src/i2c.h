#ifndef APRS_BEACON_I2C_H
#define APRS_BEACON_I2C_H

#include <stdint.h>

void mcp4725_init(void);
int mcp4725_write(uint16_t value);

#endif
