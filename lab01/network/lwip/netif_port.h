#ifndef NETIF_PORT_H
#define NETIF_PORT_H

#include <stdint.h>
#include "lwip/netif.h"

uint32_t ethernetif_tx_status(void);

err_t ethernetif_init(struct netif *netif);
err_t ethernetif_test_tx(struct netif *netif);

void ethernetif_hw_init(void);
void ethernetif_input(struct netif *netif);

#endif