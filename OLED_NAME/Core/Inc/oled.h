#ifndef __OLED_H
#define __OLED_H

#include"main.h"

#define OLED_ADDRESS 0x78 //OLED器件地址

#define OLED_CMD 0x00  //写命令
#define OLED_DATA 0x40 //写数据
#define OLED_RES_Clr() HAL_GPIO_WritePin(GPIOA,GPIO_PIN_0,GPIO_PIN_RESET)//RES
#define OLED_RES_Set() HAL_GPIO_WritePin(GPIOA,GPIO_PIN_0,GPIO_PIN_SET)
 
#define OLED_DC_Clr() HAL_GPIO_WritePin(GPIOA,GPIO_PIN_1,GPIO_PIN_RESET)//DC
#define OLED_DC_Set() HAL_GPIO_WritePin(GPIOA,GPIO_PIN_1,GPIO_PIN_SET)
 		     
#define OLED_CS_Clr()  HAL_GPIO_WritePin(GPIOA,GPIO_PIN_2,GPIO_PIN_RESET)//CS
#define OLED_CS_Set()  HAL_GPIO_WritePin(GPIOA,GPIO_PIN_2,GPIO_PIN_SET)
void OLED_Init(void);                             //初始化OLED
void OLED_Clear(void);                            //清屏
void OLED_Refresh(void);                        //更新显示
void OLED_ShowChinese(uint8_t x, uint8_t y, uint8_t index); //显示一个字符
void OLED_SetPos(uint8_t x, uint8_t y);          //设置坐标

#endif /* __OLED_H */
