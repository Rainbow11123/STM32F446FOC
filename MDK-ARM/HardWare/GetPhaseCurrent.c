#include "GetPhaseCurrent.h"
#include "main.h"
#include "adc.h"
#include <stdio.h>
#include "usart.h"
#include "lowpass_filter.h"
V_Component3 offsett;
V_Component3 ADC_Value;
I_Component3 current_x;  //三相电流
I_Component3 current_x_tmp;  //三相电流中间变量

u8 offsett_flag;  //1代表没校准
u16 calibration_rounds = 1500;  //电压校准样本数 
float gain_a,gain_b,gain_c;  //电压增益
void GetPhaseCurrent_Init(void)
{
	HAL_ADCEx_InjectedStart_IT(&hadc1); //开启注入中断
	offsett.V_Component1 = 0;
	offsett.V_Component2 = 0;
	offsett.V_Component3 = 0;
	 // 查找0电流时候的电压
	 offsett_flag=1;
}
u8 stttr[55];
void SVPWM_3ShuntGetPhaseCurrentValues(void)
{
		u16 temp_ADC_Value[3];
	  temp_ADC_Value[0]=HAL_ADCEx_InjectedGetValue(&hadc1,ADC_INJECTED_RANK_1);  //读取adc的值
		temp_ADC_Value[1]=HAL_ADCEx_InjectedGetValue(&hadc1,ADC_INJECTED_RANK_2);
	  temp_ADC_Value[2]=HAL_ADCEx_InjectedGetValue(&hadc1,ADC_INJECTED_RANK_3);
	  ADC_Value.V_Component1=(temp_ADC_Value[0]*3.30f)/(float)4095;
		ADC_Value.V_Component2=(temp_ADC_Value[1]*3.30f)/(float)4095;
		ADC_Value.V_Component3=(temp_ADC_Value[2]*3.30f)/(float)4095;
	   

	if(offsett_flag==1)  //初始化电压校准功能
	{
		static u16 tem_count=0;
		if(tem_count<=calibration_rounds)  //累加中
		{
			tem_count++;
			offsett.V_Component1 +=ADC_Value.V_Component1;
			offsett.V_Component2 +=ADC_Value.V_Component2;
			offsett.V_Component3 +=ADC_Value.V_Component3;   //暂时只有两路采集
		}
		else    //累加结束开始计算
		{
			offsett.V_Component1 = offsett.V_Component1 / calibration_rounds;
            offsett.V_Component2 = offsett.V_Component2 / calibration_rounds;
			offsett.V_Component3 = offsett.V_Component3 / calibration_rounds;  //暂时只有两路采集
			if(1.60<offsett.V_Component1&&offsett.V_Component1<1.70&&1.60<offsett.V_Component2&&offsett.V_Component2<1.70&&1.60<offsett.V_Component3&&offsett.V_Component3<1.70) //判断数据合理性
			{
				u16 volts_to_amps_ratio;
				offsett_flag=0;
				tem_count=0;
				volts_to_amps_ratio = 1.0f /_shunt_resistor / amp_gain; // 将电压转化为电流
				gain_a = volts_to_amps_ratio*-1;
				gain_b = volts_to_amps_ratio*-1;
				gain_c = volts_to_amps_ratio;
			}
			else
			{
				tem_count=0;//重新开始校验
				offsett.V_Component1 = 0;
                offsett.V_Component2 = 0;
				offsett.V_Component3 = 0;
			}
		}
		
	}
	else //偏置电压获取完成
	{
		current_x_tmp.I_Component1 = (ADC_Value.V_Component1 - offsett.V_Component1)*gain_a;// 安培
		current_x_tmp.I_Component2 = (ADC_Value.V_Component2 - offsett.V_Component2)*gain_b;// 安培
		current_x_tmp.I_Component3 = (ADC_Value.V_Component3 - offsett.V_Component3)*gain_c; 
		//滤波后的值
		current_x.I_Component1=LowPassFilter_Operator(current_x_tmp.I_Component1,&LowPass_current);
		current_x.I_Component2=LowPassFilter_Operator(current_x_tmp.I_Component2,&LowPass_current);
		current_x.I_Component3=LowPassFilter_Operator(current_x_tmp.I_Component3,&LowPass_current);
		
		
	}
	  
}
