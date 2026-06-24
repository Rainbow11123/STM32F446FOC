#include "main.h"
#include "spi.h"
#include "AS5047P.h"
#include <stdint.h>     /* 标准整数类型定义 */
#include <stdlib.h>     /* 标准库，提供abs()函数 */

/* 使用标准库的abs函数替代宏定义，更安全 */
/* #define abs(x) ((x)>0?(x):-(x)) */

#define _2PI  (6.2831853f)

/* 静态变量：保存上一次角度数据，用于计算增量 */
static uint16_t angle_data_prev = 0;
/* 累计旋转圈数偏移量（弧度），用于实现多圈计数 */
static float full_rotation_offset = 0.0f;

/**
  * @brief  AS5047P磁编码器初始化
  * @note  读取初始角度值，建立角度基准
  * @retval None
  */
void AS5047P_Init(void)
{
    full_rotation_offset = 0.0f;
    angle_data_prev = AS5047_read(ANGLECOM);
}

/**
  * @brief  计算SPI数据的奇偶校验位
  * @param  data_2_cal: 待计算校验位的16位数据
  * @retval 奇偶校验位值（0或1）
  * @note   仅对低15位进行计算，结果放在bit0
  */
uint16_t Parity_bit_Calculate(uint16_t data_2_cal)
{
    uint16_t tmp_data_2_cal = data_2_cal & 0x7FFF;  /* 只取低15位，忽略最高位 */
    uint16_t parity_bit_value = 0;
    
    /* 逐位异或，计算低15位的奇偶性 */
    while (tmp_data_2_cal != 0)
    {
        parity_bit_value ^= tmp_data_2_cal;
        tmp_data_2_cal >>= 1;
    }
    
    return (parity_bit_value & 0x01);   /* 返回最低位作为奇偶校验位 */
}

/**
  * @brief  SPI读写一个16位数据
  * @param  _txdata: 待发送的16位数据
  * @retval 接收到的16位数据
  */
uint16_t SPI_ReadWrite_OneByte(uint16_t _txdata)
{
    uint16_t rxdata = 0;
    
    AS5407P_CS_L();     /* 片选拉低，开始通信 */
    
    /* SPI同时发送和接收16位数据 */
    if (HAL_SPI_TransmitReceive(&hspi1, (uint8_t *)&_txdata, (uint8_t *)&rxdata, 1, 1000) != HAL_OK)
    {
        rxdata = 0;     /* 通信失败返回0 */
    }
    
    AS5407P_CS_H();     /* 片选拉高，结束通信 */
    
    return rxdata;
}

/**
  * @brief  读取AS5047P指定寄存器的数据
  * @param  add: 寄存器地址
  * @retval 读取到的14位有效数据
  * @note   协议流程：发送读命令 → 接收数据（需第二次发送NOP指令获取）
  */
uint16_t AS5047_read(uint16_t add)
{
    uint8_t count_timeout = 0;
    uint16_t data = 0;
    
    /* 1. 构造读取命令：bit14置1表示读操作 */
    add |= 0x4000;
    
    /* 2. 计算并填充奇偶校验位（bit15） */
    if (Parity_bit_Calculate(add) == 1)
    {
        add |= 0x8000;      /* 奇校验：bit15置1 */
    }
    else
    {
        add &= 0x7FFF;      /* 偶校验：bit15置0 */
    }
    
    /* 3. 发送读取指令并获取数据（带超时保护） */
    do
    {
        SPI_ReadWrite_OneByte(add);             /* 发送读命令，同时接收垃圾数据（忽略） */
        data = SPI_ReadWrite_OneByte(NOP | 0x4000); /* 发送NOP指令，获取上一个命令的返回数据 */
        count_timeout++;
    }
    while ((Parity_bit_Calculate(data) != (data >> 15)) && (count_timeout < 10));  /* 奇偶校验错误且未超时则重试 */
    
    /* 4. 提取低14位有效数据 */
    data &= 0x3FFF;
    
    return data;
}

/**
  * @brief  获取AS5047P当前角度值（弧度）
  * @retval 当前角度值，范围无限制（支持多圈累计）
  * @note   通过增量累加方式实现多圈角度跟踪
  */
float AS5047P_GetAngle(void)
{
    uint16_t angle_data = AS5047_read(ANGLECOM);        /* 读取当前角度原始值 */
    int16_t d_angle = angle_data - angle_data_prev;     /* 计算角度增量（有符号） */
    float angle_rad = 0.0f;
    
    /* 检测过零跳变：若增量超过分辨率的80%，判定为跨圈 */
    if (abs(d_angle) > (int16_t)(0.8f * (float)AS5047P_RESOLUTION))
    {
        /* 根据跳变方向更新累计圈数偏移 */
        if (d_angle > 0)
        {
            full_rotation_offset -= _2PI;   /* 正向越界，圈数减1 */
        }
        else
        {
            full_rotation_offset += _2PI;   /* 负向越界，圈数加1 */
        }
    }
    
    /* 更新上一次角度值 */
    angle_data_prev = angle_data;
    
    /* 计算当前绝对角度 = 累计圈数偏移 + 当前圈内角度 */
    angle_rad = full_rotation_offset + ((float)angle_data / (float)AS5047P_RESOLUTION) * _2PI;
    
    return angle_rad;
}