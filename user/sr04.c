#include "main.h"      // 包含主程序头文件，定义系统参数和外设
#include "sr04.h"      // 包含超声波传感器驱动头文件，定义引脚和函数
#include "stdio.h"     // 包含标准输入输出库，用于格式化字符串
#include "oled.h"      // 包含OLED显示屏驱动头文件，用于显示距离

float dist;            // 定义全局变量存储测量的距离值(单位:cm)
char z[20];            // 定义字符数组，用于格式化距离显示字符串
uint32_t cnt = 0;      // 定义计数器，存储高电平持续时间(单位:us)

// 微秒级延时函数，通过空循环实现精确延时
// 参数time: 延时的微秒数
void delay_us(uint32_t time)
{
    uint16_t i;
    while(time--)      // 循环time次
    {
        i=16;          // 设置内部循环次数，根据系统时钟频率调整
        while(i--);    // 内部空循环，消耗CPU时间
    }
}

// 启动超声波测距功能
void sr04_start(void)
{
    // 等待ECHO引脚为低电平，确保前一次测量完全结束
    while(HAL_GPIO_ReadPin(ECHO_GPIO_Port, ECHO_Pin) == 1);

    // 发送触发脉冲：设置TRIG引脚为高电平
    HAL_GPIO_WritePin(TRIG_GPIO_Port, TRIG_Pin, GPIO_PIN_SET);
    delay_us(10);      // 保持高电平至少10微秒，触发超声波发送
    HAL_GPIO_WritePin(TRIG_GPIO_Port, TRIG_Pin, GPIO_PIN_RESET); // 结束触发脉冲
}

// 显示超声波测距结果到OLED屏幕
void sr04_disp(void)
{
    sr04_start();      // 调用测距启动函数，触发超声波发送

    // 距离计算公式：
    // dist = 声速 * 时间 / 2 (单位:cm)
    // 声速取340m/s = 0.034cm/us，时间为ECHO高电平持续时间cnt(us)
    dist = (340 * cnt) / 10000.0 / 2;  // 计算实际距离

    // 格式化距离字符串，保留两位小数
    sprintf(z, "Dist=%.2f", dist);

    // 在OLED显示屏的第6行显示距离值
    oled_show_string(6, (uint8_t *)z);
}
