/*
 * motorDrivers.c
 *
 *  Created on: Oct 23, 2026
 *      Author: lobst
 */
#include "motorDrivers.h"

motorStruct_t gMotorData[NUMBERS_OF_MOTORS] = {
		{LEFT_WHEEL_MOTOR,   {&htim2, TIM_CHANNEL_1,0,MOTOR_FORWARD}, {&htim2, TIM_CHANNEL_2,0,MOTOR_REVERSE}, MOTOR_STOP,MOTOR_FORWARD},
		{RIGHT_WHEEL_MOTOR,  {&htim3, TIM_CHANNEL_1,0,MOTOR_FORWARD}, {&htim3, TIM_CHANNEL_2,0,MOTOR_REVERSE}, MOTOR_STOP,MOTOR_FORWARD},
		{ROTATE_MOTOR,       {&htim4, TIM_CHANNEL_1,0,MOTOR_FORWARD}, {&htim4, TIM_CHANNEL_2,0,MOTOR_REVERSE}, MOTOR_STOP,MOTOR_FORWARD},
		{LENGTH_ARROW_MOTOR, {&htim5, TIM_CHANNEL_1,0,MOTOR_FORWARD}, {&htim5, TIM_CHANNEL_2,0,MOTOR_REVERSE}, MOTOR_STOP,MOTOR_FORWARD},
		{HEIGHT_ARROW_MOTOR, {&htim9, TIM_CHANNEL_1,0,MOTOR_FORWARD}, {&htim9, TIM_CHANNEL_2,0,MOTOR_REVERSE}, MOTOR_STOP,MOTOR_FORWARD},
		{LADLE_MOTOR,        {&htim10,TIM_CHANNEL_1,0,MOTOR_FORWARD}, {&htim11, TIM_CHANNEL_1,0,MOTOR_REVERSE}, MOTOR_STOP,MOTOR_FORWARD},
};

void initMotors(){
	for(uint8_t i = 0; i < NUMBERS_OF_MOTORS; i++){
		HAL_TIM_PWM_Start(gMotorData[i].motorPinA.pwmTim, gMotorData[i].motorPinA.pwmTimChannel);
		HAL_TIM_PWM_Start(gMotorData[i].motorPinB.pwmTim, gMotorData[i].motorPinB.pwmTimChannel);
	}
	return;
}
Ecs_PWM_StatusTypeDef setMotorState(motorId_e lMotorId, motorState_e lState){
    Ecs_PWM_StatusTypeDef status = ECS_PWM_OK;
	for(uint8_t i = 0; i < NUMBERS_OF_MOTORS; i++){
	    if(gMotorData[i].id == lMotorId){
		    gMotorData[i].motorState = lState;
		    if(gMotorData[i].motorState == MOTOR_STOP){
		        gMotorData[i].motorPinB.dutyCycle = 0;
                __HAL_TIM_SET_COMPARE(gMotorData[i].motorPinB.pwmTim, gMotorData[i].motorPinB.pwmTimChannel, 0);
                gMotorData[i].motorPinA.dutyCycle = 0;
                __HAL_TIM_SET_COMPARE(gMotorData[i].motorPinA.pwmTim, gMotorData[i].motorPinA.pwmTimChannel, 0);
		    }
		}
	}
	return status;
}

Ecs_PWM_StatusTypeDef setMotorWork(motorId_e lMotorId, uint8_t lPercent, motorDir_e lDir){
    Ecs_PWM_StatusTypeDef status = ECS_PWM_OK;
    if(lPercent > 100){
        status = ECS_PWM_ERROR;
        return status;
    }
    uint32_t newPwmPulse = (uint32_t)(PWM_PERIOD * lPercent / 100);
	for(uint8_t i = 0; i < NUMBERS_OF_MOTORS; i++){
		if(gMotorData[i].id == lMotorId){
		    gMotorData[i].motorCurrentDir = lDir;
		    if(lDir == MOTOR_FORWARD){
		        gMotorData[i].motorPinB.dutyCycle = 0;
                __HAL_TIM_SET_COMPARE(gMotorData[i].motorPinB.pwmTim, gMotorData[i].motorPinB.pwmTimChannel, 0);
		        gMotorData[i].motorPinA.dutyCycle = lPercent;
                __HAL_TIM_SET_COMPARE(gMotorData[i].motorPinA.pwmTim, gMotorData[i].motorPinA.pwmTimChannel, newPwmPulse);
		    }else{
		        gMotorData[i].motorPinA.dutyCycle = 0;
                __HAL_TIM_SET_COMPARE(gMotorData[i].motorPinA.pwmTim, gMotorData[i].motorPinA.pwmTimChannel, 0);
		        gMotorData[i].motorPinB.dutyCycle = lPercent;
                __HAL_TIM_SET_COMPARE(gMotorData[i].motorPinB.pwmTim, gMotorData[i].motorPinB.pwmTimChannel, newPwmPulse);
		    }
		}
	}
	return status;
}
