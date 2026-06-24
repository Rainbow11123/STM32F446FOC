#include "foc.h"
#include "GetPhaseCurrent.h"
#include <math.h>
#include <stdint.h>

#define _1_SQRT3  0.5773502f
#define _2_SQRT3  1.1547005f

/* 全局变量 ------------------------------------------------------------------*/
float zero_electric_angle;          /* 零位电角度偏移 */
float voltage_power_supply = 12.0f; /* 电源电压（V） */
float hRot_current;                 /* 电流环反馈值（Iq） */

/* ==========================================================================
 * 角度归一化：将任意角度归一化到 [0, 2*PI) 区间
 * ========================================================================== */
float _normalizeAngle(float angle)
{
    float a = fmodf(angle, 2.0f * M_PI);
    return (a >= 0.0f) ? a : (a + 2.0f * M_PI);
}

/* ==========================================================================
 * Park变换：静止坐标系 → 旋转坐标系
 *   Input:  Ipark_Input.V_Component1 = Id（给定）
 *           Ipark_Input.V_Component2 = Iq（给定）
 *           angle_el = 电角度
 *   Output: V_Component1 = I_alpha
 *           V_Component2 = I_beta
 * ========================================================================== */
V_Component2 Ipark(V_Component2 Ipark_Input, float angle_el)
{
    V_Component2 Ipark_Output;

    /* 补偿零位偏移 */
    angle_el = _normalizeAngle(angle_el - zero_electric_angle);

    /* Park变换公式：
       I_alpha = Iq*cos(θ) - Id*sin(θ)
       I_beta  = Iq*sin(θ) + Id*cos(θ) */
    Ipark_Output.V_Component1 = Ipark_Input.V_Component2 * cosf(angle_el)
                              - Ipark_Input.V_Component1 * sinf(angle_el);

    Ipark_Output.V_Component2 = Ipark_Input.V_Component1 * cosf(angle_el)
                              + Ipark_Input.V_Component2 * sinf(angle_el);

    return Ipark_Output;
}

/* ==========================================================================
 * 逆Clark变换：两相静止坐标系 → 三相电压
 *   Input:  Iclerk_Input.V_Component1 = I_alpha
 *           Iclerk_Input.V_Component2 = I_beta
 *   Output: V_Component1 = Ua
 *           V_Component2 = Ub
 *           V_Component3 = Uc
 * ========================================================================== */
V_Component3 Iclerk(V_Component2 Iclerk_Input)
{
    V_Component3 Iclerk_Output;

    /* 逆Clark变换公式：
       Ua = I_alpha + Vdc/2
       Ub = (√3*I_beta - I_alpha)/2 + Vdc/2
       Uc = (-I_alpha - √3*I_beta)/2 + Vdc/2 */
    Iclerk_Output.V_Component1 = Iclerk_Input.V_Component1 + voltage_power_supply * 0.5f;

    Iclerk_Output.V_Component2 = (SQRT_3 * Iclerk_Input.V_Component2
                                - Iclerk_Input.V_Component1) * 0.5f
                                + voltage_power_supply * 0.5f;

    Iclerk_Output.V_Component3 = (-Iclerk_Input.V_Component1
                                - SQRT_3 * Iclerk_Input.V_Component2) * 0.5f
                                + voltage_power_supply * 0.5f;

    return Iclerk_Output;
}

/* ==========================================================================
 * 计算电流环反馈值 Iq
 *   通过 Ia、Ib、Ic 计算旋转坐标系下的 Iq 电流
 * ========================================================================== */
void cal_Iq_Id(float angle_el)
{
    /* 补偿零位偏移 */
    angle_el = _normalizeAngle(angle_el - zero_electric_angle);

    /* Clark变换：三相 → 两相静止坐标系 */
    float I_alpha = current_x.I_Component1;
    float I_beta = _1_SQRT3 * (current_x.I_Component2 - current_x.I_Component3);

    /* Park变换：两相静止 → 两相旋转（仅计算Iq） */
    float ct = cosf(angle_el);
    float st = sinf(angle_el);

    hRot_current = I_beta * ct - I_alpha * st;
}