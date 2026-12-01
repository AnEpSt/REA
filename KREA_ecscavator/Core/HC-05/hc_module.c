/*
 * hc_module.c
 *
 *  Created on: 21 окт. 2026 г.
 *      Author: epikh
 */

#include "hc_module.h"
#include "main.h"

extern UART_HandleTypeDef huart1;
extern void parse_protocol(uint8_t *packet, int size);
extern struct TX_UART_PACKET TX_PACKET;

uint8_t rx_packet[REQ_LEN];

#define SIZE_OF_TX 10

void configure_bl()
{

	huart1.Instance = USART1;
	huart1.Init.BaudRate = 115200;
	huart1.Init.WordLength = UART_WORDLENGTH_8B;
	huart1.Init.StopBits = UART_STOPBITS_1;
	huart1.Init.Parity = UART_PARITY_NONE;
	huart1.Init.Mode = UART_MODE_TX_RX;
	huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart1.Init.OverSampling = UART_OVERSAMPLING_16;
	if (HAL_UART_Init(&huart1) != HAL_OK)
	{
	   Error_Handler();
	}

	HAL_UART_Receive_IT(&huart1, rx_packet, REQ_LEN);
}

void configure_ATCMD(void)
{
	huart1.Instance = USART1;
	huart1.Init.BaudRate = 38400;
	huart1.Init.WordLength = UART_WORDLENGTH_8B;
	huart1.Init.StopBits = UART_STOPBITS_1;
	huart1.Init.Parity = UART_PARITY_NONE;
	huart1.Init.Mode = UART_MODE_TX_RX;
	huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart1.Init.OverSampling = UART_OVERSAMPLING_16;
	if (HAL_UART_Init(&huart1) != HAL_OK)
	{
	   Error_Handler();
	}
}

void ResetHC(void)
{
	HAL_GPIO_WritePin(HC_RST_GPIO_Port,HC_RST_Pin,GPIO_PIN_SET);
	HAL_Delay(1);
	HAL_GPIO_WritePin(HC_RST_GPIO_Port,HC_RST_Pin,GPIO_PIN_RESET);
}
void Change_to_AT(void)
{
	HAL_GPIO_WritePin(HC_KEY_GPIO_Port,HC_KEY_Pin,GPIO_PIN_SET);
	configure_ATCMD();
	ResetHC();
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
    	parse_protocol(rx_packet, REQ_LEN);
    	HAL_UART_Receive_IT(&huart1, rx_packet, REQ_LEN);
    }
}

void Tx_Packet_HC()
{
	HAL_UART_Transmit(&huart1, (uint8_t *)&TX_PACKET, SIZE_OF_TX, 100);
}

