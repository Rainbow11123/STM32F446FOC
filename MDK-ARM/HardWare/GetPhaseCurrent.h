#ifndef GETPHASECURRENT_H
#define GETPHASECURRENT_H

/* Includes ------------------------------------------------------------------*/
#include "foc.h"
#include <stdint.h>

/* 全局变量声明 --------------------------------------------------------------*/
extern V_Component3 ADC_Value;      /* ADC原始采样值（V） */
extern V_Component3 offsett;        /* 运放偏置电压值（V） */
extern I_Component3 current_x;      /* 三相电流值（A），滤波后 */
extern I_Component3 current_x_tmp;  /* 三相电流值（A），滤波前 */
extern uint8_t offsett_flag;        /* 偏置校准标志：1-校准中，0-校准完成 */

/* 硬件参数宏定义 ------------------------------------------------------------*/
#define amp_gain          50.0f     /* 运放放大倍数 */
#define _shunt_resistor   0.005f    /* 采样电阻阻值（Ω） */

/* 函数声明 ----------------------------------------------------------------*/
void GetPhaseCurrent_Init(void);
void SVPWM_3ShuntGetPhaseCurrentValues(void);

#endif