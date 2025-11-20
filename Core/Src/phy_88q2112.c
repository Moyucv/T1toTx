/**
 * phy_88q2112.c
 * Clause-45 initialization for Marvell 88Q2112 (1000BASE-T1)
 *
 * config includes enabling T1->SGMII mapping / SGMII interface if board uses SGMII to MAC.
 * Adjust phyaddr and vendor bits to match your board straps and PHY silicon revision.
 */

#include "phy_88q2112.h"
#include "eth_mdio_c45.h"
#include "usart.h"
#include <stdio.h>

#define PHY2112_RESET_PORT GPIOC
#define PHY2112_RESET_PIN  GPIO_PIN_10

static void wait_ms(uint32_t ms) { HAL_Delay(ms); }

void phy2112_reset_pin_init(void) {
  GPIO_InitTypeDef gi = {0};
  gi.Pin = PHY2112_RESET_PIN;
  gi.Mode = GPIO_MODE_OUTPUT_PP;
  gi.Pull = GPIO_NOPULL;
  gi.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(PHY2112_RESET_PORT, &gi);
  HAL_GPIO_WritePin(PHY2112_RESET_PORT, PHY2112_RESET_PIN, GPIO_PIN_SET);
}

void phy2112_hw_reset(void) {
  HAL_GPIO_WritePin(PHY2112_RESET_PORT, PHY2112_RESET_PIN, GPIO_PIN_RESET);
  HAL_Delay(10);
  HAL_GPIO_WritePin(PHY2112_RESET_PORT, PHY2112_RESET_PIN, GPIO_PIN_SET);
  HAL_Delay(200);
}

/* returns 0 if OK */
int phy2112_init(uint8_t phyaddr) {
  char buf[128];
  uint16_t v;

  snprintf(buf, sizeof(buf), "[88Q2112] init start addr=%u\r\n", phyaddr);
  UART_SendString(buf);

  /* 1) Soft reset (PMA or Common reset) */
  MDIO_C45_Write(phyaddr, 1, 0x0000, 0x8000);
  wait_ms(50);

  /* 2) Read PMA ID (verify) */
  v = MDIO_C45_Read(phyaddr, 1, 0x0002);
  snprintf(buf, sizeof(buf), "[88Q2112] PMA ID1=0x%04X\r\n", v); UART_SendString(buf);
  v = MDIO_C45_Read(phyaddr, 1, 0x0003);
  snprintf(buf, sizeof(buf), "[88Q2112] PMA ID2=0x%04X\r\n", v); UART_SendString(buf);

  /* 3) Configure PCS/SerDes/SGMII mapping
     - vendor reg locations vary by PHY revision; many Marvell parts expose PCS reg 0x0011 or vendor 0x8011
     - we'll attempt to read PCS reg 0x0011 (dev 3) and set SGMII bits (vendor dependent)
  */
  v = MDIO_C45_Read(phyaddr, 3, 0x0011);
  if (v != 0xFFFF) {
    snprintf(buf, sizeof(buf), "[88Q2112] PCS reg0x11(before)=0x%04X\r\n", v); UART_SendString(buf);

    /* example bits: bit1 SGMII enable, bit2 TX delay, bit3 RX delay (vendor dependent) */
    v |= (1<<1) | (1<<2) | (1<<3);
    MDIO_C45_Write(phyaddr, 3, 0x0011, v);
    wait_ms(10);
    v = MDIO_C45_Read(phyaddr, 3, 0x0011);
    snprintf(buf, sizeof(buf), "[88Q2112] PCS reg0x11(after)=0x%04X\r\n", v); UART_SendString(buf);
  } else {
    UART_SendString("[88Q2112] PCS reg 0x11 not accessible\n");
  }

  /* 4) Enable 1000BASE-T1 mapping/T1 master mode if needed: example vendor reg dev=1 reg=0x0834 set bit */
  MDIO_C45_Write(phyaddr, 1, 0x0834, 0x0040); /* vendor example: enable T1 mapping */
  wait_ms(10);

  /* 5) Restart autoneg (AN dev 7 reg 0 typical) */
  MDIO_C45_Write(phyaddr, 7, 0x0000, 0x1200);
  wait_ms(200);

  /* 6) Read AN status */
  v = MDIO_C45_Read(phyaddr, 7, 0x0001);
  snprintf(buf, sizeof(buf), "[88Q2112] AN status dev7 reg1=0x%04X\r\n", v); UART_SendString(buf);

  UART_SendString("[88Q2112] init done\r\n");
  return 0;
}

int phy2112_is_link_1g(uint8_t phyaddr) {
  /* vendor-specific status decode needed — placeholder returns 0 */
  (void)phyaddr;
  return 0;
}
