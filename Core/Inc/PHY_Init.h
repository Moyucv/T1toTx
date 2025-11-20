#ifndef __PHY_INIT_H__
#define __PHY_INIT_H__

#include <stdint.h>

/* Public API */
void phy_init_all_auto(void);            /* 扫描并对所有发现的 PHY 使用 AN 初始化(默认) */
void phy_init_all_forced_1000(void);     /* 扫描并对所有发现的  PHY 强制1000M 初始化 */

void phy_init_88e1512_an(uint8_t phyaddr);
void phy_init_88q2112_an(uint8_t phyaddr);

void phy_init_88e1512_force_1000(uint8_t phyaddr);
void phy_init_88q2112_force_1000(uint8_t phyaddr);

/* Link check / status printing */
int phy_check_link(uint8_t phyaddr, int *link_up, int *speed_mbps, int *duplex_full);
void phy_print_status_all(void);

/* FreeRTOS task (optional) */
void phy_link_task(void *argument); /* create as task to poll links and print status */

#endif /* __PHY_INIT_H__ */
