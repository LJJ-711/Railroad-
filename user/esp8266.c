#include "esp8266.h"  // 引入ESP8266模块操作相关头文件，包含指令定义、函数声明等
#include "gpio.h"     // 引入GPIO控制头文件，用于操作硬件引脚（如LED控制）
#include "stdio.h"    // 引入标准输入输出头文件，用于printf等函数
#include "string.h"   // 引入字符串操作头文件，用于strstr等字符串处理函数

// 外部声明接收相关变量，这些变量在其他文件（如串口中断处理文件）中定义
extern uint8_t uart3RxF1ag;     // 串口3接收完成标志位，接收完一帧数据置1
extern uint8_t uart3RxCounter;  // 串口3接收数据长度计数器
extern uint8_t uart3RxBuff[128];// 串口3接收数据缓冲区，存储接收到的字符

// ESP8266初始化函数，完成配网、MQTT连接、订阅/发布主题等初始化流程
void esp8266two_AT_init(void)
{
    printf("hello!\n\r");  // 串口打印初始化提示信息，用于调试确认程序开始执行
    // HAL_GPIO_TogglePin(GPIOC,GPIO_PIN_13);  // （被注释）翻转LED引脚电平，原功能可能是调试闪烁，暂未启用
    printf("AI\r\n");       // （实际应为AT指令，可能笔误）模拟发送AT指令前的调试输出，实际ESP8266 AT指令需以AT开头
    HAL_Delay(5000);        // 延时5秒，给ESP8266启动或指令响应留时间（此处指令非标准AT，实际需修正）

    printf("AI+RST\r\n");   // （笔误，应为AT+RST）尝试发送ESP8266复位指令，正确指令是AT+RST
    HAL_Delay(2000);        // 延时2秒，等待模块复位完成

    printf("AT+CWMODE=1\r\n");  // 设置ESP8266为Station模式（连接路由器的模式）
    HAL_Delay(2000);            // 延时2秒，等待指令响应

    printf("AT+CWDHCP=1,1\r\n");// 使能Station模式下的DHCP功能，自动获取IP地址
    HAL_Delay(3000);            // 延时3秒，等待指令响应

    // 连接指定WiFi，SSID为"04"，密码为"7758258ljh"
    printf("AT+CWJAP=\"04\",\"7758258ljh\"\r\n");
    HAL_Delay(3000);  // 延时3秒，等待WiFi连接完成（实际连接可能需更长时间，可根据情况调整）

    // MQTT用户配置，配置MQTT客户端参数（设备标识、用户名、密码、签名等），对接OneNET平台
    printf("AT+MQTTUSERCFG=0,1,\"ESP8266-4\",\"g7YYK8D8E4\",\"version=2018-10-31&res=products%%2Fg7YYK8D8E4%%2Fdevices%%2FESP8266-4&et=1756514537&method=md5&sign=fwpR9DMc22zt0nhLS1y%%2FSg%%3D%%3D\",0,0,\"\"\r\n");
    HAL_Delay(5000);  // 延时5秒，等待配置生效
    HAL_Delay(5000);  // 额外延时5秒，确保配置完全响应（可优化为判断响应后再继续）

    // 连接MQTT服务器，服务器地址mqtts.heclouds.com，端口1883，清除会话标志位1
    printf("AT+MQTTCONN=0,\"mqtts.heclouds.com\",1883,1\r\n");
    HAL_Delay(5000);  // 延时5秒，等待连接建立
    HAL_Delay(5000);  // 额外延时5秒，确保连接稳定

    // 订阅主题：接收属性上报回复，QoS等级1
    printf("AT+MQTTSUB=0,\"$sys/g7YYK8D8E4/ESP8266-4/thing/property/post/reply\",1\r\n");
    HAL_Delay(3000);  // 延时3秒，等待订阅完成
    HAL_Delay(5000);  // 额外延时5秒，确保订阅生效

    // 订阅主题：接收属性设置指令，QoS等级1（OneNET平台下发属性修改时会用到）
    printf("AT+MQTTSUB=0,\"$sys/g7YYK8D8E4/ESP8266-4/thing/property/set\",1\r\n");
    HAL_Delay(3000);  // 延时3秒，等待订阅完成
    HAL_Delay(5000);  // 额外延时5秒，确保订阅生效

    // 发布属性上报消息到OneNET平台，主题为属性上报，内容包含设备ID、属性（on_or_off为true）
    printf("AT+MQTTPUB=0,\"$sys/g7YYK8D8E4/ESP8266-4/thing/property/post\",\"{\\\"id\\\":\\\"123\\\"\\,\\\"params\\\":{\\\"on_or_off\\\":{\\\"value\\\":true\\}}}\",0,0\r\n");
    HAL_Delay(5000);  // 延时5秒，等待消息发布完成
}

// WiFi连接反馈与LED控制函数，根据串口接收的OneNET平台数据控制LED状态
void WIFI_Con_BZLED(void)
{
    // 判断串口是否接收完成一帧数据（标志位为1表示接收完成）
    if(uart3RxF1ag == 1)
    {
        // 检查接收缓冲区中是否包含"true"字符串（OneNET平台下发指令含true时）
        if(strstr((const char*)uart3RxBuff,"true"))
        {
            // 控制GPIOC的PIN_13引脚置低电平，假设该引脚接LED，实现LED点亮
            HAL_GPIO_WritePin (GPIOC,GPIO_PIN_13,GPIO_PIN_RESET );	
        }
        // 检查接收缓冲区中是否包含"false"字符串（OneNET平台下发指令含false时）
        if(strstr((const char*)uart3RxBuff,"false"))
        {
            // 控制GPIOC的PIN_13引脚置高电平，实现LED熄灭
            HAL_GPIO_WritePin (GPIOC,GPIO_PIN_13,GPIO_PIN_SET );	
        }

        uart3RxF1ag = 0;          // 清除接收完成标志位，准备接收下一帧数据
        uart3RxCounter = 0;       // 重置接收长度计数器
        memset(uart3RxBuff,0,128); // 清空接收缓冲区，避免数据残留影响下次判断
    }
}