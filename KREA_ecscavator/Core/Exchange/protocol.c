/*
 * protocol.c
 *
 *  Created on: 21 окт. 2026 г.
 *      Author: epikh
 */


#include "protocol.h"
#include "hc_module.h"
#include "motorDrivers.h"

RX_UART_PACKET RX_PACKET;
TX_UART_PACKET TX_PACKET;

uint8_t SQN_CNT = 0;

uint8_t crc_calc(const uint8_t *data, uint32_t length)
{
    uint8_t crc = 0x00;

    for (uint32_t i = 0; i < length; i++)
    {
        crc ^= data[i];
        for (uint8_t bit = 0; bit < 8; bit++)
        {
            if (crc & 0x80)
            {
                crc = (crc << 1) ^ 0x31; // Полином x8 + x5 + x4 + 1
            }
            else
            {
                crc <<= 1;
            }
        }
    }
    return crc;
}

void parse_protocol(uint8_t *packet, int size)
{
	uint8_t my_crc = 0;
	uint8_t cmd_buffer = 0;
	RX_PACKET.preambula = (packet[0] & 0xFF << 8) | (packet[1] & 0xFF);
	RX_PACKET.LEN 	   = (packet[2] & 0xFF);
	RX_PACKET.SQN	   = (packet[3] & 0xFF);
	RX_PACKET.ADDR	   = (packet[4] & 0xFF);
	RX_PACKET.CMD	   = (packet[5] & 0xFF);
	RX_PACKET.PARAM1   = (packet[6] & 0xFF);
	RX_PACKET.CRC_RX   = (packet[RX_PACKET.LEN+2] & 0xFF);


	uint8_t persent = 0;
	motorDir_e Dir = MOTOR_FORWARD;

	//my_crc = crc_calc(ERR_MSG,RX_PACKET.LEN);

	if (PREAMBULA == RX_PACKET.preambula)
	{
		if(my_crc == RX_PACKET.CRC_RX)
		{
			if (MY_ADDR == RX_PACKET.ADDR)
			{
				switch(RX_PACKET.CMD)
				{
					case (SET_SPEED):
					{
						if (-127  <= RX_PACKET.PARAM1 && 127 >= RX_PACKET.PARAM1)
						{
							setMotorState(LEFT_WHEEL_MOTOR, MOTOR_START);
							setMotorState(RIGHT_WHEEL_MOTOR, MOTOR_START);

							setMotorState(ROTATE_MOTOR, MOTOR_STOP);
							setMotorState(LENGTH_ARROW_MOTOR, MOTOR_STOP);
							setMotorState(HEIGHT_ARROW_MOTOR, MOTOR_STOP);
							setMotorState(LADLE_MOTOR, MOTOR_STOP);


							if (0 < RX_PACKET.PARAM1 )
							{
								Dir = MOTOR_REVERSE;
								persent = (RX_PACKET.PARAM1/127)*100;
							}
							else if (0 > RX_PACKET.PARAM1)
							{
								Dir = MOTOR_FORWARD;
								persent = ((-1*RX_PACKET.PARAM1)/127)*100;

							}
							else if (0 == RX_PACKET.PARAM1)
							{
								Dir = MOTOR_FORWARD;
								persent = 0;

								setMotorState(LEFT_WHEEL_MOTOR, MOTOR_STOP);
								setMotorState(RIGHT_WHEEL_MOTOR, MOTOR_STOP);
							}

							setMotorWork(RX_PACKET.PARAM1,persent,Dir);

							cmd_buffer = 0;
							my_crc = crc_calc(&cmd_buffer,1);
							TX_PACKET.preambula = PREAMBULA;
							TX_PACKET.LEN = 0;
							TX_PACKET.SQN = RX_PACKET.SQN;
							TX_PACKET.ADDR = MY_ADDR;
							TX_PACKET.ACK  = 0x0;
							TX_PACKET.CRC_TX  = my_crc;

						}
						else
						{
							cmd_buffer = 0;
							my_crc = crc_calc(&cmd_buffer,1);
							TX_PACKET.preambula = PREAMBULA;
							TX_PACKET.LEN = 0;
							TX_PACKET.SQN = RX_PACKET.SQN;
							TX_PACKET.ADDR = MY_ADDR;
							TX_PACKET.ACK  = 0x2;
							TX_PACKET.CRC_TX  = my_crc;
						}

						Tx_Packet_HC();
					}break;

					case (SET_TURN):
					{
						if (-127  <= RX_PACKET.PARAM1 && 127 >= RX_PACKET.PARAM1)
						{
							Dir = MOTOR_FORWARD;
							persent = (RX_PACKET.PARAM1/127)*100;

							setMotorState(ROTATE_MOTOR, MOTOR_STOP);
							setMotorState(LENGTH_ARROW_MOTOR, MOTOR_STOP);
							setMotorState(HEIGHT_ARROW_MOTOR, MOTOR_STOP);
							setMotorState(LADLE_MOTOR, MOTOR_STOP);


							if (0 > RX_PACKET.PARAM1 )
							{
								setMotorState(LEFT_WHEEL_MOTOR, MOTOR_START);
								setMotorState(RIGHT_WHEEL_MOTOR, MOTOR_STOP);

							}
							else if (0 < RX_PACKET.PARAM1)
							{
								setMotorState(RIGHT_WHEEL_MOTOR, MOTOR_START);
								setMotorState(LEFT_WHEEL_MOTOR, MOTOR_STOP);
							}

							setMotorWork(RX_PACKET.PARAM1,persent,Dir);

							cmd_buffer = 0;
							my_crc = crc_calc(&cmd_buffer,1);
							TX_PACKET.preambula = PREAMBULA;
							TX_PACKET.LEN = 0;
							TX_PACKET.SQN = RX_PACKET.SQN;
							TX_PACKET.ADDR = MY_ADDR;
							TX_PACKET.ACK  = 0x0;
							TX_PACKET.CRC_TX  = my_crc;

						}
						else
						{
							cmd_buffer = 0;
							my_crc = crc_calc(&cmd_buffer,1);
							TX_PACKET.preambula = PREAMBULA;
							TX_PACKET.LEN = 0;
							TX_PACKET.SQN = RX_PACKET.SQN;
							TX_PACKET.ADDR = MY_ADDR;
							TX_PACKET.ACK  = 0x2;
							TX_PACKET.CRC_TX  = my_crc;
						}

						Tx_Packet_HC();

						}break;

					case (GET_TEL):
					{

						//function_to_INA
						Tx_Packet_HC();
					}break;
					case (BOOM_h):
					{
						if (-127  <= RX_PACKET.PARAM1 && 127 >= RX_PACKET.PARAM1)
						{
							Dir = MOTOR_FORWARD;
							persent = (RX_PACKET.PARAM1/127)*100;

							setMotorState(LEFT_WHEEL_MOTOR, MOTOR_STOP);
							setMotorState(RIGHT_WHEEL_MOTOR, MOTOR_STOP);
							setMotorState(ROTATE_MOTOR, MOTOR_STOP);
							setMotorState(LENGTH_ARROW_MOTOR, MOTOR_STOP);
							setMotorState(LADLE_MOTOR, MOTOR_STOP);

							setMotorState(HEIGHT_ARROW_MOTOR, MOTOR_START);

							if (0 < RX_PACKET.PARAM1 )
							{
								Dir = MOTOR_REVERSE;
								persent = (RX_PACKET.PARAM1/127)*100;
							}
							else if (0 > RX_PACKET.PARAM1)
							{
								Dir = MOTOR_FORWARD;
								persent = ((-1*RX_PACKET.PARAM1)/127)*100;

							}
							else if (0 == RX_PACKET.PARAM1)
							{
								Dir = MOTOR_FORWARD;
								persent = 0;

								setMotorState(HEIGHT_ARROW_MOTOR, MOTOR_STOP);
							}

							setMotorWork(RX_PACKET.PARAM1,persent,Dir);

							cmd_buffer = 0;
							my_crc = crc_calc(&cmd_buffer,1);
							TX_PACKET.preambula = PREAMBULA;
							TX_PACKET.LEN = 0;
							TX_PACKET.SQN = RX_PACKET.SQN;
							TX_PACKET.ADDR = MY_ADDR;
							TX_PACKET.ACK  = 0x0;
							TX_PACKET.CRC_TX  = my_crc;

						}
						else
						{
							cmd_buffer = 0;
							my_crc = crc_calc(&cmd_buffer,1);
							TX_PACKET.preambula = PREAMBULA;
							TX_PACKET.LEN = 0;
							TX_PACKET.SQN = RX_PACKET.SQN;
							TX_PACKET.ADDR = MY_ADDR;
							TX_PACKET.ACK  = 0x2;
							TX_PACKET.CRC_TX  = my_crc;
						}

						Tx_Packet_HC();
					}break;

					case (BOOM_l):
					{
						if (-127  <= RX_PACKET.PARAM1 && 127 >= RX_PACKET.PARAM1)
						{
							Dir = MOTOR_FORWARD;
							persent = (RX_PACKET.PARAM1/127)*100;

							setMotorState(LEFT_WHEEL_MOTOR, MOTOR_STOP);
							setMotorState(RIGHT_WHEEL_MOTOR, MOTOR_STOP);
							setMotorState(ROTATE_MOTOR, MOTOR_STOP);
							setMotorState(HEIGHT_ARROW_MOTOR, MOTOR_STOP);
							setMotorState(LADLE_MOTOR, MOTOR_STOP);

							setMotorState(LENGTH_ARROW_MOTOR, MOTOR_START);

							if (0 < RX_PACKET.PARAM1 )
							{
								Dir = MOTOR_REVERSE;
								persent = (RX_PACKET.PARAM1/127)*100;
							}
							else if (0 > RX_PACKET.PARAM1)
							{
								Dir = MOTOR_FORWARD;
								persent = ((-1*RX_PACKET.PARAM1)/127)*100;

							}
							else if (0 == RX_PACKET.PARAM1)
							{
								Dir = MOTOR_FORWARD;
								persent = 0;

								setMotorState(LENGTH_ARROW_MOTOR, MOTOR_STOP);
							}

							setMotorWork(RX_PACKET.PARAM1,persent,Dir);

							cmd_buffer = RX_PACKET.CMD;
							my_crc = crc_calc(&cmd_buffer,1);
							TX_PACKET.preambula = PREAMBULA;
							TX_PACKET.LEN = 0;
							TX_PACKET.SQN = RX_PACKET.SQN;
							TX_PACKET.ADDR = MY_ADDR;
							TX_PACKET.ACK  = 0x0;
							TX_PACKET.CRC_TX  = my_crc;

						}
						else
						{
							cmd_buffer = 0;
							my_crc = crc_calc(&cmd_buffer,1);
							TX_PACKET.preambula = PREAMBULA;
							TX_PACKET.LEN = 0;
							TX_PACKET.SQN = RX_PACKET.SQN;
							TX_PACKET.ADDR = MY_ADDR;
							TX_PACKET.ACK  = 0x2;
							TX_PACKET.CRC_TX  = my_crc;
						}

						Tx_Packet_HC();
					}break;

					case (BUCKET):
					{
						if (-127  <= RX_PACKET.PARAM1 && 127 >= RX_PACKET.PARAM1)
						{
							Dir = MOTOR_FORWARD;
							persent = (RX_PACKET.PARAM1/127)*100;

							setMotorState(LEFT_WHEEL_MOTOR, MOTOR_STOP);
							setMotorState(RIGHT_WHEEL_MOTOR, MOTOR_STOP);
							setMotorState(ROTATE_MOTOR, MOTOR_STOP);
							setMotorState(HEIGHT_ARROW_MOTOR, MOTOR_STOP);
							setMotorState(LENGTH_ARROW_MOTOR, MOTOR_STOP);

							setMotorState(LADLE_MOTOR, MOTOR_START);

							if (0 < RX_PACKET.PARAM1 )
							{
								Dir = MOTOR_REVERSE;
								persent = (RX_PACKET.PARAM1/127)*100;
							}
							else if (0 > RX_PACKET.PARAM1)
							{
								Dir = MOTOR_FORWARD;
								persent = ((-1*RX_PACKET.PARAM1)/127)*100;

							}
							else if (0 == RX_PACKET.PARAM1)
							{
								Dir = MOTOR_FORWARD;
								persent = 0;

								setMotorState(LADLE_MOTOR, MOTOR_STOP);
							}

							setMotorWork(RX_PACKET.PARAM1,persent,Dir);

							cmd_buffer = 0;
							my_crc = crc_calc(&cmd_buffer,1);
							TX_PACKET.preambula = PREAMBULA;
							TX_PACKET.LEN = 0;
							TX_PACKET.SQN = RX_PACKET.SQN;
							TX_PACKET.ADDR = MY_ADDR;
							TX_PACKET.ACK  = 0x0;
							TX_PACKET.CRC_TX  = my_crc;

						}
						else
						{
							cmd_buffer = 0;
							my_crc = crc_calc(&cmd_buffer,1);
							TX_PACKET.preambula = PREAMBULA;
							TX_PACKET.LEN = 0;
							TX_PACKET.SQN = RX_PACKET.SQN;
							TX_PACKET.ADDR = MY_ADDR;
							TX_PACKET.ACK  = 0x2;
							TX_PACKET.CRC_TX  = my_crc;
						}

						Tx_Packet_HC();
					}break;

					case (STOP):
					{
						setMotorState(LEFT_WHEEL_MOTOR, MOTOR_STOP);
						setMotorState(RIGHT_WHEEL_MOTOR, MOTOR_STOP);
						setMotorState(ROTATE_MOTOR, MOTOR_STOP);
						setMotorState(HEIGHT_ARROW_MOTOR, MOTOR_STOP);
						setMotorState(LENGTH_ARROW_MOTOR, MOTOR_STOP);
						setMotorState(LADLE_MOTOR, MOTOR_STOP);

						setMotorWork(RX_PACKET.PARAM1,0,Dir);

						cmd_buffer = 0;
						my_crc = crc_calc(&cmd_buffer,1);
						TX_PACKET.preambula = PREAMBULA;
						TX_PACKET.LEN = 0;
						TX_PACKET.SQN = RX_PACKET.SQN;
						TX_PACKET.ADDR = MY_ADDR;
						TX_PACKET.ACK  = 0x0;
						TX_PACKET.CRC_TX  = my_crc;


						Tx_Packet_HC();
					}break;

					case (VERSION):
					{

						Tx_Packet_HC();
					}break;


				}
			}
			else
			{
				cmd_buffer = 0;
				my_crc = crc_calc(&cmd_buffer,1);
				TX_PACKET.preambula = PREAMBULA;
				TX_PACKET.LEN = 0;
				TX_PACKET.ADDR = MY_ADDR;
			    TX_PACKET.ACK  = 0x1;
				TX_PACKET.CRC_TX  = my_crc;
						//should check parameters of data

				Tx_Packet_HC();
			}
		}
		else
		{
			SQN_CNT = (SQN_CNT + 1)%256;

			Tx_Packet_HC();
		}
	}
	else
	{
		cmd_buffer = 0;
		my_crc = crc_calc(&cmd_buffer,1);
		TX_PACKET.preambula = PREAMBULA;
		TX_PACKET.LEN = 1;
		TX_PACKET.SQN = SQN_CNT;
		TX_PACKET.ADDR = MY_ADDR;
		TX_PACKET.ACK  = 0x4;
		TX_PACKET.CRC_TX  = my_crc;
		//should check parameters of data

		Tx_Packet_HC();
	}
}

