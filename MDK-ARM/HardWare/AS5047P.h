#ifndef AS5047P_H
#define AS5047P_H
#include "main.h"
float AS5047P_GetAngle(void); 
u16 AS5047_read(u16 add);
void AS5047P_Init(void);
// AS5047p 地址
//NOP：读取 NOP 寄存器相当于 AS5047P 的 nop（无操作）指令。
//ERRFL：错误标志寄存器。包括：奇偶校验错误、无效命令错误、帧错误。
//PROG：用于对 OTP 存储器进行编程，二次开发基本用不到，不看了。
//DIAAGC：磁场强度标志，CORDIC 溢出，及AGC控制，也用不到。
//MAG：CORDIC 幅度信息，用不到。
//ANGLEUNC：没有动态角度误差补偿的角度信息。
//ANGLECOM：具有动态角度误差补偿的角度信息。（获取转子角度，不需要配置其他任何寄存器，在保证时序无误的前提下，只读这一个寄存器的值就够了。读取后要对 PARD进行偶校验，无误后将其转换为实际的转子角度）

#define NOP 0x0000
#define ERRFL 0x0001
#define PROG 0x0003
#define DIAAGC 0x3FFC
#define MAG 0x3FFD
#define ANGLEUNC 0x3FFE
#define ANGLECOM 0x3FFF
#define AS5407P_CS_L HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4 , GPIO_PIN_RESET)  //0
#define AS5407P_CS_H HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4 , GPIO_PIN_SET) //1
#define ZPOSM 0x0016
#define ZPOSL 0x0017
#define SETTINGS1 0x0018
#define SETTINGS2 0x0019

#define AS5047P_RESOLUTION 16384.0f //14bit Resolution 

#endif