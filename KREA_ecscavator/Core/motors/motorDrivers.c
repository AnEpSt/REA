/*
 * motorDrivers.c
 *
 *  Created on: Oct 23, 2026
 *      Author: lobst
 */
#include "motorDrivers.h"

motorStruct_t gMotorData[NUMBERS_OF_MOTORS] = {
		{LEFT_WHEEL_MOTOR,      {&htim5, TIM_CHANNEL_1,0},{LEFT_WHEEL_FORWARD_GPIO_Port, LEFT_WHEEL_FORWARD_Pin,GPIO_PIN_RESET},{LEFT_WHEEL_REVERSE_GPIO_Port, LEFT_WHEEL_REVERSE_Pin,GPIO_PIN_RESET}, MOTOR_STOP},
		{RIGHT_WHEEL_MOTOR,     {&htim3, TIM_CHANNEL_1,0},{RIGHT_WHEEL_FORWARD_GPIO_Port, RIGHT_WHEEL_FORWARD_Pin,GPIO_PIN_RESET},{RIGHT_WHEEL_REVERSE_GPIO_Port, RIGHT_WHEEL_REVERSE_Pin,GPIO_PIN_RESET}, MOTOR_STOP},
		{ROTATE_MOTOR,          {&htim4, TIM_CHANNEL_1,0},{ROTATE_FORWARD_GPIO_Port, ROTATE_FORWARD_Pin,GPIO_PIN_RESET},{ROTATE_REVERSE_GPIO_Port, ROTATE_REVERSE_Pin,GPIO_PIN_RESET}, MOTOR_STOP},
		{LENGTH_ARROW_MOTOR,    {&htim2, TIM_CHANNEL_2,0},{ARROW_LENGTH_FORWARD_GPIO_Port, ARROW_LENGTH_FORWARD_Pin,GPIO_PIN_RESET},{ARROW_LENGTH_REVERSE_GPIO_Port, ARROW_LENGTH_REVERSE_Pin,GPIO_PIN_RESET}, MOTOR_STOP},
		{HEIGHT_ARROW_MOTOR,    {&htim2, TIM_CHANNEL_3,0},{ARROW_HEIGHT_FORWARD_GPIO_Port, ARROW_HEIGHT_FORWARD_Pin,GPIO_PIN_RESET},{ARROW_HEIGHT_REVERSE_GPIO_Port, ARROW_HEIGHT_REVERSE_Pin,GPIO_PIN_RESET}, MOTOR_STOP},
		{LADLE_MOTOR,           {&htim9, TIM_CHANNEL_1,0},{IADLE_FORWARD_GPIO_Port, IADLE_FORWARD_Pin,GPIO_PIN_RESET},{IADLE_REVERSE_GPIO_Port, IADLE_REVERSE_Pin,GPIO_PIN_RESET}, MOTOR_STOP}
};

void initMotors(){
	for(uint8_t i = 0; i < NUMBERS_OF_MOTORS; i++){
		HAL_TIM_PWM_Start(gMotorData[i].motorPwm.pwmTim, gMotorData[i].motorPwm.pwmTimChannel);
	}
	return;
}

Ecs_PWM_StatusTypeDef setMotorWork(motorId_e lMotorId, uint8_t lPercent, motorState_e lState){
    Ecs_PWM_StatusTypeDef status = ECS_PWM_OK;
    if(lPercent > 100){
        status = ECS_PWM_ERROR;
        return status;
    }
    uint32_t newPwmPulse = (uint32_t)(PWM_PERIOD * lPercent / 100.0f);
    gMotorData[lMotorId].motorState = lState;
    switch(lState){
        case MOTOR_STOP:
            gMotorData[i].motorPwm.dutyCycle = 0;
            __HAL_TIM_SET_COMPARE(gMotorData[i].motorPwm.pwmTim, gMotorData[i].motorPwm.pwmTimChannel, 0);
            HAL_GPIO_WritePin(gMotorData[lMotorId].motorPin1.MotorGpioPort, gMotorData[lMotorId].motorPin1.MotorGpioPin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(gMotorData[lMotorId].motorPin2.MotorGpioPort, gMotorData[lMotorId].motorPin2.MotorGpioPin, GPIO_PIN_RESET);
            break;
        case MOTOR_FORWARD:
            HAL_GPIO_WritePin(gMotorData[lMotorId].motorPin1.MotorGpioPort, gMotorData[lMotorId].motorPin1.MotorGpioPin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(gMotorData[lMotorId].motorPin2.MotorGpioPort, gMotorData[lMotorId].motorPin2.MotorGpioPin, GPIO_PIN_RESET);
            gMotorData[i].motorPwm.dutyCycle = lPercent;
           __HAL_TIM_SET_COMPARE(gMotorData[i].motorPwm.pwmTim, gMotorData[i].motorPwm.pwmTimChannel, newPwmPulse);
            break;
        case MOTOR_REVERSE:
            HAL_GPIO_WritePin(gMotorData[lMotorId].motorPin1.MotorGpioPort, gMotorData[lMotorId].motorPin1.MotorGpioPin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(gMotorData[lMotorId].motorPin2.MotorGpioPort, gMotorData[lMotorId].motorPin2.MotorGpioPin, GPIO_PIN_SET);
            gMotorData[i].motorPwm.dutyCycle = lPercent;
            __HAL_TIM_SET_COMPARE(gMotorData[i].motorPwm.pwmTim, gMotorData[i].motorPwm.pwmTimChannel, newPwmPulse);
            break;
        default:
            break;
    }
	return status;
}
