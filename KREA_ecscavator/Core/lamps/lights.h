/*
 * lights.h
 *
 *  Created on: Oct 25, 2026
 *      Author: lobst
 */

#ifndef INC_LIGHTS_H_
#define INC_LIGHTS_H_
#include "main.h"

typedef enum{
    FORWARD_LIGHTS = 0,
    BACK_LIGHTS = 1
}lights_e;

typedef enum{
    LIGHTS_ON = GPIO_PIN_SET,
    LIGHTS_OFF = GPIO_PIN_RESET
}lightsState_e;

typedef struct{
    lights_e      id;
    GPIO_TypeDef* lightsPort;
    uint16_t      lightsPin;
    lightsState_e lightsState;
}lights_t;


void initLamps();
void setLights(lights_e id, lightsState_e state);

#endif /* INC_LIGHTS_H_ */
