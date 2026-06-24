#include "svpwm.h"
#include "main.h"
#include "stm32f4xx_hal_uart.h"
#include "usart.h"
#include <stdio.h>

/* ==========================================================================
 * 全局变量
 * ========================================================================== */
uint8_t bSector;        /* 当前扇区号（1~6） */
uint8_t str[50];        /* 调试串口发送缓冲区 */

/* ==========================================================================
 * 限幅宏
 * ========================================================================== */
#define _constrain(amt, low, high)  ((amt) < (low) ? (low) : ((amt) > (high) ? (high) : (amt)))

/* ==========================================================================
 * 查找三个数中的最大值
 * ========================================================================== */
int findMax(int num1, int num2, int num3)
{
    int max = num1;
    if (num2 > max) max = num2;
    if (num3 > max) max = num3;
    return max;
}

/* ==========================================================================
 * SVPWM占空比计算
 * @param Stat_Volt_Input  静止坐标系电压矢量（V_alpha, V_beta）
 * @note  输入为Ipark变换后的V_alpha/V_beta，输出为三相比较值
 * ========================================================================== */
void SVPWM_3ShuntCalcDutyCycles(V_Component2 Stat_Volt_Input)
{
    float U1, U2, U3;
    float wUAlpha, wUBeta;
    float Ts = 2.0f * PWM_PERIOD;   /* SVPWM周期（计数值） */
    float KK;                       /* 增益系数 */
    float Ta, Tb, Tc;
    float T1, T2, T3, T4, T5, T6, T7;

    /* 1. 计算U1/U2/U3（用于扇区判断） */
    wUAlpha = Stat_Volt_Input.V_Component1 * SQRT_3;
    wUBeta  = -Stat_Volt_Input.V_Component2;

    U1 = wUBeta;
    U2 = (wUAlpha - wUBeta) * 0.5f;
    U3 = -(wUAlpha + wUBeta) * 0.5f;

    /* 2. 扇区判断 */
    if (U3 > 0.0f)
    {
        if (U2 > 0.0f)
        {
            bSector = SECTOR_5;
        }
        else
        {
            if (U1 <= 0.0f)
                bSector = SECTOR_4;
            else
                bSector = SECTOR_3;
        }
    }
    else
    {
        if (U2 <= 0.0f)
        {
            bSector = SECTOR_2;
        }
        else
        {
            if (U1 <= 0.0f)
                bSector = SECTOR_6;
            else
                bSector = SECTOR_1;
        }
    }

    /* 3. 增益系数 */
    KK = (SQRT_3 * Ts) / voltage_power_supply;

    /* 4. 根据扇区计算矢量作用时间 */
    switch (bSector)
    {
        case SECTOR_1:
            T4 = KK * U2;
            T6 = KK * U1;
            if ((T4 + T6) > Ts)   /* 过调制处理 */
            {
                T4 = (T4 * Ts) / (T4 + T6);
                T6 = (T6 * Ts) / (T4 + T6);
            }
            T7 = (Ts - T6 - T4) * 0.5f;
            Ta = T4 + T6 + T7;
            Tb = T6 + T7;
            Tc = T7;
            break;

        case SECTOR_2:
            T2 = -KK * U2;
            T6 = -KK * U3;
            if ((T2 + T6) > Ts)
            {
                T2 = (T2 * Ts) / (T2 + T6);
                T6 = (T6 * Ts) / (T2 + T6);
            }
            T7 = (Ts - T2 - T6) * 0.5f;
            Ta = T6 + T7;
            Tb = T2 + T6 + T7;
            Tc = T7;
            break;

        case SECTOR_3:
            T2 = KK * U1;
            T3 = KK * U3;
            if ((T2 + T3) > Ts)
            {
                T2 = (T2 * Ts) / (T2 + T3);
                T3 = (T3 * Ts) / (T2 + T3);
            }
            T7 = (Ts - T2 - T3) * 0.5f;
            Ta = T7;
            Tb = T2 + T3 + T7;
            Tc = T3 + T7;
            break;

        case SECTOR_4:
            T1 = -KK * U1;
            T3 = -KK * U2;
            if ((T1 + T3) > Ts)
            {
                T1 = (T1 * Ts) / (T1 + T3);
                T3 = (T3 * Ts) / (T1 + T3);
            }
            T7 = (Ts - T1 - T3) * 0.5f;
            Ta = T7;
            Tb = T3 + T7;
            Tc = T1 + T3 + T7;
            break;

        case SECTOR_5:
            T1 = KK * U3;
            T5 = KK * U2;
            if ((T1 + T5) > Ts)
            {
                T1 = (T1 * Ts) / (T1 + T5);
                T5 = (T5 * Ts) / (T1 + T5);
            }
            T7 = (Ts - T1 - T5) * 0.5f;
            Ta = T5 + T7;
            Tb = T7;
            Tc = T1 + T5 + T7;
            break;

        case SECTOR_6:
            T4 = -KK * U3;
            T5 = -KK * U1;
            if ((T4 + T5) > Ts)
            {
                T4 = (T4 * Ts) / (T4 + T5);
                T5 = (T5 * Ts) / (T4 + T5);
            }
            T7 = (Ts - T4 - T5) * 0.5f;
            Ta = T4 + T5 + T7;
            Tb = T7;
            Tc = T5 + T7;
            break;

        default:
            break;
    }

    /* 5. 四舍五入并限幅 */
    Ta = roundf(Ta * 0.5f);
    Tb = roundf(Tb * 0.5f);
    Tc = roundf(Tc * 0.5f);

    Ta = _constrain(Ta, 0.0f, PWM_PERIOD - 100);
    Tb = _constrain(Tb, 0.0f, PWM_PERIOD - 100);
    Tc = _constrain(Tc, 0.0f, PWM_PERIOD - 100);

    /* 调试串口输出（可选） */
    // sprintf((char*)str, ":%.0f,%.0f,%.0f\r\n", Ta, Tb, Tc);
    // HAL_UART_Transmit_DMA(&huart1, str, sizeof(str));

    /* 6. 写入PWM比较寄存器（高电平有效，输出占空比 = 1 - Ta/Ts） */
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, (uint32_t)(PWM_PERIOD - Ta));
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, (uint32_t)(PWM_PERIOD - Tb));
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, (uint32_t)(PWM_PERIOD - Tc));

    /* 可选：CH4输出最大占空比用于触发ADC采样 */
    // int T1_CH4 = findMax((uint32_t)Ta, (uint32_t)Tb, (uint32_t)Tc);
    // __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, 4800);
}