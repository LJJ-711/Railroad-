/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "motor.h"
#include "OLED.h"
#include "dht11.h"
#include "string.h"
#include "stdio.h"
#include "sr04.h"
#include "stdio.h"
#include "string.h"
#include "esp8266.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
DHT11_Data_TypeDef dht11;
uint8_t temp,hum;
uint8_t i;
char zu[20];
uint8_t data,p,state;
float voltage;
uint8_t xunjiflag=0;
uint8_t gensuiflag=0;
uint8_t xunbiflag=0;
uint8_t sgflag=1;

uint8_t flag=0;
uint32_t time;
// uint8_t uart3RxF1ag ;//接收标志位
// uint8_t uart3RxCounter;//接收缓冲变量
// uint8_t uart3RxBuff[128];//接收数据变量
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim==&htim2)
	{
		time++;

			
	}
	if(htim==&htim4)
	{
		if(xunbiflag==1)
		{
//		flag=0;	
		duoji();
		}
	}
	
}



void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{

	if(GPIO_Pin==KEY1_4_Pin)
	{

	}
	
		if(GPIO_Pin==KEY2_4_Pin)
	{

	}
	
	
	
	
	if(GPIO_Pin==ECHO_Pin)//超声波
	{		
		if(HAL_GPIO_ReadPin(ECHO_GPIO_Port,ECHO_Pin)==1)
		{
			__HAL_TIM_SetCounter(&htim2,0);//设置定时器2初始计数值为0，每计数一个数，时间增加1us
			HAL_TIM_Base_Start(&htim2);			//开启定时器计数
		}
		
		else	if(HAL_GPIO_ReadPin(ECHO_GPIO_Port,ECHO_Pin)==0)
		{
			cnt=__HAL_TIM_GetCounter(&htim2);//获取定时器计数值，存进cnt变量中
			HAL_TIM_Base_Stop(&htim2);				//停止定时器计数
		}
	}
}


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
		if(huart==&huart3)		//串口3
		{
			data=p;							//将接收到的数据放至 data变量			
								if(data=='q')
			{
				state=1;			//前进
			}
			else if(data=='s')
			{
				state=0;			//停止
			}
			else if(data=='a')
			{
				state=2;			//开灯
			}
			else if(data=='g')
			{
				state=3;			//关灯
			}
				else if(data=='h')
			{
				state=4;			//后退
			}
			
				else if(data=='l')
			{
				state=5;			//左转
			}
			
				else if(data=='r')
			{
				state=6;			//右转
			}
				else if(data=='x')
			{
				xunjiflag+=1;		//循迹模式
				
			}			
				else if(data=='c')//跟随模式
			{
				gensuiflag+=1;		
				gensuiflag=gensuiflag%2;
			}	
			else if(data=='b')//避障模式
			{
				xunbiflag+=1;
			}	
			else if(data=='z')//全部停止
			{
					stop();
			}	
		}
		HAL_UART_Receive_IT(&huart3,&p,1);//再次开启串口3接收中断
}


int fputc(int ch, FILE *p)			//串口重定向
{
    HAL_UART_Transmit(&huart3, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}


/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
void duoji(void)
{
//HAL_Delay(200);
	if(sgflag==1)
	{
		
		TIM3->CCR1+=25;//0��
	}
	else if(sgflag==0)
	{
		TIM3->CCR1-=25;
	}					
		if(TIM3->CCR1==125)
		{
			sgflag=0;
		}//180
		else if(TIM3->CCR1==25)
		{
			sgflag=1;
		}
}

// 蓝牙控制函数：根据蓝牙接收的状态码控制小车动作和LED灯
void lanya(void)
{
    // 控制小车基本运动
    if(state==1)        // 状态码1：前进
        go();           // 调用前进函数
    else if(state==0)   // 状态码0：停止
        stop();         // 调用停止函数
    else if(state==4)   // 状态码4：后退
        quit();         // 调用后退函数
    else if(state==5)   // 状态码5：右转
        right();        // 调用右转函数
    else if(state==6)   // 状态码6：左转
        left();         // 调用左转函数
    
    // 控制LED灯（可能用于指示工作状态）
    if(state==2)        // 状态码2：关灯
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_RESET); // 熄灭LED
    else if(state==3)   // 状态码3：开灯
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_SET);   // 点亮LED
}
// 循迹控制函数：基于红外传感器检测结果调整小车方向
void xunji(void)
{
    go();                           // 默认前进
    
    // 左传感器检测到黑线（反射光弱，TCRT5000输出高电平）
    if(HAL_GPIO_ReadPin(hw2_4_GPIO_Port,hw2_4_Pin)==1) 
    {
        left();                     // 向左转向调整
        HAL_Delay(100);             // 保持转向100ms（延时时间影响转向灵敏度）
    }
    
    // 右传感器检测到黑线（反射光弱，TCRT5000输出高电平）
    if(HAL_GPIO_ReadPin(hw4_4_GPIO_Port,hw4_4_Pin)==1) 
    {
        right();                    // 向右转向调整
        HAL_Delay(100);             // 保持转向100ms
    }
}

