/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    can.c
  * @brief   This file provides code for the configuration
  *          of the CAN instances.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "can.h"
#include "usart.h"
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

extern CAN_HandleTypeDef hcan1;
extern CAN_HandleTypeDef hcan2;

CAN_TxHeaderTypeDef	TxHeader;      //发送
CAN_RxHeaderTypeDef	RxHeader;      //接收

uint8_t	RxData[8];
uint8_t	TxData[8];
/* CAN1 init function */
void MX_CAN1_Init(void)
{

  /* USER CODE BEGIN CAN1_Init 0 */

  /* USER CODE END CAN1_Init 0 */

  /* USER CODE BEGIN CAN1_Init 1 */

  /* USER CODE END CAN1_Init 1 */
  hcan1.Instance = CAN1;
  hcan1.Init.Prescaler = 4;
  hcan1.Init.Mode = CAN_MODE_NORMAL;
  hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan1.Init.TimeSeg1 = CAN_BS1_15TQ;
  hcan1.Init.TimeSeg2 = CAN_BS2_2TQ;
  hcan1.Init.TimeTriggeredMode = DISABLE;
  hcan1.Init.AutoBusOff = DISABLE;
  hcan1.Init.AutoWakeUp = DISABLE;
  hcan1.Init.AutoRetransmission = DISABLE;
  hcan1.Init.ReceiveFifoLocked = DISABLE;
  hcan1.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN1_Init 2 */

  /* USER CODE END CAN1_Init 2 */

}
/* CAN2 init function */
void MX_CAN2_Init(void)
{

  /* USER CODE BEGIN CAN2_Init 0 */

  /* USER CODE END CAN2_Init 0 */

  /* USER CODE BEGIN CAN2_Init 1 */

  /* USER CODE END CAN2_Init 1 */
  hcan2.Instance = CAN2;
  hcan2.Init.Prescaler = 4;
  hcan2.Init.Mode = CAN_MODE_NORMAL;
  hcan2.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan2.Init.TimeSeg1 = CAN_BS1_15TQ;
  hcan2.Init.TimeSeg2 = CAN_BS2_2TQ;
  hcan2.Init.TimeTriggeredMode = DISABLE;
  hcan2.Init.AutoBusOff = DISABLE;
  hcan2.Init.AutoWakeUp = DISABLE;
  hcan2.Init.AutoRetransmission = DISABLE;
  hcan2.Init.ReceiveFifoLocked = DISABLE;
  hcan2.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN2_Init 2 */

  /* USER CODE END CAN2_Init 2 */

}

static uint32_t HAL_RCC_CAN1_CLK_ENABLED=0;

