#include "lowpass_filter.h"

/* ==========================================================================
 * 低通滤波器参数实例
 * ========================================================================== */
LowPassFilter_para LowPass_velocity;   /* 速度滤波 */
LowPassFilter_para LowPass_angle;      /* 角度滤波 */
LowPassFilter_para LowPass_current;    /* 电流滤波 */

/* ==========================================================================
 * 低通滤波器初始化
 * ========================================================================== */
void LowPassFilter_Init(void)
{
    LowPass_velocity.alpha = 0.70f;
    LowPass_velocity.y_prev = 0.0f;
    
    LowPass_angle.alpha = 0.70f;
    LowPass_angle.y_prev = 0.0f;
    
    LowPass_current.alpha = 0.70f;
    LowPass_current.y_prev = 0.0f;
}

/* ==========================================================================
 * 低通滤波器运算
 * @param x         当前输入值
 * @param filter    滤波器参数结构体指针
 * @retval y        滤波后的输出值
 * @note   y = alpha * y_prev + (1 - alpha) * x
 *        alpha越大，滤波效果越强（响应越慢）
 * ========================================================================== */
float LowPassFilter_Operator(float x, LowPassFilter_para *filter)
{
    float y = filter->alpha * filter->y_prev + (1.0f - filter->alpha) * x;
    filter->y_prev = y;
    return y;
}