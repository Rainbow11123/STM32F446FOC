#ifndef DRIVER_H
#define DRIVER_H

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"
#include <stdint.h>

/* 全局变量声明 --------------------------------------------------------------*/
extern uint16_t period;

/* 函数声明 ------------------------------------------------------------------*/

/* 电压输出 */
void SPWMsetPhaseVoltage(V_Component2 Ipark_Input, float angle_el);
void SVPWMsetPhaseVoltage(V_Component2 Ipark_Input, float angle_el);

/* 开环控制 */
void velocityopenloop(float target_velocity, V_Component2 Ipark_Input);

/* 闭环控制 */
void torquecloseloop(V_Component2 Ipark_Input, float angle_filter);
void velocitycloseloop(float angle_filter);
void velocitycloseloop2(float angle_filter);
void anglecloseloop1(float angle_close, float angle_filter);
void anglecloseloop2(float angle_filter);

/* 速度计算 */
float velocity_solve(float angle, float Time_velo);
float velocity_solve1(float angle, float Time_velo);

/* PID计算 */
void PID_velocity_closeSet(void);
void PID_current_closeSet(void);
void PID_anglecloseloopSet(void);

/* 初始化与校准 */
void motor_init(void);
void DFOC_alignSensor(void);
void calibrateOffsets(void);

/* 工具函数 */
float electricalAngle(float shaft_angle, uint8_t pole_pairs);
float LowPassFilter_Operator1(float x, float time);

/* 宏定义 --------------------------------------------------------------------*/

/* 速度滑动滤波窗口大小 */
#define SPEED_BUFFER_SIZE   200   /* 速度环速度滑动滤波窗口 */
#define SPEED_BUFFER_SIZE1  1000  /* 速度平滑滤波窗口 */

/* 控制状态机状态 */
#define CURRENTINIT  0  /* 初始状态：运放偏置电压校准 */
#define ENCODERINIT  1  /* 编码器角度校准 */
#define HUAN         2  /* 闭环控制运行状态 */

#endif