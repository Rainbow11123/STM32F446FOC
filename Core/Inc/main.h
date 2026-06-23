/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "math.h"
#include "foc.h"
#include "lowpass_filter.h"
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
extern u8 control_states;
#define _constrain(amt,low,high) (amt<low ? low : (amt>high ? high :amt))
#define POLE_PAIR   7   //极对数
#define DIR   1   //编码器方向顺时针
#define HZ_Tim1 (16E+3f)  //电流环频率
#define Ts_Tim1 0.0000625f  //电流环周期
#define Ts_setcurrent 0.0000625f  //电流设置周期
#define SPEED_SAMPLING_TIME  0  //速度检测周期次数-1
#define PID_SPEED_SAMPLING_TIME 1 //速度设置周期-1  高速电机平稳程度似乎与这无关和平均样本有关系.
#define PID_ANGLE_SAMPLING_TIME  29 //位置设置周期-1
#define Ts_velocity 0.0002f  //速度监测周期=定时器溢出时间*速度检测周期次数
#define Ts_setvelocity 0.0004f  //速度设置周期=定时器溢出时间*速度设置周期次数
#define Ts_setangle 0.006f  //位置设置周期=定时器溢出时间*位置设置周期次数

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define REP_RATE 1
#define CKTIM 180000000
#define PWM_PRSC 0
#define PWM_FREQ 16000
#define PWM_PERIOD (CKTIM/(2*PWM_FREQ*(PWM_PRSC+1)))

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
