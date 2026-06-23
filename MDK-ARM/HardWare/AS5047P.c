#include "main.h"
#include "spi.h"
#include "AS5047P.h"

#define abs(x) ((x)>0?(x):-(x))
#define _2PI 6.2831853f

static u16 angle_data_prev; //上次位置
static float full_rotation_offset; //转过的整圈数
void AS5047P_Init(void) {   //初始化
  /* init i2c interface */
  /* init var */
  full_rotation_offset = 0;
  angle_data_prev = AS5047_read(ANGLECOM);
}
// 计算奇偶函数
u16 Parity_bit_Calculate(u16 data_2_cal)
{
	u16 tmp_data_2_cal=data_2_cal&0x7fff; //只有15位置0
	u16 parity_bit_value=0;
	while(tmp_data_2_cal != 0)
	{
		parity_bit_value ^= tmp_data_2_cal; 
		tmp_data_2_cal >>=1;
	}
	return (parity_bit_value & 0x1); 
}
//SPI发送读取函数
u16 SPI_ReadWrite_OneByte(u16 _txdata)
{
	AS5407P_CS_L;	//cs拉低
	u16 rxdata;
	if(HAL_SPI_TransmitReceive(&hspi1,(u8 *)&_txdata,(u8 *)&rxdata,1,1000) !=HAL_OK)
		rxdata=0;
  AS5407P_CS_H;		//cs拉高
	return rxdata;
}

u16 AS5047_read(u16 add)
{
	u8 count_timeout=0;
	static u16 data;
	add |= 0x4000;	//指令 bit14 置1 表示写
	if(Parity_bit_Calculate(add)==1) add=add|0x8000; //如果前15位 1的个数位奇数，则Bit15 置1
	else add=add&0x7fff; //如果前15位 1的个数位偶数，则Bit15 置0
	do{
		SPI_ReadWrite_OneByte(add);		//发送一条指令，不管读回的数据
		data=SPI_ReadWrite_OneByte(NOP|0x4000); //发送一条空指令，读取上一次指令返回的数据。
		count_timeout++;
	}
	 while(Parity_bit_Calculate(data)!=(data>>15)&&count_timeout<10);//奇偶校验处理，超时退出。
	data &=0x3fff;
	return data;
}
float AS5047P_GetAngle(void) {   //弧度值
  u16 angle_data = AS5047_read(ANGLECOM);
  s16 d_angle = angle_data - angle_data_prev;
  if(abs(d_angle) > (0.8f * (float)AS5047P_RESOLUTION)) {
    full_rotation_offset += (d_angle > 0 ? -_2PI : _2PI);
  }
  angle_data_prev = angle_data;
  
  return (full_rotation_offset + ((float)angle_data / (float)AS5047P_RESOLUTION)*_2PI);  //当前角度
}

