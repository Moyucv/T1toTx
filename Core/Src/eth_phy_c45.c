#include "eth_phy_c45.h"
#include "stm32f1xx_hal.h"
#include "gpio.h" // CubeMX generated; must provide PA2/PC1 pin defs

/* Pin mapping (must match CubeMX) */
#define MDIO_PORT GPIOA
#define MDIO_PIN  GPIO_PIN_2
#define MDC_PORT  GPIOC
#define MDC_PIN   GPIO_PIN_1

static volatile int mdio_delay_loops = 20;

static inline void mdio_delay(void){
  for (volatile int i=0;i<mdio_delay_loops;i++) __NOP();
}

static void mdio_out(void){
  GPIO_InitTypeDef gi={0};
  gi.Pin = MDIO_PIN; gi.Mode = GPIO_MODE_OUTPUT_PP; gi.Pull = GPIO_NOPULL; gi.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(MDIO_PORT,&gi);
}

static void mdio_in(void){
  GPIO_InitTypeDef gi={0};
  gi.Pin = MDIO_PIN; gi.Mode = GPIO_MODE_INPUT; gi.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(MDIO_PORT,&gi);
}

static void mdc_pulse(void){
  HAL_GPIO_WritePin(MDC_PORT,MDC_PIN,GPIO_PIN_RESET); mdio_delay();
  HAL_GPIO_WritePin(MDC_PORT,MDC_PIN,GPIO_PIN_SET); mdio_delay();
}

/* write single bit (on MDIO line) and toggle MDC */
static void mdio_write_bit(int b){
  HAL_GPIO_WritePin(MDIO_PORT,MDIO_PIN, b?GPIO_PIN_SET:GPIO_PIN_RESET);
  HAL_GPIO_WritePin(MDC_PORT,MDC_PIN,GPIO_PIN_RESET); mdio_delay();
  HAL_GPIO_WritePin(MDC_PORT,MDC_PIN,GPIO_PIN_SET); mdio_delay();
}

/* read single bit */
static int mdio_read_bit(void){
  HAL_GPIO_WritePin(MDC_PORT,MDC_PIN,GPIO_PIN_RESET); mdio_delay();
  HAL_GPIO_WritePin(MDC_PORT,MDC_PIN,GPIO_PIN_SET); mdio_delay();
  return (HAL_GPIO_ReadPin(MDIO_PORT,MDIO_PIN)==GPIO_PIN_SET) ? 1 : 0;
}

/* send 32 ones preamble */
static void mdio_send_preamble(void){
  mdio_out();
  HAL_GPIO_WritePin(MDIO_PORT,MDIO_PIN,GPIO_PIN_SET);
  for (int i=0;i<32;i++) mdio_write_bit(1);
}

/* C45 address phase: START(00), OP=00 (address), PHY(5), DEVAD(5), TA(10), ADDR(16) */
static void mdio_c45_address_cycle(uint8_t phy, uint8_t devad, uint16_t regad){
  mdio_send_preamble();
  /* start 00 */
  mdio_write_bit(0); mdio_write_bit(0);
  /* op = 00 (address) */
  mdio_write_bit(0); mdio_write_bit(0);
  /* phy */
  for (int i=4;i>=0;i--) mdio_write_bit((phy>>i)&1);
  /* dev */
  for (int i=4;i>=0;i--) mdio_write_bit((devad>>i)&1);
  /* turnaround 10 */
  mdio_write_bit(1); mdio_write_bit(0);
  /* addr 16b */
  for (int i=15;i>=0;i--) mdio_write_bit((regad>>i)&1);
  mdio_in();
}

/* C45 write data cycle */
void MDIO_C45_Write(uint8_t phy, uint8_t devad, uint16_t reg, uint16_t data){
  mdio_c45_address_cycle(phy, devad, reg);
  mdio_send_preamble();
  /* start 00 */
  mdio_write_bit(0); mdio_write_bit(0);
  /* op = 01 (write) */
  mdio_write_bit(0); mdio_write_bit(1);
  for (int i=4;i>=0;i--) mdio_write_bit((phy>>i)&1);
  for (int i=4;i>=0;i--) mdio_write_bit((devad>>i)&1);
  mdio_write_bit(1); mdio_write_bit(0);
  for (int i=15;i>=0;i--) mdio_write_bit((data>>i)&1);
  mdio_in();
}

/* C45 read data cycle */
uint16_t MDIO_C45_Read(uint8_t phy, uint8_t devad, uint16_t reg){
  mdio_c45_address_cycle(phy, devad, reg);
  mdio_send_preamble();
  /* start 00 */
  mdio_write_bit(0); mdio_write_bit(0);
  /* op = 11 (read) */
  mdio_write_bit(1); mdio_write_bit(1);
  for (int i=4;i>=0;i--) mdio_write_bit((phy>>i)&1);
  for (int i=4;i>=0;i--) mdio_write_bit((devad>>i)&1);
  /* turn to input, consume turnaround bit */
  mdio_in();
  (void)mdio_read_bit();
  uint16_t val = 0;
  for (int i=0;i<16;i++) val = (val<<1) | mdio_read_bit();
  return val;
}

/* init: configure MDC pin and leave MDIO as input */
void ETH_MDIO_C45_Init(uint32_t mdc_delay_us){
  if (mdc_delay_us==0) mdc_delay_us = 1;
  mdio_delay_loops = (int)(mdc_delay_us * 10);
  GPIO_InitTypeDef gi={0};
  gi.Pin = MDC_PIN; gi.Mode = GPIO_MODE_OUTPUT_PP; gi.Pull = GPIO_NOPULL; gi.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(MDC_PORT,&gi);
  HAL_GPIO_WritePin(MDC_PORT,MDC_PIN,GPIO_PIN_RESET);
  mdio_in();
}

/* simple scan: read MMD 1 reg 2/3 (PMA ID) for addresses 0..31, return first valid */
int phy_scan_and_get_addr(void){
  for (int a=0;a<32;a++){
    uint16_t id1 = MDIO_C45_Read(a, 1, 0x0002);
    uint16_t id2 = MDIO_C45_Read(a, 1, 0x0003);
    if (id1 != 0 && id1 != 0xFFFF) return a;
  }
  return -1;
}
