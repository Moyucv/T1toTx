#ifndef C45_MDIO_H
#define C45_MDIO_H
#include <stdint.h>
#include "stm32f1xx_hal.h"

void ETH_MDIO_C45_Init(uint32_t mdc_delay_us);
void MDIO_C45_Write(uint8_t phy, uint8_t devad, uint16_t reg, uint16_t data);
uint16_t MDIO_C45_Read(uint8_t phy, uint8_t devad, uint16_t reg);

/* helper to scan PHY addresses (reads MMD 1 reg 2/3 ID) */
int phy_scan_and_get_addr(void);

#endif
