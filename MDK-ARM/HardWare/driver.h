#ifndef DRIVER_H
#define DRIVER_H

#include "main.h"
#include "tim.h"
extern u16 period;
void SPWMsetPhaseVoltage(V_Component2 Ipark_Input,float angle_el);
void SVPWMsetPhaseVoltage(V_Component2 Ipark_Input,float angle_el); 
void velocityopenloop(float target_velocity,V_Component2 Ipark_Input);
void torquecloseloop(V_Component2 Ipark_Input,float angle_filter);
void anglecloseloop1(float angle_close,float angle_filter);
void anglecloseloop2(float angle_filter);
float velocity_solve(float angle,float Time_velo);
void velocitycloseloop(float angle_filter);
void velocitycloseloop2(float angle_filter);
void motor_init(void);
void PID_velocity_closeSet();
void PID_anglecloseloopSet();
void PID_current_closeSet();
void DFOC_alignSensor();
float electricalAngle(float shaft_angle,u8 pole_pairs);
float LowPassFilter_Operator1(float x,float time);
float velocity_solve1(float angle,float Time_velo);
void calibrateOffsets();
//extern float velocity_close;  //速度环设定值
//extern float angle_close;  //位置环设定值
//extern u8 DFOC_alignSensor_flag; //校准完成标志
//编码器速度计算相关变量
#define SPEED_BUFFER_SIZE   200 // 速度环速度平均参数容量55
#define SPEED_BUFFER_SIZE1   1000   // 速度平均参数容量250
#define CURRENTINIT  0 //初始化运放电压
#define ENCODERINIT  1 //初始化电角度
#define HUAN  2 //控制环

//extern float h_angle, hRot_Speed,Rot_Speed;

#endif