void HAL_CAN_MspInit(CAN_HandleTypeDef* canHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(canHandle->Instance==CAN1)
  {
  /* USER CODE BEGIN CAN1_MspInit 0 */

  /* USER CODE END CAN1_MspInit 0 */
    /* CAN1 clock enable */
    HAL_RCC_CAN1_CLK_ENABLED++;
    if(HAL_RCC_CAN1_CLK_ENABLED==1){
      __HAL_RCC_CAN1_CLK_ENABLE();
    }

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**CAN1 GPIO Configuration
    PB8     ------> CAN1_RX
    PB9     ------> CAN1_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_8;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    __HAL_AFIO_REMAP_CAN1_2();

    /* CAN1 interrupt Init */
    HAL_NVIC_SetPriority(CAN1_RX0_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(CAN1_RX0_IRQn);
  /* USER CODE BEGIN CAN1_MspInit 1 */

  /* USER CODE END CAN1_MspInit 1 */
  }
  else if(canHandle->Instance==CAN2)
  {
  /* USER CODE BEGIN CAN2_MspInit 0 */

  /* USER CODE END CAN2_MspInit 0 */
    /* CAN2 clock enable */
    __HAL_RCC_CAN2_CLK_ENABLE();
    HAL_RCC_CAN1_CLK_ENABLED++;
    if(HAL_RCC_CAN1_CLK_ENABLED==1){
      __HAL_RCC_CAN1_CLK_ENABLE();
    }

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**CAN2 GPIO Configuration
    PB5     ------> CAN2_RX
    PB6     ------> CAN2_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    __HAL_AFIO_REMAP_CAN2_ENABLE();

    /* CAN2 interrupt Init */
    HAL_NVIC_SetPriority(CAN2_RX0_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(CAN2_RX0_IRQn);
  /* USER CODE BEGIN CAN2_MspInit 1 */

  /* USER CODE END CAN2_MspInit 1 */
  }
}

void HAL_CAN_MspDeInit(CAN_HandleTypeDef* canHandle)
{

  if(canHandle->Instance==CAN1)
  {
  /* USER CODE BEGIN CAN1_MspDeInit 0 */

  /* USER CODE END CAN1_MspDeInit 0 */
    /* Peripheral clock disable */
    HAL_RCC_CAN1_CLK_ENABLED--;
    if(HAL_RCC_CAN1_CLK_ENABLED==0){
      __HAL_RCC_CAN1_CLK_DISABLE();
    }

    /**CAN1 GPIO Configuration
    PB8     ------> CAN1_RX
    PB9     ------> CAN1_TX
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_8|GPIO_PIN_9);

    /* CAN1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(CAN1_RX0_IRQn);
  /* USER CODE BEGIN CAN1_MspDeInit 1 */

  /* USER CODE END CAN1_MspDeInit 1 */
  }
  else if(canHandle->Instance==CAN2)
  {
  /* USER CODE BEGIN CAN2_MspDeInit 0 */

  /* USER CODE END CAN2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_CAN2_CLK_DISABLE();
    HAL_RCC_CAN1_CLK_ENABLED--;
    if(HAL_RCC_CAN1_CLK_ENABLED==0){
      __HAL_RCC_CAN1_CLK_DISABLE();
    }

    /**CAN2 GPIO Configuration
    PB5     ------> CAN2_RX
    PB6     ------> CAN2_TX
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_5|GPIO_PIN_6);

    /* CAN2 interrupt Deinit */
    HAL_NVIC_DisableIRQ(CAN2_RX0_IRQn);
  /* USER CODE BEGIN CAN2_MspDeInit 1 */

  /* USER CODE END CAN2_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

void CAN_Filter_Config(void)
{
  CAN_FilterTypeDef filter;
  filter.FilterActivation = ENABLE;
  filter.FilterBank = 0;
  filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
  filter.FilterIdHigh = 0x0000;
  filter.FilterIdLow = 0x0000;
  filter.FilterMaskIdHigh = 0x0000;
  filter.FilterMaskIdLow = 0x0000;
  filter.FilterMode = CAN_FILTERMODE_IDMASK;
  filter.FilterScale = CAN_FILTERSCALE_32BIT;
  filter.SlaveStartFilterBank = 14;

  HAL_CAN_ConfigFilter(&hcan1, &filter);
  HAL_CAN_ConfigFilter(&hcan2, &filter);
	
//	if(HAL_CAN_ConfigFilter(&hcan1, &filter) != HAL_OK)
//  {
//		/* Filter configuration Error */
//    Error_Handler();
//  }
//	if(HAL_CAN_ConfigFilter(&hcan2, &filter) != HAL_OK)
//  {
//		/* Filter configuration Error */
//    Error_Handler();
//  }

  HAL_CAN_Start(&hcan1);
  HAL_CAN_Start(&hcan2);
	
//	if (HAL_CAN_Start(&hcan1) != HAL_OK)
//  {
//    /* Start Error */
//    Error_Handler();
//  }
//	
//	if (HAL_CAN_Start(&hcan2) != HAL_OK)
//  {
//    /* Start Error */
//    Error_Handler();
//  }
	

  HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING);
  HAL_CAN_ActivateNotification(&hcan2, CAN_IT_RX_FIFO0_MSG_PENDING);
	
//		  /*##-4- Activate CAN RX notification #######################################*/
//  if (HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK)
//  {
//    /* Start Error */
//    Error_Handler();
//  }
//		  /*##-4- Activate CAN RX notification #######################################*/
//  if (HAL_CAN_ActivateNotification(&hcan2, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK)
//  {
//    /* Start Error */
//    Error_Handler();
//  }
}

/* 接收回调函数 */

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
  HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, RxData);
	
  char msg[128];
  if (hcan->Instance == CAN1){
    sprintf(msg, "\r\n[CAN1 RX - STD] ID:0x%03X DLC:%d Data:", RxHeader.StdId, RxHeader.DLC);
	}
  else{
    sprintf(msg, "\r\n[CAN2 RX - EXT] ID:0x%08lX DLC:%d Data:", RxHeader.ExtId, RxHeader.DLC);
	}
	UART_SendString(msg);
	for (uint8_t i = 0; i < RxHeader.DLC; i++)
  {
    sprintf(msg, " %02X", RxData[i]);
    UART_SendString(msg);
  }

  UART_SendString("\r\n");
}
#if 1
void CAN1_Test_Send(void)
{
	uint32_t TxMailbox;
	for (uint8_t i = 0; i < 8; i++) TxData[i] = i;

  // CAN1 标准帧发送
  TxHeader.IDE = CAN_ID_STD;   //标准标识符
  TxHeader.StdId = 0x123;
  TxHeader.RTR = CAN_RTR_DATA;	//数据帧
  TxHeader.DLC = 8;
  HAL_CAN_AddTxMessage(&hcan1, &TxHeader, TxData, &TxMailbox);
  UART_SendString("[CAN1 TX-STD] Sent!\r\n");
	
	  // CAN2 扩展帧发送
  TxHeader.IDE = CAN_ID_EXT;
  TxHeader.ExtId = 0x18FF55AA;
  TxHeader.RTR = CAN_RTR_DATA;
  TxHeader.DLC = 8;
  HAL_CAN_AddTxMessage(&hcan2, &TxHeader, TxData, &TxMailbox);
  UART_SendString("[CAN2 TX-EXT] Sent!\r\n");

}
#endif
#if 0
int CAN1_SendStd(uint32_t id, uint8_t *data, uint8_t len){
    CAN_TxHeaderTypeDef txh;
    uint32_t mailbox;
    txh.StdId = id & 0x7FF;
    txh.IDE = CAN_ID_STD;
    txh.RTR = CAN_RTR_DATA;
    txh.DLC = len;
    if (HAL_CAN_AddTxMessage(&hcan1, &txh, data, &mailbox) == HAL_OK) return 0;
    return -1;
}

