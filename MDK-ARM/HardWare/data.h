
#ifndef DATA_H
#define DATA_H

#include "main.h"
extern float velocity_close;  //速度环设定值
extern float angle_close;  //位置环设定值
extern u8 DFOC_alignSensor_flag; //校准完成标志
//编码器速度计算相关变量
#define SPEED_BUFFER_SIZE   200 // 速度环速度平均参数容量55
#define SPEED_BUFFER_SIZE1   1000   // 速度平均参数容量250
#define CURRENTINIT  0 //初始化运放电压
#define ENCODERINIT  1 //初始化电角度
#define HUAN  2 //控制环

extern float h_angle, hRot_Speed,Rot_Speed;


#endif