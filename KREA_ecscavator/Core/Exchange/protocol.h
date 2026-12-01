/*
 * protocol.h
 *
 *  Created on: 21 окт. 2026 г.
 *      Author: epikh
 */

#ifndef EXCHANGE_PROTOCOL_H_
#define EXCHANGE_PROTOCOL_H_

#include <stdint.h>

#define MY_ADDR 0x61
#define PREAMBULA 0xAC53

typedef enum
{
	SET_SPEED = 0x1,
	SET_TURN 	   ,
	GET_TEL 	   ,
	BOOM_h		   ,
	BOOM_l	   	   ,
	BUCKET	       ,
	STOP		   ,
	VERSION	  = 0xFF
}CMD;

typedef struct
{
	uint16_t preambula;
	uint8_t  LEN;
	uint8_t  SQN;
	uint8_t	 ADDR;
    uint8_t  CMD;
    int8_t   PARAM1;
	uint8_t  CRC_RX;
}RX_UART_PACKET;

typedef struct
{
	uint16_t preambula;
	uint8_t  LEN;
	uint8_t  SQN;
	uint8_t	 ADDR;
	uint8_t  ACK;
	uint8_t  CRC_TX;
    //array of data should ask from master
}TX_UART_PACKET;


void parse_protocol(uint8_t *packet, int size);
uint8_t crc_calc(const uint8_t *data, uint32_t length);

#endif /* EXCHANGE_PROTOCOL_H_ */
