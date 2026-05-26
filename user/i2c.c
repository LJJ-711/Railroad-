#include "i2c.h"

#define DELAY_TIME  2  // I2C信号延时时间(约2us)

// 简单延时函数(非精准延时)
void delay1(unsigned int n)
{
    unsigned int i;
    for(i=0;i<n;++i);  // 空循环消耗CPU时间
}

// 配置SDA引脚为输入模式(用于接收数据)
void sda_mode_input(void)
{
    GPIO_InitTypeDef GPIO_Init ={0};
    GPIO_Init.Pin = OLED_SDA_PIN;
    GPIO_Init.Mode = GPIO_MODE_INPUT;  // 设置为输入模式
    GPIO_Init.Pull = GPIO_PULLUP;      // 启用上拉电阻
    HAL_GPIO_Init(OLED_SDA_PORT,&GPIO_Init);
}

// 配置SDA引脚为推挽输出模式(用于发送数据)
void sda_mode_output(void)
{
    GPIO_InitTypeDef GPIO_Init ={0};
    GPIO_Init.Pin = OLED_SDA_PIN;
    GPIO_Init.Mode = GPIO_MODE_OUTPUT_PP;  // 设置为推挽输出
    GPIO_Init.Pull = GPIO_PULLUP;          // 启用上拉电阻
    GPIO_Init.Speed = GPIO_SPEED_FREQ_LOW; // 低速输出
    HAL_GPIO_Init(OLED_SDA_PORT,&GPIO_Init);
}

// 向SDA引脚输出数据(1位)
void sda_output(uint16_t val)
{
    if(val)
        HAL_GPIO_WritePin(OLED_SDA_PORT,OLED_SDA_PIN,GPIO_PIN_SET);  // 输出高电平
    else 
        HAL_GPIO_WritePin(OLED_SDA_PORT,OLED_SDA_PIN,GPIO_PIN_RESET); // 输出低电平
}

// 向SCL引脚输出时钟信号(1位)
void scl_output(uint16_t val)
{
    if(val)
        HAL_GPIO_WritePin(OLED_SCL_PORT,OLED_SCL_PIN,GPIO_PIN_SET);  // 输出高电平
    else 
        HAL_GPIO_WritePin(OLED_SCL_PORT,OLED_SCL_PIN,GPIO_PIN_RESET); // 输出低电平
}

// 读取SDA引脚输入数据(1位)
uint8_t sda_input(void)
{
    return(HAL_GPIO_ReadPin(OLED_SDA_PORT,OLED_SDA_PIN));
}

// 产生I2C起始信号(SDA下降沿+SCL高电平)
void i2c_start(void)
{
    sda_output(1);      // SDA=1
    delay1(DELAY_TIME); // 延时稳定信号
    scl_output(1);      // SCL=1
    delay1(DELAY_TIME); // 延时
    sda_output(0);      // SDA下降沿(起始信号)
    delay1(DELAY_TIME); // 延时
    scl_output(0);      // SCL=0(准备发送数据)
    delay1(DELAY_TIME); // 延时
}

// 产生I2C停止信号(SDA上升沿+SCL高电平)
void i2c_stop(void)
{
    scl_output(0);      // SCL=0 
    delay1(DELAY_TIME); // 延时
    sda_output(0);      // SDA=0
    delay1(DELAY_TIME); // 延时
    scl_output(1);      // SCL=1
    delay1(DELAY_TIME); // 延时
    sda_output(1);      // SDA上升沿(停止信号)
    delay1(DELAY_TIME); // 延时
}

// 等待从机应答信号
unsigned char i2c_wait_ack(void)
{
    unsigned short cErrTime = 5;  // 超时计数器
    sda_mode_input();             // SDA配置为输入模式
    delay1(DELAY_TIME);           // 延时
    scl_output(1);                // SCL=1(从机发送应答)
    delay1(DELAY_TIME);           // 延时
    
    while(sda_input())            // 等待应答信号(低电平)
    {
        cErrTime--;               // 超时计数
        delay1(DELAY_TIME);       // 延时
        if(0 == cErrTime)         // 超时处理
        {
            sda_mode_output();    // 恢复SDA为输出模式
            i2c_stop();           // 发送停止信号
            return ERROR;         // 返回错误
        }
    }
    
    sda_mode_output();            // SDA恢复为输出模式
    scl_output(0);                // SCL=0
    delay1(DELAY_TIME);           // 延时
    return SUCCESS;               // 返回成功
}

// 主机发送应答信号(ACK=0)
void i2c_send_ack(void)
{
    sda_output(0);                // 发送ACK=0
    delay1(DELAY_TIME);           // 延时
    scl_output(1);                // SCL=1(时钟脉冲)
    delay1(DELAY_TIME);           // 延时
    scl_output(0);                // SCL=0
    delay1(DELAY_TIME);           // 延时
}

// 主机发送非应答信号(ACK=1)
void i2c_send_noack(void)
{
    sda_output(1);                // 发送ACK=1
    delay1(DELAY_TIME);           // 延时
    scl_output(1);                // SCL=1(时钟脉冲)
    delay1(DELAY_TIME);           // 延时
    scl_output(0);                // SCL=0
    delay1(DELAY_TIME);           // 延时
}

// 发送1个字节数据(MSB优先)
void i2c_send_byte(unsigned char cSendByte)
{
    unsigned char i = 8;
    while(i--)
    {
        scl_output(0);            // SCL=0(准备发送数据)
        delay1(DELAY_TIME);       // 延时
        
        // 发送最高位(MSB)
        sda_output(cSendByte & 0x80);  // 提取最高位并输出
        delay1(DELAY_TIME);           // 延时
        
        cSendByte <<= 1;              // 数据左移1位
        delay1(DELAY_TIME);           // 延时
        
        scl_output(1);                // SCL=1(时钟脉冲)
        delay1(DELAY_TIME);           // 延时
    }
    
    scl_output(0);                    // SCL=0(完成发送)
    delay1(DELAY_TIME);               // 延时
}

// 接收1个字节数据(MSB优先)
unsigned char i2c_receive_byte(void)
{
    unsigned char i = 8;
    unsigned char cR_Byte = 0;
    sda_mode_input();                 // SDA配置为输入模式
    
    while(i--)
    {
        cR_Byte <<= 1;                // 数据左移1位(准备接收)
        scl_output(0);                // SCL=0(准备接收)
        delay1(DELAY_TIME);           // 延时
        scl_output(1);                // SCL=1(时钟脉冲)
        delay1(DELAY_TIME);           // 延时
        
        // 读取SDA数据并组合
        cR_Byte |= sda_input();
    }
    
    scl_output(0);                    // SCL=0(完成接收)
    delay1(DELAY_TIME);               // 延时
    sda_mode_output();                // SDA恢复为输出模式
    
    return cR_Byte;                   // 返回接收的数据
}