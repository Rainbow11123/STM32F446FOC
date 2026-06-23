/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "dma.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "RGB.h"
#include "driver.h"
#include "foc.h"
#include <stdio.h>
#include "AS5047P.h"
#include "GetPhaseCurrent.h"
#include "data.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
     void task_choice();
	float Velocity=4;
	float jiaodu1=0;
	float angle_online=0.f;
	float angle_filter=0.f;
	V_Component2 torque_set;
	static u8 Vtimejianche_200us = 0,Vtimejiaozheng_200us=0,Atimejiaozheng_200us=0;
	u32 nummmmm=0;
    u8 control_states=0;
	u8 sttr[30];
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
  MX_DMA_Init();
  MX_TIM5_Init();
  MX_ADC1_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_USART1_UART_Init();
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */
  	u8 s_buf[]="hello world\r\n";
	//HAL_ADC_Start_DMA(&hadc1,(uint32_t*)temp_ADC_Value, 2);
	torque_set.V_Component1=3.75;  //力矩初始化
	torque_set.V_Component2=0;
	float angle;
	motor_init();
	RGB_control(1, GREEN ,0.05);
	//HAL_UART_Transmit_DMA(&huart1, s_buf,sizeof(s_buf));
	
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
while (1)
{
    sprintf(sttr,":%.4f,%.4f\r\n",current_x.I_Component1,ADC_Value.V_Component1);
    HAL_UART_Transmit_DMA(&huart1,sttr,sizeof(sttr));
    task_choice();
	HAL_Delay(1);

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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 180;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
  //任务分配函数//不负责特定功能函数中的标志的改变//封闭性
void task_choice()
{
	switch(control_states)
	{
		case CURRENTINIT:
			if(offsett_flag==0)  
				control_states=1;	//下个状态
            break;
        case ENCODERINIT:
			DFOC_alignSensor();
			if(DFOC_alignSensor_flag==1)  //下个状态
			   control_states=2;
			break;
        case HUAN:
            break;

	}
		
}

float a99=0;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim == (&htim2))
    {
			//速度检测周期1ms
			 if(Vtimejianche_200us !=0)  //平均速度检测时间周期到。
			{				
				//这个周期只是检测使用ENC或者
				Vtimejianche_200us--;	  //STO时，使用HALL不在这里计算。
			}									  //而是在TIMER2计数器中断里计算SPEED.
			else
			{			
				Vtimejianche_200us = SPEED_SAMPLING_TIME;
				hRot_Speed=velocity_solve(angle_filter,Ts_velocity); //速度监测周期
				Rot_Speed=velocity_solve1(angle_filter,Ts_velocity);  //大样本平均速度
			}

			//速度环矫正周期4ms
			 if (Vtimejiaozheng_200us != 0 )   // 对速度或扭距的修正周期到。
			{
				Vtimejiaozheng_200us --;
			}
			else
			{ 
				
				Vtimejiaozheng_200us = PID_SPEED_SAMPLING_TIME;    // 每4ms一次    
				PID_velocity_closeSet();   //系统每PID_SPEED_SAMPLING_TIME时间修正一次速度或者扭矩值。   
			}
			//位置环环矫正周期20ms
			 if (Atimejiaozheng_200us != 0 )   // 对速度或扭距的修正周期到。
			{
				Atimejiaozheng_200us --;
			}
			else
			{ 				
				Atimejiaozheng_200us = PID_ANGLE_SAMPLING_TIME;    // 每16ms一次    
				h_angle=angle_filter;
				PID_anglecloseloopSet();   
			}
    }
}

void HAL_ADCEx_InjectedConvCpltCallback(ADC_HandleTypeDef* hadc)//ADC回调函数
{
	if(hadc == (&hadc1))   
	{
		SVPWM_3ShuntGetPhaseCurrentValues();
		angle_online=AS5047P_GetAngle();
		angle_filter=LowPassFilter_Operator(angle_online,&LowPass_angle);
		if(control_states ==HUAN)//电压校准初始化是否完成
		{
//			velocitycloseloop2(angle_filter);  //速度闭环
//			velocity_close=26.28;  //速度环设定值
			anglecloseloop2(angle_filter);   //位置闭环
            angle_close=2;  //位置环设定值
			

	  }
		nummmmm++;
	}
		
}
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
