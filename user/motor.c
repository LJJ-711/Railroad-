#include "motor.h"  // 包含电机控制头文件，定义引脚宏和函数原型
#include "tim.h"    // 包含定时器头文件，用于PWM调速控制

// 小车前进函数：两个电机均正转
void go(void)
{
    LEFTA_0;LEFTB_1;      // 左电机正转：ZA低电平，ZB高电平
    RIGHTA_0;RIGHTB_1;      // 右电机正转：YA低电平，YB高电平
}

// 小车后退函数：两个电机均反转
void quit(void)
{
    LEFTA_1;LEFTB_0;      // 左电机反转：ZA高电平，ZB低电平
    RIGHTA_1;RIGHTB_0;      // 右电机反转：YA高电平，YB低电平
}

// 小车左转函数：左电机反转，右电机正转
void left(void)
{
    LEFTA_0;LEFTB_1;      // 左电机正转：ZA低电平，ZB高电平
    RIGHTA_1;RIGHTB_0;      // 右电机反转：YA高电平，YB低电平
}

// 小车右转函数：左电机正转，右电机反转
void right(void)
{
    LEFTA_1;LEFTB_0;      // 左电机反转：ZA高电平，ZB低电平
    RIGHTA_0;RIGHTB_1;      // 右电机正转：YA低电平，YB高电平
}

// 小车停止函数：两个电机均制动
void stop(void)
{
    LEFTA_1;LEFTB_1;      // 左电机制动：ZA高电平，ZB高电平
    RIGHTA_1;RIGHTB_1;      // 右电机制动：YA高电平，YB高电平
}
