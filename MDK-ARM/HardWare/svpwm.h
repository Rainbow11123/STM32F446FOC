#ifndef SVPWM_H
#define SVPWM_H
#include "foc.h"
//SVPWM²¿·Ö
#define SECTOR_1	(u8)1
#define SECTOR_2	(u8)2
#define SECTOR_3	(u8)3
#define SECTOR_4	(u8)4
#define SECTOR_5	(u8)5
#define SECTOR_6	(u8)6
void SVPWM_3ShuntCalcDutyCycles (V_Component2 Stat_Volt_Input);
#endif