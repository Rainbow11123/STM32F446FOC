#include "svpwm.h"
#include "main.h"
#include "stm32f4xx_hal_uart.h"
#include "usart.h"
#include <stdio.h>
u8 bSector;
u8 str[50];
#define _constrain(amt,low,high) (amt<low ? low : (amt>high ? high :amt))
// 求出最大数
int findMax(int num1, int num2, int num3) {
  int max = num1;

  if (num2 > max) {
    max = num2;
  }

  if (num3 > max) {
    max = num3;
  }

  return max;
}

//传入反park变换后的值
void SVPWM_3ShuntCalcDutyCycles (V_Component2 Stat_Volt_Input)
{
   float U1, U2, U3, wUAlpha, wUBeta,Ts=2*PWM_PERIOD,KK;  //Ts为svpwm周期
   float  Ta, Tb, Tc;
    
   wUAlpha = Stat_Volt_Input.V_Component1 * SQRT_3 ;
   wUBeta = -(Stat_Volt_Input.V_Component2 * 1.f);

   U1 = wUBeta;
   U2 = (wUAlpha - wUBeta)*0.5f;
   U3 = -(wUAlpha + wUBeta)*0.5f;
   
  // Sector calculation from wX, wY, wZ
   if (U3>0)
   {
      if (U2>0)
      {
        bSector = SECTOR_5;
      }
      else // wZ >= 0
        if (U1<=0)
        {
          bSector = SECTOR_4;
        }
        else // wX > 0
        {
          bSector = SECTOR_3;
        }
   }
   else // wY > 0
   {
     if (U2<=0)
     {
       bSector = SECTOR_2;
     }
     else // wZ < 0
       if (U1<=0)
       {  
         bSector = SECTOR_6;
       }
       else // wX > 0
       {
         bSector = SECTOR_1;
       }
    }
  KK=(SQRT_3*Ts)/voltage_power_supply;
		float T1,T2,T3,T4,T5,T6,T7;
  switch(bSector)
  {  
    case SECTOR_1:
			T4=KK*U2;
		  T6=KK*U1;
		  T7=(Ts-T6-T4)*0.5f;
		  if((T4+T6)>Ts) //超出周期处理 （因为Uref值可能超出SQRT_3*Udc/3）
			{
				T4=(T4*Ts)/(T4+T6);
				T6=(T6*Ts)/(T4+T6);
			}
			Ta = T4+T6+T7;
		  Tb = T6+T7;
			Tc = T7;
			break;
    case SECTOR_2:
			T2=(-1.f)*KK*U2;
		  T6=(-1.f)*KK*U3;
		  T7=(Ts-T2-T6)*0.5f;
		  if((T2+T6)>Ts) //超出周期处理
			{
				T2=(T2*Ts)/(T2+T6);
				T6=(T6*Ts)/(T2+T6);
			}
			Ta = T6+T7;
		  Tb = T2+T6+T7;
			Tc = T7;
      break;

    case SECTOR_3:
			T2=KK*U1;
		  T3=KK*U3;
		  T7=(Ts-T2-T3)*0.5f;
		  if((T2+T3)>Ts) //超出周期处理
			{
				T2=(T2*Ts)/(T2+T3);
				T3=(T3*Ts)/(T2+T3);
			}
			Ta = T7;
		  Tb = T2+T3+T7;
			Tc = T3+T7;
		  break;
    
    case SECTOR_4:
			T1=(-1.f)*KK*U1;
		  T3=(-1.f)*KK*U2;
		  T7=(Ts-T1-T3)*0.5f;
		  if((T1+T3)>Ts) //超出周期处理
			{
				T1=(T1*Ts)/(T1+T3);
				T3=(T3*Ts)/(T1+T3);
			}
			Ta = T7;
		  Tb = T3+T7;
			Tc = T1+T3+T7;
      break;  
    
    case SECTOR_5:
			T1=KK*U3;
		  T5=KK*U2;
		  T7=(Ts-T1-T5)*0.5f;
		  if((T1+T5)>Ts) //超出周期处理
			{
				T1=(T1*Ts)/(T1+T5);
				T5=(T5*Ts)/(T1+T5);
			}
			Ta = T5+T7;
		  Tb = T7;
			Tc = T1+T5+T7;
		  break;
                
    case SECTOR_6:
			T4=(-1.f)*KK*U3;
		  T5=(-1.f)*KK*U1;
		  T7=(Ts-T4-T5)*0.5f;
		  if((T4+T5)>Ts) //超出周期处理
			{
				T4=(T4*Ts)/(T4+T5);
				T5=(T5*Ts)/(T4+T5);
			}
			Ta = T4+T5+T7;
		  Tb = T7;
			Tc = T5+T7;
      break;
    default:
		  break;
   }
	Ta=roundf(Ta*0.5f);
	Tb=roundf(Tb*0.5f);
	Tc=roundf(Tc*0.5f);
    Ta=_constrain(Ta,0,PWM_PERIOD-100);  //限制上桥臂占空比最大值
    Tb=_constrain(Tb,0,PWM_PERIOD-100);
    Tc=_constrain(Tc,0,PWM_PERIOD-100);
	//sprintf(str,":%.0f,%.0f,%.0f\r\n",Ta,Tb,Tc);
	//HAL_UART_Transmit_DMA(&huart1,str,sizeof(str));
	 
  /* Load compare registers values */ 
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1,(u32)(PWM_PERIOD-Ta));
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2,(u32)(PWM_PERIOD-Tb));
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3,(u32)(PWM_PERIOD-Tc));
//     int T1_CH4=0;
//	T1_CH4=findMax((u32)Ta, (u32)Tb,(u32)Tc);
//   __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4,4800);

}
