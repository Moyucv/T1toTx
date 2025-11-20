#ifndef ETH_AUTOSPEED_H
#define ETH_AUTOSPEED_H

#include "stm32f1xx_hal.h"

void eth_check_and_adjust_mac(uint8_t phyaddr);

#endif