// 获取 ADC 转换后的电压值（单位：伏）
float adc_get(void)
{
    uint32_t value;   // 存储 ADC 原始数值（0~4095）
    float voltage;    // 存储计算后的电压值（单位：伏）

    // 启动 ADC 转换（软件触发）
    HAL_ADC_Start(&hadc1);

    // 获取 ADC 转换的数值（阻塞式等待转换完成）
    value = HAL_ADC_GetValue(&hadc1);

    // 将 ADC 原始值转换为电压值
    // 说明：
    // - ADC 分辨率为 12 位，因此最大值为 4095
    // - 假设参考电压为 3.3V，则电压 = (value / 4096) * 3.3
    //   等价于：voltage = value * 3.3 / 4096;
    voltage = value * 3.3 / 4096;

    // 返回计算得到的电压值
    return voltage;
}

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM3_Init();
  MX_TIM2_Init();
  MX_TIM1_Init();
  MX_TIM4_Init();
  MX_USART3_UART_Init();
  MX_ADC1_Init();
  /* USER CODE BEGIN 2 */
	HAL_TIM_Base_Start_IT(&htim2);
	HAL_TIM_Base_Start_IT(&htim4);
	HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_4);
	HAL_UART_Receive_IT(&huart3,&p,1);//蓝牙串口接收中断 初始化开启  
	HAL_ADC_Start(&hadc1);
	
	DHT11_Init();
	oled_init();
	TIM1->CCR1=500;
	TIM1->CCR4=500;
	
	
	oled_clear();
	oled_show_CH_char(0,0,0);
	oled_show_CH_char(16,0,1);
	oled_show_CH_char(32,0,2);
	oled_show_CH_char(48,0,3);											 
	oled_show_CH_char(64,0,4);
	oled_show_CH_char(80,0,5);
	oled_show_CH_char(96,0,6);
	oled_show_CH_char(102,0,7);


//	esp8266_AT_init();
//	__HAL_UART_ENABLE_IT(&huart3,UART_IT_RXNE);
	
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		 //蓝牙接收
		 lanya();
		
		//温湿度测量显示
		if(flag==0)
		{
//			flag=1;
		if(DHT11_Read_TempAndHumidity(&dht11)==SUCCESS)
		{
			hum=dht11.humidity;
			temp=dht11.temperature;

		}
		}
			sprintf(zu,"T:%d,H:%d",temp,hum);
			oled_show_string(2,(uint8_t*)zu);		
		//电压检测显示
		voltage=adc_get();				// 调用ADC采样函数获取原始ADC值（通常为0-4095）
		sprintf(zu,"V:%.2fv",voltage*5);	// 将ADC值转换为电压值（假设参考电压为5V），格式化输出为"V:XX.XXv"
		oled_show_string(4,(uint8_t *)zu);	// 在OLED显示屏的第4行显示电压值字符串
		
		//超声波距离检测
		sr04_disp();
		sprintf(zu,"Dist=%.2fcm",dist);
		oled_show_string(6,(uint8_t *)zu);				
		if(xunjiflag==1) 			
		{
			flag=1;
			state=1;
			xunji();
		}
		else if(xunjiflag==2)
		{
			flag=0;
			state=0;
			xunjiflag=0;
		}
		
		
		if(gensuiflag==1)
		{
//		if(state==2)HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_RESET);
//		else if(state==3)HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_SET);
			
			if(dist>25)
			{
				state=1;
				go();
			}
			else if(dist<15)
			{
				state=4;
				quit();
			}
			else 
			{
				state=0;
				stop();
			}	
		}
		
//		if(xunbiflag==1)
//		{
//			if(dist>14)
//			{
//				state=1;
//				xunji();
//				duoji();
//			}
//			else state=0;
//			

//					

//		}
//		else if(xunbiflag==2)
//		{
//			state=0;
//			xunbiflag=0;
//		}
		
		
		
			if(xunbiflag==1)
		{
			
			if(dist<14)
			{
				xunjiflag=0;state=0;
			}
			

					

		}
		else if(xunbiflag==2)
		{
			state=0;
			xunbiflag=0;
		}
	
		
		
		
//		WIFI_Con_BZLED();
//		voltage=adc_get();
//		sprintf(zu,"Voltage:%.2fv",voltage*5);
//		oled_show_string(3,(uint8_t *)zu);

//		sr04_disp();
//		
//		if(dist<=10)
//		{
//			quit();
//		}
//		else if(dist>=50)
//			stop();
//		
//		else if(dist>30)
//			go();
		
//		printf("hello");
//		HAL_Delay(1000);
		
		
		
		
//		lanya();
//		xunji();
 //		duoji();


		

		
//		if(HAL_GPIO_ReadPin(hw2_21_GPIO_Port,hw2_21_Pin)==1)
//		{
//			HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_RESET);
//			
//		}
//		else HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_SET);
		
		

		
////		DHT_Read();
////		sprintf(zu,"T:%c",Data[0]);
		
////		sprintf(zu,"S:%c",Data[2]);
//			OLED_ShowString(5,6,"zhang");

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV6;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
