#ifndef LOWPASS_FILTER_H
#define LOWPASS_FILTER_H

#include "main.h"
typedef struct //µÍÍ¨ÂË²¨²ÎÊý
{
  float alpha;
	float y_prev;
} LowPassFilter_para;
extern LowPassFilter_para LowPass_velocity;
extern LowPassFilter_para LowPass_angle;
extern LowPassFilter_para  LowPass_current;
float LowPassFilter_Operator(float x,LowPassFilter_para* LowPassFilter);
void LowPassFilter_Init();


#endif