/**
  ******************************************************************************
  * @file    i2c.h
  * @brief   This file contains all the function prototypes for
  *          the i2c.c file
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2022 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __I2C_H__
#define __I2C_H__

#include "stm32f1xx_hal.h"

/* USER CODE BEGIN Private defines */
#define OLED_SCL_PORT GPIOC
#define OLED_SDA_PORT GPIOC
#define OLED_PWR_PORT GPIOC

#define OLED_SCL_PIN GPIO_PIN_14
#define OLED_SDA_PIN GPIO_PIN_15
#define OLED_PWR_PIN GPIO_PIN_5

void sda_mode_input(void);
void sda_mode_output(void);
void sda_output(uint16_t val);
void scl_output(uint16_t val);
uint8_t sda_input(void);
void i2c_start(void);
void i2c_stop(void);
unsigned  char i2c_wait_ack(void );
void i2c_send_ack(void);
void i2c_send_noack(void);
void i2c_send_byte(unsigned  char cSendByte);
unsigned char i2c_receive_byte(void);
/* USER CODE END Private defines */

void MX_I2C1_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __I2C_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
