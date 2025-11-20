#ifndef PHY_88E1512_H
#define PHY_88E1512_H

#include "stm32f1xx_hal.h"
#include <stdint.h>

void phy1512_reset_pin_init(void); /* optional: init reset pin if needed */
void phy1512_hw_reset(void);
int phy1512_init(uint8_t phyaddr); /* returns 0 ok, non-zero error */
int phy1512_is_link_1g(uint8_t phyaddr); /* helper to check 1G link */

#endif /* PHY_88E1512_H */
