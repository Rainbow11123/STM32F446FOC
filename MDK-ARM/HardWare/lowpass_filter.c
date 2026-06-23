#include "lowpass_filter.h"

LowPassFilter_para	LowPass_velocity;
LowPassFilter_para  LowPass_angle;
LowPassFilter_para  LowPass_current;
void LowPassFilter_Init()
{
  LowPass_velocity.alpha=0.70f;
	LowPass_velocity.y_prev=0.f;
	LowPass_angle.alpha=0.70f;
	LowPass_angle.y_prev=0.f;
	LowPass_current.alpha=0.70f;
	LowPass_current.y_prev=0.f;
}

float LowPassFilter_Operator(float x,LowPassFilter_para* LowPassFilter)
{
    //alpha越大越滞后      
    float y = LowPassFilter->alpha*LowPassFilter->y_prev + (1.0f - LowPassFilter->alpha)*x;
    LowPassFilter->y_prev = y;
    return y;
}

