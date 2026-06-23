#ifndef FOC_H
#define FOC_H
#define M_E		2.7182818284590452354
#define M_LOG2E		1.4426950408889634074
#define M_LOG10E	0.43429448190325182765
#define M_LN2		0.69314718055994530942
#define M_LN10		2.30258509299404568402
#define M_PI		3.14159265358979323846
#define M_PI_2		1.57079632679489661923
#define M_PI_4		0.78539816339744830962
#define M_1_PI		0.31830988618379067154
#define M_2_PI		0.63661977236758134308
#define M_2_SQRTPI	1.12837916709551257390
#define M_SQRT2		1.41421356237309504880
#define M_SQRT1_2	0.70710678118654752440
#define SQRT_3		1.732051f
#include "tim.h"
#include "main.h"
extern float zero_electric_angle,voltage_power_supply;
typedef struct 
{
  float I_Component1;
	float I_Component2;
} I_Component2;
typedef struct 
{
  float V_Component1;
  float V_Component2;
} V_Component2;
typedef struct 
{
  float V_Component1;
  float V_Component2;
	float V_Component3;
} V_Component3;
typedef struct 
{
  float I_Component1;
  float I_Component2;
	float I_Component3;
} I_Component3;

//typedef struct     
//{
//  s16 hCos;
//  s16 hSin;
//} Trig_Components;  //存放角度sin和cos函数值的结构体
float _normalizeAngle(float angle);
extern float zero_electric_angle,voltage_power_supply,hRot_current;;
V_Component2 Ipark (V_Component2 Ipark_Input,float angle_el);
V_Component3 Iclerk (V_Component2 Iclerk_Input);
void cal_Iq_Id(float angle_el);
#endif