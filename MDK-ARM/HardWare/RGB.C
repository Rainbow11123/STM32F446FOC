#include "RGB.h"
#include "tim.h"

/* ==========================================================================
 * 预定义颜色常量（RGB值范围 0~255）
 * ========================================================================== */
const RGB_Color_TypeDef RED     = { 50,   0,   0 };   /* 红色 */
const RGB_Color_TypeDef GREEN   = {  0, 255,   0 };   /* 绿色 */
const RGB_Color_TypeDef BLUE    = {  0,   0, 255 };   /* 蓝色 */
const RGB_Color_TypeDef SKY     = {  0, 255, 255 };   /* 天蓝色 */
const RGB_Color_TypeDef MAGENTA = {255,   0, 220 };   /* 品红色 */
const RGB_Color_TypeDef YELLOW  = {127, 216,   0 };   /* 黄色 */
const RGB_Color_TypeDef OEANGE  = {127, 106,   0 };   /* 橙色 */
const RGB_Color_TypeDef BLACK   = {  0,   0,   0 };   /* 黑色 */
const RGB_Color_TypeDef WHITE   = { 40,  40,  40 };   /* 白色 */

/* ==========================================================================
 * LED像素缓冲区（二维数组：[像素数+1] × [24位数据]）
 * 多出一组用于发送Reset信号（24个0码）
 * ========================================================================== */
uint32_t Pixel_Buf[Pixel_NUM + 1][24];

/* ==========================================================================
 * 设置单个LED的颜色
 * @param LedId  LED编号（0 ~ Pixel_NUM-1）
 * @param Color  RGB颜色结构体
 * @note  将24位RGB数据转换为WS2812的0码/1码时序
 * ========================================================================== */
void RGB_SetColor(uint8_t LedId, RGB_Color_TypeDef Color)
{
    uint8_t i;

    if (LedId > Pixel_NUM)
        return;  /* 防止数组越界 */

    /* 按WS2812协议：高位先发，顺序为 G → R → B */
    for (i = 0; i < 8; i++)
        Pixel_Buf[LedId][i] = (Color.R & (1 << (7 - i))) ? CODE_1 : CODE_0;

    for (i = 8; i < 16; i++)
        Pixel_Buf[LedId][i] = (Color.G & (1 << (15 - i))) ? CODE_1 : CODE_0;

    for (i = 16; i < 24; i++)
        Pixel_Buf[LedId][i] = (Color.B & (1 << (23 - i))) ? CODE_1 : CODE_0;
}

/* ==========================================================================
 * 加载Reset信号（24个0码，约30us低电平）
 * @note  WS2812要求RESET时间 > 24us，24个0码约30us满足要求
 * ========================================================================== */
void Reset_Load(void)
{
    uint8_t i;
    for (i = 0; i < 24; i++)
        Pixel_Buf[Pixel_NUM][i] = 0;
}

/* ==========================================================================
 * 通过DMA发送像素数据
 * @note  使用TIM5_CH2的PWM输出模式，DMA传输完成即发送完毕
 * ========================================================================== */
void RGB_SendArray(void)
{
    HAL_TIM_PWM_Start_DMA(&htim5, TIM_CHANNEL_2,
                          (uint32_t *)Pixel_Buf, (Pixel_NUM + 1) * 24);
}

/* ==========================================================================
 * RGB灯控制主函数
 * @param Pixel_Len  点亮LED数量（通常为Pixel_NUM）
 * @param col        目标颜色
 * @param brightness 亮度系数（0.0 ~ 1.0）
 * @note  统一亮度调节后发送
 * ========================================================================== */
void RGB_control(uint16_t Pixel_Len, const RGB_Color_TypeDef col, float brightness)
{
    uint16_t i;
    RGB_Color_TypeDef col_;

    /* 亮度缩放 */
    col_.R = (uint8_t)(col.R * brightness);
    col_.G = (uint8_t)(col.G * brightness);
    col_.B = (uint8_t)(col.B * brightness);

    /* 逐个设置每个LED */
    for (i = 0; i < Pixel_Len; i++)
    {
        RGB_SetColor(i, col_);
    }

    Reset_Load();
    RGB_SendArray();
}