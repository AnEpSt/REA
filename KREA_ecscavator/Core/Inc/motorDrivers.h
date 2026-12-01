/*
 * motorDrivers.h
 *
 *  Created on: Oct 23, 2026
 *      Author: lobst
 */

#ifndef INC_MOTORDRIVERS_H_
#define INC_MOTORDRIVERS_H_
#include "main.h"
#include "tim.h"
#define NUMBERS_OF_MOTORS (6)
#define PWM_PRESCALER (4-1)
#define PWM_PERIOD    (4000-1)
typedef enum{
	LEFT_WHEEL_MOTOR = 0x00,
	RIGHT_WHEEL_MOTOR = 0x01,
	ROTATE_MOTOR = 0x02,
	LENGTH_ARROW_MOTOR = 0x03,
	HEIGHT_ARROW_MOTOR = 0x04,
	LADLE_MOTOR = 0x05
}motorId_e;

typedef enum{
	MOTOR_START = GPIO_PIN_SET,
	MOTOR_STOP 	= GPIO_PIN_RESET
}motorState_e;

typedef enum{
	MOTOR_FORWARD 	= 0xBA,
	MOTOR_REVERSE 	= 0x56
}motorDir_e;

typedef enum{
    ECS_PWM_OK = 0x00,
    ECS_PWM_ERROR
}Ecs_PWM_StatusTypeDef;

typedef struct{
	TIM_HandleTypeDef* 	pwmTim;
	uint32_t			pwmTimChannel;
	uint8_t				dutyCycle;
	const motorDir_e    pwmDir;
}motorPWMChannel_t;

typedef struct{
	const motorId_e 	id;
	motorPWMChannel_t 	motorPinA;
	motorPWMChannel_t 	motorPinB;
	motorState_e 		motorState;
	motorDir_e			motorCurrentDir;
}motorStruct_t;

void initMotors();
Ecs_PWM_StatusTypeDef setMotorState(motorId_e lMotorId, motorState_e lState);
Ecs_PWM_StatusTypeDef setMotorWork(motorId_e lMotorId, uint8_t lPercent, motorDir_e lDir);


extern motorStruct_t gMotorData[];
#endif /* INC_MOTORDRIVERS_H_ */
