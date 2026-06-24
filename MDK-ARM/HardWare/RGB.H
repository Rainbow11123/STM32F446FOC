#ifndef __RGB_H__
#define __RGB_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* ==========================================================================
 * WS2812时序宏定义（PWM比较值）
 * @note  基于TIM5_CH2的PWM周期，CODE_1和CODE_0对应不同的占空比
 *        需根据时钟频率调整这些值以匹配WS2812时序要求
 * ========================================================================== */
#define CODE_1  77    /* 1码的PWM比较值（约T0H） */
#define CODE_0  33    /* 0码的PWM比较值（约T0L） */

/* ==========================================================================
 * RGB颜色结构体
 * ========================================================================== */
typedef struct
{
    uint8_t R;   /* 红色分量（0~255） */
    uint8_t G;   /* 绿色分量（0~255） */
    uint8_t B;   /* 蓝色分量（0~255） */
} RGB_Color_TypeDef;

/* ==========================================================================
 * LED数量定义
 * ========================================================================== */
#define Pixel_NUM  1   /* WS2812灯珠数量 */

/* ==========================================================================
 * 预定义颜色常量（声明，定义在.c文件中）
 * ========================================================================== */
extern const RGB_Color_TypeDef RED;      /* 红色 */
extern const RGB_Color_TypeDef GREEN;    /* 绿色 */
extern const RGB_Color_TypeDef BLUE;     /* 蓝色 */
extern const RGB_Color_TypeDef SKY;      /* 天蓝色 */
extern const RGB_Color_TypeDef MAGENTA;  /* 品红色 */
extern const RGB_Color_TypeDef YELLOW;   /* 黄色 */
extern const RGB_Color_TypeDef OEANGE;   /* 橙色 */
extern const RGB_Color_TypeDef BLACK;    /* 黑色 */
extern const RGB_Color_TypeDef WHITE;    /* 白色 */

/* ==========================================================================
 * 函数声明
 * ========================================================================== */

/* 设置单个LED的颜色（将RGB转换为PWM序列） */
void RGB_SetColor(uint8_t LedId, RGB_Color_TypeDef Color);

/* 加载Reset信号（24个0码） */
void Reset_Load(void);

/* 通过DMA发送像素数据到WS2812 */
void RGB_SendArray(void);

/* RGB灯控制：批量点亮并设置亮度 */
void RGB_control(uint16_t Pixel_Len, const RGB_Color_TypeDef col, float brightness);

#endif