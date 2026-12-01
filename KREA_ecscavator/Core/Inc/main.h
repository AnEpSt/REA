/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32l1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "motorDrivers.h"
#include "lights.h"
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define PWM_ARROW_LENGTH_FORWARD_Pin GPIO_PIN_0
#define PWM_ARROW_LENGTH_FORWARD_GPIO_Port GPIOA
#define PWM_ARROW_LENGTH_REVERSE_Pin GPIO_PIN_1
#define PWM_ARROW_LENGTH_REVERSE_GPIO_Port GPIOA
#define PWM_LEFT_WHEEL_FORWARD_Pin GPIO_PIN_5
#define PWM_LEFT_WHEEL_FORWARD_GPIO_Port GPIOA
#define PWM_RIGHT_WHEEL_FORWARD_Pin GPIO_PIN_6
#define PWM_RIGHT_WHEEL_FORWARD_GPIO_Port GPIOA
#define BATT_SENS_Pin GPIO_PIN_7
#define BATT_SENS_GPIO_Port GPIOA
#define BATT_CTL_Pin GPIO_PIN_0
#define BATT_CTL_GPIO_Port GPIOB
#define GPIO_LED_CTL_B_Pin GPIO_PIN_1
#define GPIO_LED_CTL_B_GPIO_Port GPIOB
//<<<<<<< Updated upstream
#define GPIO_LED_CTL_F_Pin GPIO_PIN_2
#define GPIO_LED_CTL_F_GPIO_Port GPIOB
#define PWM_LADLE_FORWARD_Pin GPIO_PIN_12
#define PWM_LADLE_FORWARD_GPIO_Port GPIOB
#define PWM_ARROW_HEIGHT_FORWARD_Pin GPIO_PIN_13
#define PWM_ARROW_HEIGHT_FORWARD_GPIO_Port GPIOB
#define PWM_ARROW_HEIGHT_REVERSE_Pin GPIO_PIN_14
#define PWM_ARROW_HEIGHT_REVERSE_GPIO_Port GPIOB
#define PWM_LADLE_REVERSE_Pin GPIO_PIN_15
#define PWM_LADLE_REVERSE_GPIO_Port GPIOB
#define PWM_LEFT_WHEEL_REVERSE_Pin GPIO_PIN_3
#define PWM_LEFT_WHEEL_REVERSE_GPIO_Port GPIOB
#define PWM_RIGHT_WHEEL_REVERSE_Pin GPIO_PIN_5
#define PWM_RIGHT_WHEEL_REVERSE_GPIO_Port GPIOB
#define PWM_ROTATE_FORWARD_Pin GPIO_PIN_6
#define PWM_ROTATE_FORWARD_GPIO_Port GPIOB
#define PWM_ROTATE_REVERSE_Pin GPIO_PIN_7
#define PWM_ROTATE_REVERSE_GPIO_Port GPIOB
//=======
#define GPIO_CTL_LED_F_Pin GPIO_PIN_2
#define GPIO_CTL_LED_F_GPIO_Port GPIOB
#define GPIO_CTL_POW_ESP32_Pin GPIO_PIN_12
#define GPIO_CTL_POW_ESP32_GPIO_Port GPIOB
#define HC_RST_Pin GPIO_PIN_11
#define HC_RST_GPIO_Port GPIOA
#define HC_KEY_Pin GPIO_PIN_12
#define HC_KEY_GPIO_Port GPIOA
//>>>>>>> Stashed changes

/* USER CODE BEGIN Private defines */
#define SAMPLE_PERIOD (10000)
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
