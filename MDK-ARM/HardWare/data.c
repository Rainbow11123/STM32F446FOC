#include "data.h"

float hRot_Speed;                    /* 霍尔速度值 */
float Rot_Speed;                     /* 滤波平均速度 */
float h_angle;                       /* 当前角度值（滤波后） */
uint8_t DFOC_alignSensor_flag = 0;   /* 角度校准完成标志：0-未完成，1-已完成 */
float velocity_close = 70.0f;        /* 速度环设定值（rad/s） */
float angle_close = 6.0f;            /* 位置环设定值（rad） */
float current_close = 0.0f;          /* 电流环设定值（A） */