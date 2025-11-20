#ifndef __ETH_PHY_C45_H__
#define __ETH_PHY_C45_H__
#include "stm32f1xx_hal.h"

void ETH_MDIO_C45_Init(uint32_t mdc_delay_us);
HAL_StatusTypeDef HAL_ETH_WritePHYRegister_EX_C45(ETH_HandleTypeDef *heth,
                                                  uint8_t phyaddr,
                                                  uint8_t devad,
                                                  uint16_t regad,
                                                  uint16_t value);
HAL_StatusTypeDef HAL_ETH_ReadPHYRegister_EX_C45(ETH_HandleTypeDef *heth,
                                                 uint8_t phyaddr,
                                                 uint8_t devad,
                                                 uint16_t regad,
                                                 uint16_t *value);
void PHY1512_Reset(void);
void PHY2112_Reset(void);
void PHY1512_Init(uint8_t phyaddr);
void PHY2112_Init(uint8_t phyaddr);
#endif