int CAN2_SendExt(uint32_t extid, uint8_t *data, uint8_t len){
    CAN_TxHeaderTypeDef txh;
    uint32_t mailbox;
    txh.ExtId = extid & 0x1FFFFFFF;
    txh.IDE = CAN_ID_EXT;
    txh.RTR = CAN_RTR_DATA;
    txh.DLC = len;
    if (HAL_CAN_AddTxMessage(&hcan2, &txh, data, &mailbox) == HAL_OK) return 0;
    return -1;
}
#endif
//uint8_t CAN2_Test_Send(uint8_t* msg,uint8_t len)
//{
//	uint8_t i = 0;
//	uint32_t TxMailbox;
//	uint8_t message[8];
//	 // CAN2 扩展帧发送
//  TxHeader.IDE = CAN_ID_EXT;	//扩展标识符
//  TxHeader.ExtId = 0x1800D0D8;
//  TxHeader.RTR = CAN_RTR_DATA;
//  TxHeader.DLC = 8;
//	
//	 for(i=0;i<len;i++)
//  {
//		message[i]=msg[i];
//	}

//	
//  if(HAL_CAN_AddTxMessage(&hcan2, &TxHeader, message, &TxMailbox) != HAL_OK)//
//	{
//		return 1;
//	}
//	while(HAL_CAN_GetTxMailboxesFreeLevel(&hcan2) != 3){}
//		return 0;
//}



/* USER CODE END 1 */
