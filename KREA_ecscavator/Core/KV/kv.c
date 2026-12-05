/*
 * kv.c
 *
 *  Created on: Dec 5, 2026
 *      Author: lobst
 */
#include "kv.h"
void readKvState(){

    GPIO_PinState kv1 = HAL_GPIO_ReadPin(KV_FIRST_GPIO_Port, KV_FIRST_GPIO_Pin);
    GPIO_PinState kv3 = HAL_GPIO_ReadPin(KV_THIRD_GPIO_Port, KV_THIRD_GPIO_Pin);
    GPIO_PinState kv2 = HAL_GPIO_ReadPin(KV_SECOND_GPIO_Port, KV_SECOND_GPIO_Pin);

    if(kv1 == GPIO_PIN_RESET){
        setMotorWork(LENGTH_ARROW_MOTOR, 0, MOTOR_STOP);
    }
    if(kv2 == GPIO_PIN_RESET){
        setMotorWork(HEIGHT_ARROW_MOTOR, 0, MOTOR_STOP);
    }
    if(kv3 == GPIO_PIN_RESET){
        setMotorWork(LADLE_ARROW_MOTOR, 0, MOTOR_STOP);
    }
}
