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
void task_choice(void);

float Velocity = 4.0f;
float jiaodu1 = 0.0f;
float angle_online = 0.0f;          /* 在线角度值 */
float angle_filter = 0.0f;          /* 滤波后角度值 */
V_Component2 torque_set;            /* 扭矩设定值 */

static uint8_t velocity_check_200us = 0;        /* 速度检测计时变量（200us单位） */
static uint8_t velocity_correction_200us = 0;   /* 速度环调节计时变量（200us单位） */
static uint8_t angle_correction_200us = 0;      /* 位置环调节计时变量（200us单位） */

uint32_t nummmmm = 0;               /* 中断次数计数器 */
uint8_t control_states = 0;         /* 控制状态机状态 */
uint8_t sttr[30];                   /* UART发送缓冲区 */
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
  uint8_t s_buf[] = "hello world\r\n";
  
  torque_set.V_Component1 = 3.75f;  /* 扭矩初始值 */
  torque_set.V_Component2 = 0.0f;
  
  float angle;
  motor_init();                     /* 电机初始化 */
  RGB_control(1, GREEN, 0.05f);     /* RGB指示灯亮绿色 */
  
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* 通过DMA串口发送电流采样值和ADC值 */
    sprintf((char*)sttr, ":%.4f,%.4f\r\n", current_x.I_Component1, ADC_Value.V_Component1);
    HAL_UART_Transmit_DMA(&huart1, sttr, sizeof(sttr));
    
    task_choice();                  /* 执行控制状态机任务 */
    HAL_Delay(1);                   /* 1ms延时 */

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

  /** Configure the main internal regulator output voltage */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
   *  in the RCC_OscInitTypeDef structure.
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

  /** Activate the Over-Drive mode */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                              | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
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
/**
  * @brief  控制状态机任务函数
  * @note   根据control_states状态执行对应的初始化或控制流程
  * @retval None
  */
void task_choice(void)
{
  switch (control_states)
  {
    case CURRENTINIT:
      /* 电流偏移校准完成则进入下一状态 */
      if (offsett_flag == 0)
      {
        control_states = 1;
      }
      break;
      
    case ENCODERINIT:
      /* 编码器角度校准 */
      DFOC_alignSensor();
      if (DFOC_alignSensor_flag == 1)
      {
        control_states = 2;
      }
      break;
      
    case HUAN:
      /* 闭环运行状态，由ADC中断中执行控制算法 */
      break;
      
    default:
      break;
  }
}

float a99 = 0.0f;

/**
  * @brief  TIM2定时器周期中断回调函数
  * @note  1ms周期中断，用于速度检测、速度环和位置环的定时调度
  * @param htim 定时器句柄
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim == (&htim2))
  {
    /* ========== 速度检测任务（每SPEED_SAMPLING_TIME执行一次） ========== */
    if (velocity_check_200us != 0)
    {
      velocity_check_200us--;
    }
    else
    {
      velocity_check_200us = SPEED_SAMPLING_TIME;
      hRot_Speed = velocity_solve(angle_filter, Ts_velocity);   /* 速度计算 */
      Rot_Speed = velocity_solve1(angle_filter, Ts_velocity);   /* 滤波平均速度 */
    }

    /* ========== 速度环调节任务（每PID_SPEED_SAMPLING_TIME执行一次） ========== */
    if (velocity_correction_200us != 0)
    {
      velocity_correction_200us--;
    }
    else
    {
      velocity_correction_200us = PID_SPEED_SAMPLING_TIME;
      PID_velocity_closeSet();   /* 速度闭环PID计算，输出扭矩值 */
    }

    /* ========== 位置环调节任务（每PID_ANGLE_SAMPLING_TIME执行一次） ========== */
    if (angle_correction_200us != 0)
    {
      angle_correction_200us--;
    }
    else
    {
      angle_correction_200us = PID_ANGLE_SAMPLING_TIME;
      h_angle = angle_filter;
      PID_anglecloseloopSet();   /* 位置闭环PID计算 */
    }
  }
}

/**
  * @brief  ADC注入组转换完成回调函数
  * @note  由ADC触发，用于采集相电流和磁编码器角度
  * @param hadc ADC句柄
  * @retval None
  */
void HAL_ADCEx_InjectedConvCpltCallback(ADC_HandleTypeDef *hadc)
{
  if (hadc == (&hadc1))
  {
    /* 获取三相电流采样值 */
    SVPWM_3ShuntGetPhaseCurrentValues();
    
    /* 获取磁编码器角度值 */
    angle_online = AS5047P_GetAngle();
    angle_filter = LowPassFilter_Operator(angle_online, &LowPass_angle);
    
    /* 闭环状态下执行速度环或位置环控制 */
    if (control_states == HUAN)
    {
      /* 速度闭环控制（当前注释，改用位置环） */
      /* velocitycloseloop2(angle_filter); */
      /* velocity_close = 26.28f; */
      
      /* 位置闭环控制 */
      anglecloseloop2(angle_filter);
      angle_close = 2.0f;
    }
    
    nummmmm++;   /* 中断次数计数器加1 */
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