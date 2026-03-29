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
#include "stm32f0xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LOWER_Pin GPIO_PIN_0
#define LOWER_GPIO_Port GPIOF
#define NTC_TRIACx_Pin GPIO_PIN_0
#define NTC_TRIACx_GPIO_Port GPIOA
#define NTC_MAINx_Pin GPIO_PIN_1
#define NTC_MAINx_GPIO_Port GPIOA
#define W_TX_nc_Pin GPIO_PIN_2
#define W_TX_nc_GPIO_Port GPIOA
#define W_RX_nc_Pin GPIO_PIN_3
#define W_RX_nc_GPIO_Port GPIOA
#define NTC3_nc_Pin GPIO_PIN_4
#define NTC3_nc_GPIO_Port GPIOA
#define POWER_240V_Pin GPIO_PIN_7
#define POWER_240V_GPIO_Port GPIOA
#define BUZZERx_Pin GPIO_PIN_0
#define BUZZERx_GPIO_Port GPIOB
#define SYNC_50Hz_Pin GPIO_PIN_1
#define SYNC_50Hz_GPIO_Port GPIOB
#define SYNC_50Hz_EXTI_IRQn EXTI0_1_IRQn
#define ECN1_Pin GPIO_PIN_8
#define ECN1_GPIO_Port GPIOA
#define ECN1_EXTI_IRQn EXTI4_15_IRQn
#define ECN2_Pin GPIO_PIN_9
#define ECN2_GPIO_Port GPIOA
#define UI_DIO_Pin GPIO_PIN_10
#define UI_DIO_GPIO_Port GPIOA
#define UI_CLK_Pin GPIO_PIN_11
#define UI_CLK_GPIO_Port GPIOA
#define UI_STB_Pin GPIO_PIN_12
#define UI_STB_GPIO_Port GPIOA
#define TOP_MIDDLE_Pin GPIO_PIN_15
#define TOP_MIDDLE_GPIO_Port GPIOA
#define TOP_FRONT_Pin GPIO_PIN_3
#define TOP_FRONT_GPIO_Port GPIOB
#define TOP_BACK_Pin GPIO_PIN_4
#define TOP_BACK_GPIO_Port GPIOB
#define PCB_FAN_Pin GPIO_PIN_5
#define PCB_FAN_GPIO_Port GPIOB
#define LIGHT_Pin GPIO_PIN_6
#define LIGHT_GPIO_Port GPIOB
#define MAIN_FAN_Pin GPIO_PIN_7
#define MAIN_FAN_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
