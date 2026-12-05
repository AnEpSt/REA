/*
 * lights.c
 *
 *  Created on: Oct 25, 2026
 *      Author: lobst
 */
#include <lights.h>

lights_t gLightsData[2] = {
        {FORWARD_LIGHTS, GPIO_LED_CTL_F_GPIO_Port, GPIO_LED_CTL_F_Pin, LIGHTS_OFF},
        {BACK_LIGHTS, GPIO_LED_CTL_B_GPIO_Port, GPIO_LED_CTL_B_Pin, LIGHTS_OFF}
};
void initLamps(){
    for(uint8_t i = 0; i < 2; i++){
        HAL_GPIO_WritePin(gLightsData[i].lightsPort, gLightsData[i].lightsPin, (GPIO_PinState)LIGHTS_OFF);
    }
    return;
};

void setLights(lights_e lId, lightsState_e lState){
    for(uint8_t i = 0; i < 2; i++){
        if(gLightsData[i].id == lId){
            gLightsData[i].lightsState = lState;
            HAL_GPIO_WritePin(gLightsData[i].lightsPort, gLightsData[i].lightsPin, (GPIO_PinState)gLightsData[i].lightsState);
        }
    }
    return;
};

