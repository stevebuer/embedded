#ifndef DHT11_PORT_H
#define DHT11_PORT_H

#include "driver_dht11.h"

/**
 * @brief Link the DHT11 driver to the MSP430 port callbacks.
 * @param[in,out] handle DHT11 driver handle
 * @return 0 on success, 2 when handle is NULL
 */
uint8_t dht11_port_init(dht11_handle_t *handle);

#endif
