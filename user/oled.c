#include "oled.h"
#include "font.h"
#include "gpio.h"

typedef struct {
    GPIO_TypeDef* GPIOx;
    uint16_t GPIO_Pin;
} GPIO_Struct;


GPIO_Struct OLED_SCL,OLED_SDA;

//
void oled_write_command(uint8_t command)//OLED写命令
{
    i2c_start();//I2C启动信号
    i2c_send_byte(0x78);//主机在SDA总线上写入通信从机0LED地址0X78
    i2c_wait_ack();//主机等待应答信号

	  i2c_send_byte(0x00);//I2C发送命令寄存器地址（0）
    i2c_wait_ack();//主机等待应答信号
    i2c_send_byte(command);//I2C发送命令
    i2c_wait_ack();//主机等待应答信号
    i2c_stop();//I2C结束信号
}

//
void oled_write_data(uint8_t data)//OLED写数据
{
    i2c_start();
    i2c_send_byte(0x78);
    i2c_wait_ack();

    i2c_send_byte(0x40);
    i2c_wait_ack();
    i2c_send_byte(data);
    i2c_wait_ack();
    i2c_stop();
}

//
void oled_display_on(void)//OLED显示
{
    oled_write_command(0x8D);//显示开启
    oled_write_command(0x14);//开启电荷泵
    oled_write_command(0xAF);
}

//
void oled_display_off(void)//OLED关闭
{
    oled_write_command(0x8D);
    oled_write_command(0x10);
    oled_write_command(0xAE);
}

//x:0-127
//y:0-3
void oled_set_pos(uint8_t x, uint8_t y)//设置OLED显示位置
{
    oled_write_command(0xb0 + y);
    oled_write_command(((x & 0xf0) >> 4) | 0x10);
    oled_write_command((x & 0x0f));
}

//
void oled_clear(void)//OLED清屏
{
    uint8_t i, n;

    for(i = 0; i < 8; i++)
    {
        oled_write_command (0xb0 + i);
        oled_write_command (0x00);
        oled_write_command (0x10);
        for(n = 0; n < 128; n++)
        {
            oled_write_data(0);
        }
    }
}


//
void oled_show_char(uint8_t x, uint8_t y, uint8_t chr)//OLED显示字符
{
    uint8_t  c = 0, i = 0;
    c = chr - ' ';

    if(x > Max_Column - 1)//128-1
    {
        x = 0;
        y = y + 2;
    }

    oled_set_pos(x, y);
    for(i = 0; i < 8; i++)
        oled_write_data(F8X16[c *16 + i ]);

    oled_set_pos(x, y + 1);
    for(i = 0; i < 8; i++)
        oled_write_data(F8X16[c *16 + i + 8]);
}

//
void oled_show_string(uint8_t line, uint8_t *chr)//OLED显示字符串
{
    unsigned char index = 0;
    unsigned char xpos = 0;

    while(chr[index] != 0)
    {
        oled_show_char(xpos, line, chr[index]);

        xpos += 8;

        if(xpos >= 128)
        {
            break;
        }

        index++;
    }
}
void oled_show_CH_char(uint8_t x, uint8_t y, uint8_t chr)//OLED显示中文字符
{
    uint8_t  i = 0;

    if(x > Max_Column - 1)//128-1，x表示列，y表示行或页
    {
        x = 0;
        y = y + 2;
    }

    oled_set_pos(x, y);//设置显示的起始位置（x列，y行）
    for(i = 0; i < 16; i++)
         oled_write_data(Hzk1[chr][i]);//写一个字节

    oled_set_pos(x, y + 1);
    for(i = 0; i < 16; i++)
        oled_write_data(Hzk1[chr][i+16]);
}



void oled_pin_config(void)//OLED引脚配置
{
	 GPIO_InitTypeDef GPIO_InitStruct = {0};
		
		OLED_SCL.GPIOx = GPIOC;			OLED_SCL.GPIO_Pin = GPIO_PIN_14;
		OLED_SDA.GPIOx = GPIOC;			OLED_SCL.GPIO_Pin = GPIO_PIN_15;
		
		
    __HAL_RCC_GPIOC_CLK_ENABLE();

    GPIO_InitStruct.Pin = GPIO_PIN_15 ;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW    ;
    GPIO_InitStruct.Pull = GPIO_PULLUP ;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_14;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW ;
    GPIO_InitStruct.Pull = GPIO_PULLUP ;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_13;
    GPIO_InitStruct.Mode =  GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW ;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOC, & GPIO_InitStruct);
		
//    GPIO_InitTypeDef  GPIO_Init;

//    __HAL_RCC_GPIOC_CLK_ENABLE();
//	  __HAL_RCC_GPIOC_CLK_ENABLE();

//    GPIO_Init.Pin = OLED_SDA_PIN ;
//    GPIO_Init.Mode = GPIO_MODE_OUTPUT_PP;
//    GPIO_Init.Speed = GPIO_SPEED_FREQ_LOW    ;
//    GPIO_Init.Pull = GPIO_PULLUP ;
//    HAL_GPIO_Init(OLED_SDA_PORT, &GPIO_Init);

//    GPIO_Init.Pin = OLED_SCL_PIN;
//    GPIO_Init.Mode = GPIO_MODE_OUTPUT_PP;
//    GPIO_Init.Speed = GPIO_SPEED_FREQ_LOW ;
//    GPIO_Init.Pull = GPIO_PULLUP ;
//    HAL_GPIO_Init(OLED_SCL_PORT, &GPIO_Init);
//	  HAL_GPIO_WritePin(GPIOC,GPIO_PIN_14|GPIO_PIN_15,GPIO_PIN_SET );

//    GPIO_Init.Pin = OLED_PWR_PIN;
//    GPIO_Init.Mode =  GPIO_MODE_OUTPUT_PP;
//    GPIO_Init.Speed = GPIO_SPEED_FREQ_LOW ;
//    GPIO_Init.Pull = GPIO_PULLUP;
//    HAL_GPIO_Init(OLED_PWR_PORT, & GPIO_Init);
}

//
void oled_init(void)//OLED初始化
{
    oled_pin_config();
   	HAL_Delay(10);

//    HAL_GPIO_WritePin(GPIOA,GPIO_PIN_5,GPIO_PIN_RESET );
    HAL_Delay(100);
	  
	  oled_write_command(0xAE);

    oled_write_command(0xD5);
    oled_write_command(0x80);

    oled_write_command(0xA8);
    oled_write_command(0x3F);

    oled_write_command(0xD3);
    oled_write_command(0x00);


    oled_write_command(0x40);

    oled_write_command(0x8D);
    oled_write_command(0x14);

    oled_write_command(0x20);
    oled_write_command(0x02);
		
		oled_write_command(0xA1);
		oled_write_command(0xC8);

    oled_write_command(0xDA);
    oled_write_command(0x12);
    oled_write_command(0x81);


    oled_write_command(0xCF);  
    oled_write_command(0xD9);
    oled_write_command(0xF1);
    oled_write_command(0xDB);
    oled_write_command(0x40);
    oled_write_command(0xA4);
		oled_write_command(0xA6);
		
		oled_write_command(0x8D);
		oled_write_command(0x14);

    oled_clear();
    oled_write_command(0xAF);

    HAL_Delay(100);
	  

}
