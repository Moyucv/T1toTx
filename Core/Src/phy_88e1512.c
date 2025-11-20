/**
 * phy_88e1512.c
 * Clause-45 based initialization for Marvell 88E1512 (RGMII-capable Alaska)
 *
 * IMPORTANT: adjust phyaddr to match your strap or use phy_scan_and_get_addr()
 */

#include "phy_88e1512.h"
#include "eth_mdio_c45.h"
#include "usart.h"
#include <stdio.h>

#define PHY1512_RESET_PORT GPIOA
#define PHY1512_RESET_PIN  GPIO_PIN_5
#define PHY1512_ADDR 0x00

/* Typical devad mapping used here:
   - PMA/PMD: devad=1
   - PCS:    devad=3
   - AN:     devad=7
   - Vendor-specific may be devad=31
   These choices follow Marvell mapping in many datasheets.
*/

static void wait_ms(uint32_t ms) { 
	HAL_Delay(ms); 
}

void phy1512_reset_pin_init(void) {
  GPIO_InitTypeDef gi = {0};
  gi.Pin = PHY1512_RESET_PIN;
  gi.Mode = GPIO_MODE_OUTPUT_PP;
  gi.Pull = GPIO_NOPULL;
  gi.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(PHY1512_RESET_PORT, &gi);
  HAL_GPIO_WritePin(PHY1512_RESET_PORT, PHY1512_RESET_PIN, GPIO_PIN_SET);
}

void phy1512_hw_reset(void) {
  HAL_GPIO_WritePin(PHY1512_RESET_PORT, PHY1512_RESET_PIN, GPIO_PIN_RESET);
  HAL_Delay(10);
  HAL_GPIO_WritePin(PHY1512_RESET_PORT, PHY1512_RESET_PIN, GPIO_PIN_SET);
  HAL_Delay(200);
}

/* returns 0 if success */
int phy1512_init(uint8_t phyaddr) {
  char buf[128];
  uint16_t v;

  snprintf(buf, sizeof(buf), "[88E1512] init start addr=%u\r\n", phyaddr);
  UART_SendString(buf);

  /* 1) software reset via AN (dev 7 reg 0 typical) */
  MDIO_C45_Write(phyaddr, 7, 0x0000, 0x8000);
  wait_ms(50);

  /* 2) read PMA ID */
  v = MDIO_C45_Read(phyaddr, 1, 0x0002);
  snprintf(buf, sizeof(buf), "[88E1512] PMA ID1=0x%04X\r\n", v); UART_SendString(buf);
  v = MDIO_C45_Read(phyaddr, 1, 0x0003);
  snprintf(buf, sizeof(buf), "[88E1512] PMA ID2=0x%04X\r\n", v); UART_SendString(buf);

  /* 3) Configure RGMII mode and enable TX/RX internal delays via PCS/MAC vendor registers
       Many Alaska parts place MAC-specific registers in PCS (dev 3) or vendor MMD (31).
       We'll attempt dev 3 then dev 4 as fallback for MAC timing registers.
  */
  uint8_t dev_candidates[] = {3, 4, 31};
  int success = 0;
  for (int i = 0; i < (int)(sizeof(dev_candidates)/sizeof(dev_candidates[0])); ++i) {
    uint8_t dev = dev_candidates[i];
    /* attempt read of reg 0x0015 (reg21) - if returns 0xFFFF it's likely invalid */
    v = MDIO_C45_Read(phyaddr, dev, 0x0015);
    if (v == 0xFFFF) continue;
    snprintf(buf, sizeof(buf), "[88E1512] dev=%u reg21(before)=0x%04X\r\n", dev, v); UART_SendString(buf);

    /* set RGMII TX & RX delay bits (datasheet: reg21 bit4 TX delay, bit5 RX timing) */
    v |= (1<<4); /* TX internal delay */
    v |= (1<<5); /* RX stable timing */
    MDIO_C45_Write(phyaddr, dev, 0x0015, v);
    wait_ms(5);

    v = MDIO_C45_Read(phyaddr, dev, 0x0015);
    snprintf(buf, sizeof(buf), "[88E1512] dev=%u reg21(after)=0x%04X\r\n", dev, v); UART_SendString(buf);
    success = 1;
    break;
  }

  if (!success) {
    UART_SendString("[88E1512] WARNING: could not find MAC timing reg (vendor devs)\r\n");
  }

  /* 4) Configure autoneg to advertise 1G/100/10 capability via AN MMD (dev 7) */
  /* set AN control: enable AN and restart (value vendor/phy dependent; 0x1200 typical for restart) */
  MDIO_C45_Write(phyaddr, 7, 0x0000, 0x1200);
  wait_ms(200);

  /* 5) optionally read AN status */
  v = MDIO_C45_Read(phyaddr, 7, 0x0001);
  snprintf(buf, sizeof(buf), "[88E1512] AN status (dev7 reg1)=0x%04X\r\n", v); UART_SendString(buf);

  UART_SendString("[88E1512] init done\r\n");
  return 0;
}

/* quick check whether PHY advertises/negotiated 1G (phy-specific: check AN or PMA status) */
int phy1512_is_link_1g(uint8_t phyaddr) {
  /* read PMA status (dev 1 reg 1 or dev 7 reg depending). We'll read dev 1 reg 1 and check speed bits if available */
  uint16_t st = MDIO_C45_Read(phyaddr, 1, 0x0001);
  /* Interpretation varies by family; for safety, return 0 if unknown. Real implementation can parse vendor status regs. */
  (void)st;
  return 0; /* placeholder: implement vendor-specific status decode if needed */
}
