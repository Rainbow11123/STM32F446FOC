#ifndef __RGB_H__
#define __RGB_H__
 
#include "main.h"
 
/*这里是上文计算所得CCR的宏定义*/
#define CODE_1       (77)       //1码定时器计数次数
#define CODE_0       (33)       //0码定时器计数次数
 
/*建立一个定义单个LED三原色值大小的结构体*/
typedef struct
{
	uint8_t R;
	uint8_t G;
	uint8_t B;
}RGB_Color_TypeDef;
 
#define Pixel_NUM 1  //LED数量宏定义，这里我使用一个LED，（单词pixel为像素的意思）
 
void RGB_SetColor(uint8_t LedId,RGB_Color_TypeDef Color);//给一个LED装载24个颜色数据码（0码和1码）
void Reset_Load(void); //该函数用于将数组最后24个数据变为0，代表RESET_code
void RGB_SendArray(void);          //发送最终数组
void RGB_control(uint16_t Pixel_Len,const RGB_Color_TypeDef col,float brightness); //功能：显示颜色，调节亮度


extern const RGB_Color_TypeDef RED;   //显示红色RGB数据
extern const RGB_Color_TypeDef GREEN;
extern const RGB_Color_TypeDef BLUE;
extern const RGB_Color_TypeDef SKY;
extern const RGB_Color_TypeDef MAGENTA;
extern const RGB_Color_TypeDef YELLOW;
extern const RGB_Color_TypeDef OEANGE;
extern const RGB_Color_TypeDef BLACK;
extern const RGB_Color_TypeDef WHITE;
 
 
#endif
