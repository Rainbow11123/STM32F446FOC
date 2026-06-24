#ifndef LOWPASS_FILTER_H
#define LOWPASS_FILTER_H

#include "main.h"

typedef struct
{
    float alpha;    /* 滤波系数（0~1），越大滤波效果越强 */
    float y_prev;   /* 上一次输出值 */
} LowPassFilter_para;

extern LowPassFilter_para LowPass_velocity;   /* 速度低通滤波器 */
extern LowPassFilter_para LowPass_angle;      /* 角度低通滤波器 */
extern LowPassFilter_para LowPass_current;    /* 电流低通滤波器 */

/* 低通滤波器运算：y = alpha * y_prev + (1 - alpha) * x */
float LowPassFilter_Operator(float x, LowPassFilter_para *filter);

/* 低通滤波器初始化（设置默认滤波系数） */
void LowPassFilter_Init(void);

#endif