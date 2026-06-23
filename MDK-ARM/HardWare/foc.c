#include "foc.h"
#include "GetPhaseCurrent.h"
#define _1_SQRT3 0.5773502f
#define _2_SQRT3 1.1547005f
float zero_electric_angle,voltage_power_supply=12.f;
float hRot_current;
float _normalizeAngle(float angle){
  float a = fmodf(angle, 2*M_PI);   //取余运算可以用于归一化，列出特殊值例子算便知
  return a >= 0 ? a : (a + 2*M_PI);
  //三目运算符。格式：condition ? expr1 : expr2
  //其中，condition 是要求值的条件表达式，如果条件成立，则返回 expr1 的值，否则返回 expr2 的值。
  //可以将三目运算符视为 if-else 语句的简化形式。
  //fmod 函数的余数的符号与除数相同。因此，当 angle 的值为负数时，余数的符号将与 _2M_PI 的符号相反。
  //也就是说，如果 angle 的值小于 0 且 _2M_PI 的值为正数，则 fmod(angle, _2M_PI) 的余数将为负数。
  //例如，当 angle 的值为 -M_PI/2，_2M_PI 的值为 2M_PI 时，fmod(angle, _2M_PI) 将返回一个负数。
  //在这种情况下，可以通过将负数的余数加上 _2M_PI 来将角度归一化到 [0, 2M_PI] 的范围内，以确保角度的值始终为正数。
}
//float tmp=0;  //调试
V_Component2 Ipark (V_Component2 Ipark_Input,float angle_el)   //angle_el为id和Ialpha的夹角   iq
{
	// 帕克逆变换
	V_Component2 Ipark_Output;
	
	angle_el = _normalizeAngle(angle_el - zero_electric_angle);
	//Ialpha=id*cosi-iq*shii
  Ipark_Output.V_Component1 = Ipark_Input.V_Component2*cosf(angle_el) -Ipark_Input.V_Component1*sinf(angle_el);
	//tmp=Ipark_Output.V_Component1;
	//Ibeta=iq*cosi+id*shii
  Ipark_Output.V_Component2 =  Ipark_Input.V_Component1*cosf(angle_el)+ Ipark_Input.V_Component2*sinf(angle_el);
	//tmp=Ipark_Output.V_Component2;
	return Ipark_Output;
	
}
V_Component3 Iclerk (V_Component2 Iclerk_Input)
{
  // 克拉克逆变换
	V_Component3 Iclerk_Output;
  Iclerk_Output.V_Component1 = Iclerk_Input.V_Component1 + voltage_power_supply*0.5f;
	//tmp=Iclerk_Output.V_Component1;
  Iclerk_Output.V_Component2 = (SQRT_3*Iclerk_Input.V_Component2-Iclerk_Input.V_Component1)*0.5f + voltage_power_supply*0.5f;
  //tmp=Iclerk_Output.V_Component2;
	Iclerk_Output.V_Component3 = (-Iclerk_Input.V_Component1-SQRT_3*Iclerk_Input.V_Component2)*0.5f + voltage_power_supply*0.5f;
	//tmp=Iclerk_Output.V_Component3;
	return Iclerk_Output;
}
//通过Ia,Ib,Ic计算Iq,Id(目前仅输出Iq)
void cal_Iq_Id(float angle_el)
{
  angle_el = _normalizeAngle(angle_el - zero_electric_angle);  //求电角度
  float I_alpha=current_x.I_Component1;
  //float I_beta = _1_SQRT3 * current_x.I_Component1 + _2_SQRT3 * current_x.I_Component2;
  float I_beta = _1_SQRT3 * (current_x.I_Component2-current_x.I_Component3);

  float ct = cosf(angle_el);
  float st = sinf(angle_el);
  //float I_d = I_alpha * ct + I_beta * st;
  hRot_current = I_beta * ct - I_alpha * st;

}