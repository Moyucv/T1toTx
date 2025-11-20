/**
 * eth_autospeed.c
 * helper to check PHY link speed and reconfigure MAC if necessary
 * NOTE: STM32F107 cannot actually operate at 1Gbps - this is primarily a management hook.
 */

#include "eth_autospeed.h"
#include "eth_mdio_c45.h"
#include "usart.h"
#include "stm32f1xx_hal.h"

extern ETH_HandleTypeDef heth;

void eth_check_and_adjust_mac(uint8_t phyaddr)
{
    /* Example: read AN status and PMA/PMA status to detect 1G negotiated */
    uint16_t an_status = MDIO_C45_Read(phyaddr, 7, 0x0001);
    char buf[80];
    snprintf(buf, sizeof(buf), "[ETH_AS] AN status=0x%04X\\r\\n", an_status);
    UART_SendString(buf);

    /* If vendor status indicates 1G, notify user; to switch MAC you'd need to reinit HAL_ETH (but F107 cannot 1G) */
    /* Implementation placeholder: parse vendor-specific status to detect 1G (left as exercise dependent on PHY) */
}
