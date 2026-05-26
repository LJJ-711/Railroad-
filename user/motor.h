#ifndef MOTOR_H_          // 防止头文件重复包含
#define MOTOR_H_          // 头文件保护宏

#include "main.h"         // 包含主头文件，获取STM32基础定义

// 左电机控制引脚定义（TB6612通道A）
#define LEFTA_1 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_SET);  // 左电机A输入端1置高电平
#define LEFTA_0 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_RESET); // 左电机A输入端1置低电平
#define LEFTB_1 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12,GPIO_PIN_SET);  // 左电机A输入端2置高电平
#define LEFTB_0 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12,GPIO_PIN_RESET); // 左电机A输入端2置低电平

// 右电机控制引脚定义（TB6612通道B）
#define RIGHTA_1 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_SET);   // 右电机B输入端1置高电平
#define RIGHTA_0 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_RESET);  // 右电机B输入端1置低电平
#define RIGHTB_1 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_SET);   // 右电机B输入端2置高电平
#define RIGHTB_0 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_RESET);  // 右电机B输入端2置低电平

// 函数声明
void duoji(void);         // 舵机控制函数（可能用于转向辅助）
void go(void);            // 小车前进控制函数
void quit(void);          // 小车后退控制函数
void left(void);          // 小车左转控制函数
void right(void);         // 小车右转控制函数
void stop(void);          // 小车停止控制函数

#endif                    // 头文件结束

