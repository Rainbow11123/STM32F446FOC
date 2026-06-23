#ifndef GETPHASECURRENT_H
#define GETPHASECURRENT_H

#include "foc.h"
void GetPhaseCurrent_Init(void);
void SVPWM_3ShuntGetPhaseCurrentValues(void);
extern V_Component3 ADC_Value;
extern u8 offsett_flag;
extern V_Component3 offsett;
extern I_Component3 current_x;
extern I_Component3 current_x_tmp;  //三相电流中间变量
#define amp_gain 50//运放增益
#define _shunt_resistor 0.005f//采样电阻

#endif