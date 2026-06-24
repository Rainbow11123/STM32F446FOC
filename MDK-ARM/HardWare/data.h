#ifndef DATA_H
#define DATA_H

#include "main.h"
#include <stdint.h>

/* 全局变量声明 --------------------------------------------------------------*/
extern float velocity_close;          /* 速度环设定值（rad/s） */
extern float angle_close;             /* 位置环设定值（rad） */
extern uint8_t DFOC_alignSensor_flag; /* 角度校准完成标志：0-未完成，1-已完成 */
extern float h_angle;                 /* 当前角度值（滤波后） */
extern float hRot_Speed;              /* 霍尔速度值 */
extern float Rot_Speed;               /* 滤波平均速度 */

/* 速度计算相关宏定义 --------------------------------------------------------*/
#define SPEED_BUFFER_SIZE   200   /* 速度环速度滑动滤波窗口大小 */
#define SPEED_BUFFER_SIZE1  1000  /* 速度平滑滤波窗口大小 */

/* 控制状态机状态定义 --------------------------------------------------------*/
#define CURRENTINIT  0  /* 初始状态：运放偏置电压校准 */
#define ENCODERINIT  1  /* 编码器角度校准 */
#define HUAN         2  /* 闭环控制运行状态 */

#endif