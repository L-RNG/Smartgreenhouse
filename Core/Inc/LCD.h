#ifndef __LCD_H
#define __LCD_H

#include "main.h"
#include "softspi.h"
#include "gpio.h"
#include <stdint.h>

#define LCD_WIDTH  128
#define LCD_HEIGHT 160

#define LCD_RST_Pin			GPIO_PIN_7
#define LCD_RST_Port		GPIOA
#define LCD_DC_Pin			GPIO_PIN_6
#define LCD_DC_Port			GPIOA
#define LCD_CS_Pin			GPIO_PIN_5
#define LCD_CS_Port			GPIOA
#define LCD_BLK_Pin			GPIO_PIN_4
#define LCD_BLK_Port		GPIOA

//颜色定义（BGR565格式）
#define BLACK       0x0000
#define BLUE        0xF800
#define RED         0x001F
#define GREEN       0x07E0
#define CYAN        0xF81F
#define YELLOW      0x07FF
#define WHITE       0xFFFF
#define GRAY        0x8410

void LCD_Clear(uint16_t color);
void LCD_Init(void);
void LCD_ShowChar(uint16_t x, uint16_t y, char ch, uint16_t color, uint16_t bgcolor);
void LCD_ShowString(uint16_t x,uint16_t y,char *str,uint16_t color,uint16_t bgcolor);
void LCD_ShowNum(uint16_t x, uint16_t y, uint16_t num, uint16_t color, uint16_t bgcolor);
#endif
