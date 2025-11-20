#ifndef PHY_88Q2112_H
#define PHY_88Q2112_H

#include "stm32f1xx_hal.h"

void phy2112_reset_pin_init(void);
void phy2112_hw_reset(void);
int phy2112_init(uint8_t phyaddr);
int phy2112_is_link_1g(uint8_t phyaddr);

#endif /* PHY_88Q2112_H */
