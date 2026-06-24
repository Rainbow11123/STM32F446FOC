#ifndef FOC_H
#define FOC_H

/* Includes ------------------------------------------------------------------*/
#include "tim.h"
#include "main.h"
#include <stdint.h>

/* ==========================================================================
 * 数学常量定义
 * ========================================================================== */
#define M_E         2.7182818284590452354f
#define M_LOG2E     1.4426950408889634074f
#define M_LOG10E    0.43429448190325182765f
#define M_LN2       0.69314718055994530942f
#define M_LN10      2.30258509299404568402f
#define M_PI        3.14159265358979323846f
#define M_PI_2      1.57079632679489661923f
#define M_PI_4      0.78539816339744830962f
#define M_1_PI      0.31830988618379067154f
#define M_2_PI      0.63661977236758134308f
#define M_2_SQRTPI  1.12837916709551257390f
#define M_SQRT2     1.41421356237309504880f
#define M_SQRT1_2   0.70710678118654752440f
#define SQRT_3      1.732051f

/* ==========================================================================
 * 数据结构定义
 * ========================================================================== */

/* 两相电流/电压分量（αβ坐标系） */
typedef struct
{
    float I_Component1;  /* α轴分量 */
    float I_Component2;  /* β轴分量 */
} I_Component2;

typedef struct
{
    float V_Component1;  /* α轴分量 */
    float V_Component2;  /* β轴分量 */
} V_Component2;

/* 三相电压分量（ABC坐标系） */
typedef struct
{
    float V_Component1;  /* A相电压 */
    float V_Component2;  /* B相电压 */
    float V_Component3;  /* C相电压 */
} V_Component3;

/* 三相电流分量（ABC坐标系） */
typedef struct
{
    float I_Component1;  /* A相电流 */
    float I_Component2;  /* B相电流 */
    float I_Component3;  /* C相电流 */
} I_Component3;

/* ==========================================================================
 * 全局变量声明
 * ========================================================================== */
extern float zero_electric_angle;    /* 零位电角度偏移（rad） */
extern float voltage_power_supply;   /* 电源电压（V） */
extern float hRot_current;           /* 电流环反馈值（Iq） */

/* ==========================================================================
 * 函数声明
 * ========================================================================== */

/* 角度归一化：将任意角度归一化到 [0, 2*PI) */
float _normalizeAngle(float angle);

/* Park变换：旋转坐标系 → 静止坐标系（Id/Iq → I_alpha/I_beta） */
V_Component2 Ipark(V_Component2 Ipark_Input, float angle_el);

/* 逆Clark变换：两相静止坐标系 → 三相电压（I_alpha/I_beta → Ua/Ub/Uc） */
V_Component3 Iclerk(V_Component2 Iclerk_Input);

/* 计算电流环反馈值 Iq（通过三相电流计算） */
void cal_Iq_Id(float angle_el);

#endif