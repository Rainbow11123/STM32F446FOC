#include "GetPhaseCurrent.h"
#include "main.h"
#include "adc.h"
#include <stdio.h>
#include "usart.h"
#include "lowpass_filter.h"

/* ==========================================================================
 * 全局变量定义
 * ========================================================================== */
V_Component3 offsett;          /* 运放偏置电压值（V） */
V_Component3 ADC_Value;        /* ADC原始采样值（V） */
I_Component3 current_x;        /* 三相电流值（A），滤波后 */
I_Component3 current_x_tmp;    /* 三相电流值（A），滤波前 */

uint8_t offsett_flag;          /* 偏置校准标志：1-校准中，0-校准完成 */
uint16_t calibration_rounds = 1500;  /* 偏置电压校准采样次数 */

float gain_a, gain_b, gain_c;  /* 电流转换增益（电压→电流） */

/* ==========================================================================
 * 相电流采样初始化
 * ========================================================================== */
void GetPhaseCurrent_Init(void)
{
    HAL_ADCEx_InjectedStart_IT(&hadc1);  /* 启动ADC注入组中断采样 */
    
    offsett.V_Component1 = 0.0f;
    offsett.V_Component2 = 0.0f;
    offsett.V_Component3 = 0.0f;
    
    offsett_flag = 1;  /* 进入偏置校准状态 */
}

/* ==========================================================================
 * 三相电流采样与计算（由ADC中断触发调用）
 * ========================================================================== */
void SVPWM_3ShuntGetPhaseCurrentValues(void)
{
    uint16_t temp_ADC_Value[3];
    
    /* 1. 读取ADC原始值（注入组3个通道） */
    temp_ADC_Value[0] = HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_1);
    temp_ADC_Value[1] = HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_2);
    temp_ADC_Value[2] = HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_3);
    
    /* 2. ADC值转换为电压值（3.3V参考电压，12位分辨率） */
    ADC_Value.V_Component1 = (temp_ADC_Value[0] * 3.30f) / 4095.0f;
    ADC_Value.V_Component2 = (temp_ADC_Value[1] * 3.30f) / 4095.0f;
    ADC_Value.V_Component3 = (temp_ADC_Value[2] * 3.30f) / 4095.0f;
    
    /* 3. 偏置电压校准或电流计算 */
    if (offsett_flag == 1)
    {
        /* ====== 偏置电压校准阶段 ====== */
        static uint16_t tem_count = 0;
        
        if (tem_count <= calibration_rounds)
        {
            /* 累加采样值 */
            tem_count++;
            offsett.V_Component1 += ADC_Value.V_Component1;
            offsett.V_Component2 += ADC_Value.V_Component2;
            offsett.V_Component3 += ADC_Value.V_Component3;
        }
        else
        {
            /* 计算平均偏置电压 */
            offsett.V_Component1 /= calibration_rounds;
            offsett.V_Component2 /= calibration_rounds;
            offsett.V_Component3 /= calibration_rounds;
            
            /* 校验偏置电压是否在合理范围（1.60V ~ 1.70V） */
            if (1.60f < offsett.V_Component1 && offsett.V_Component1 < 1.70f &&
                1.60f < offsett.V_Component2 && offsett.V_Component2 < 1.70f &&
                1.60f < offsett.V_Component3 && offsett.V_Component3 < 1.70f)
            {
                /* 计算电压→电流转换增益 */
                float volts_to_amps_ratio = 1.0f / _shunt_resistor / amp_gain;
                gain_a = -volts_to_amps_ratio;
                gain_b = -volts_to_amps_ratio;
                gain_c =  volts_to_amps_ratio;
                
                offsett_flag = 0;  /* 校准完成 */
                tem_count = 0;
            }
            else
            {
                /* 偏置电压异常，重新校准 */
                tem_count = 0;
                offsett.V_Component1 = 0.0f;
                offsett.V_Component2 = 0.0f;
                offsett.V_Component3 = 0.0f;
            }
        }
    }
    else
    {
        /* ====== 正常运行阶段：计算三相电流 ====== */
        /* 电压差 × 增益 = 电流 */
        current_x_tmp.I_Component1 = (ADC_Value.V_Component1 - offsett.V_Component1) * gain_a;
        current_x_tmp.I_Component2 = (ADC_Value.V_Component2 - offsett.V_Component2) * gain_b;
        current_x_tmp.I_Component3 = (ADC_Value.V_Component3 - offsett.V_Component3) * gain_c;
        
        /* 低通滤波 */
        current_x.I_Component1 = LowPassFilter_Operator(current_x_tmp.I_Component1, &LowPass_current);
        current_x.I_Component2 = LowPassFilter_Operator(current_x_tmp.I_Component2, &LowPass_current);
        current_x.I_Component3 = LowPassFilter_Operator(current_x_tmp.I_Component3, &LowPass_current);
    }
}