/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#define HW1 HAL_GPIO_ReadPin(hw1_21_GPIO_Port,hw1_21_Pin)
#define HW2 HAL_GPIO_ReadPin(hw2_21_GPIO_Port,hw2_21_Pin)
#define HW3 HAL_GPIO_ReadPin(hw3_21_GPIO_Port,hw3_21_Pin)
#define HW4 HAL_GPIO_ReadPin(hw4_21_GPIO_Port,hw4_21_Pin)//�������ߣ������͵�ƽ
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */



/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */
void lanya(void);
void xunji(void);
void duoji(void);
float adc_get(void);
/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define TRIG_Pin GPIO_PIN_0
#define TRIG_GPIO_Port GPIOA
#define ECHO_Pin GPIO_PIN_1
#define ECHO_GPIO_Port GPIOA
#define ECHO_EXTI_IRQn EXTI1_IRQn
#define KEY1_4_Pin GPIO_PIN_7
#define KEY1_4_GPIO_Port GPIOA
#define KEY1_4_EXTI_IRQn EXTI9_5_IRQn
#define KEY2_4_Pin GPIO_PIN_12
#define KEY2_4_GPIO_Port GPIOA
#define KEY2_4_EXTI_IRQn EXTI15_10_IRQn
#define hw4_4_Pin GPIO_PIN_15
#define hw4_4_GPIO_Port GPIOA
#define hw3_4_Pin GPIO_PIN_3
#define hw3_4_GPIO_Port GPIOB
#define hw2_4_Pin GPIO_PIN_4
#define hw2_4_GPIO_Port GPIOB
#define hw1_4_Pin GPIO_PIN_5
#define hw1_4_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
