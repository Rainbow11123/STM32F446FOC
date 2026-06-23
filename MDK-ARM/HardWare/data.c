#include"data.h"
float  hRot_Speed; //数组环变量
float Rot_Speed;//求平均速度
float h_angle;
u8 DFOC_alignSensor_flag=0; //校准完成标志 //1代表校准完
float velocity_close=70.f;  //速度环设定值
float angle_close=6.0f;  //位置环设定值
float current_close=0.0f;  //电流环设定值