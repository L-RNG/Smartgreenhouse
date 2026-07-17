#include "softspi.h"
#include "gpio.h"
#include "LCD.h"
#include "font.h"
#include <stdio.h>

static uint16_t _width = LCD_WIDTH;
static uint16_t _height = LCD_HEIGHT;

void LCD_WriteCmd(uint8_t cmd)
{static uint16_t _width = LCD_WIDTH;
static uint16_t _height = LCD_HEIGHT;

	softspi_start();
	HAL_GPIO_WritePin(GPIOA,LCD_DC_Pin,GPIO_PIN_RESET);
	softspi_SwapByte(cmd);
	softspi_stop();
}

void LCD_WriteData(uint8_t data)
{
	softspi_start();
	HAL_GPIO_WritePin(GPIOA,LCD_DC_Pin,GPIO_PIN_SET);
	softspi_SwapByte(data);
	softspi_stop();
}

void LCD_WriteData_16Bit(uint16_t data)
{
	softspi_start();
	HAL_GPIO_WritePin(GPIOA,LCD_DC_Pin,GPIO_PIN_SET);
	softspi_SwapByte(data >> 8);
	softspi_SwapByte(data & 0xFF);
	softspi_stop();
}

void LCD_SetWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
	
	LCD_WriteCmd(0x2A); //列
	LCD_WriteData(x1 >> 8);
	LCD_WriteData(x1 & 0xFF);
	LCD_WriteData(x2 >> 8);
	LCD_WriteData(x2 & 0xFF);
	
	LCD_WriteCmd(0x2B); //行
	LCD_WriteData(y1 >> 8);
	LCD_WriteData(y1 & 0xFF);
	LCD_WriteData(y2 >> 8);
	LCD_WriteData(y2 & 0xFF);
	
	LCD_WriteCmd(0x2C);
}

void LCD_Init(void)
{
	softspi_Init();
	 // 硬件复位
    HAL_GPIO_WritePin(LCD_RST_Port, LCD_RST_Pin, GPIO_PIN_RESET);
    HAL_Delay(20);
    HAL_GPIO_WritePin(LCD_RST_Port, LCD_RST_Pin, GPIO_PIN_SET);
    HAL_Delay(120);
    
    // 软件复位
    LCD_WriteCmd(0x01);
    HAL_Delay(150);
    
    // 退出睡眠模式
    LCD_WriteCmd(0x11);
    HAL_Delay(255);
    
    // 帧率控制
    LCD_WriteCmd(0xB1);
    LCD_WriteData(0x01);
    LCD_WriteData(0x2C);
    LCD_WriteData(0x2D);
    
    // 电源控制
    LCD_WriteCmd(0xC0);
    LCD_WriteData(0xA2);
    LCD_WriteData(0x02);
    LCD_WriteData(0x84);
    
    LCD_WriteCmd(0xC1);
    LCD_WriteData(0xC5);
    
    LCD_WriteCmd(0xC2);
    LCD_WriteData(0x0A);
    LCD_WriteData(0x00);
    
    // VCOM 控制
    LCD_WriteCmd(0xC5);
    LCD_WriteData(0x0A);
    LCD_WriteData(0x80);
    
    // 方向控制
    LCD_WriteCmd(0x36);
    LCD_WriteData(0xC8);  // 竖屏模式
    
    // 关键：像素格式设置（RGB565，16位）
    LCD_WriteCmd(0x3A);
    LCD_WriteData(0x05);  // 必须写！
    
    // Gamma 校正
    LCD_WriteCmd(0xE0);
    LCD_WriteData(0x0F);
    LCD_WriteData(0x1A);
    LCD_WriteData(0x0F);
    LCD_WriteData(0x18);
    LCD_WriteData(0x2F);
    LCD_WriteData(0x28);
    LCD_WriteData(0x20);
    LCD_WriteData(0x22);
    LCD_WriteData(0x1F);
    LCD_WriteData(0x1B);
    LCD_WriteData(0x23);
    LCD_WriteData(0x37);
    LCD_WriteData(0x00);
    LCD_WriteData(0x07);
    LCD_WriteData(0x02);
    LCD_WriteData(0x10);
    
    LCD_WriteCmd(0xE1);
    LCD_WriteData(0x0F);
    LCD_WriteData(0x1B);
    LCD_WriteData(0x0F);
    LCD_WriteData(0x17);
    LCD_WriteData(0x33);
    LCD_WriteData(0x2C);
    LCD_WriteData(0x29);
    LCD_WriteData(0x2E);
    LCD_WriteData(0x30);
    LCD_WriteData(0x30);
    LCD_WriteData(0x39);
    LCD_WriteData(0x3F);
    LCD_WriteData(0x00);
    LCD_WriteData(0x07);
    LCD_WriteData(0x03);
    LCD_WriteData(0x10);
    
    // 打开显示
    LCD_WriteCmd(0x29);
    HAL_Delay(20);
    
    // 清除屏幕
    LCD_Clear(BLACK);
    
    // 打开背光
    HAL_GPIO_WritePin(LCD_BLK_Port, LCD_BLK_Pin, GPIO_PIN_SET);
}

void LCD_Clear(uint16_t color)
{
	LCD_SetWindow(0, 0, _width-1, _height-1);
	uint32_t total = (uint32_t)_width * _height;
	
	HAL_GPIO_WritePin(GPIOA,LCD_DC_Pin,GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOA,LCD_CS_Pin,GPIO_PIN_RESET);
	
	uint8_t color_hi = color >> 8;
	uint8_t color_lo = color & 0xFF;
	
	while(total --)
	{
		softspi_SwapByte(color_hi);
		softspi_SwapByte(color_lo);
	}
	
	HAL_GPIO_WritePin(GPIOA, LCD_CS_Pin, GPIO_PIN_SET);
}

void LCD_ShowChar(uint16_t x, uint16_t y, char ch, uint16_t color, uint16_t bgcolor)
{
    uint8_t i, j;
    uint8_t c = ch - 32;

    // 标准8x16窗口
    LCD_SetWindow(x, y, x+7, y+15);

    HAL_GPIO_WritePin(GPIOA, LCD_DC_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, LCD_CS_Pin, GPIO_PIN_RESET);

    for(j = 0; j < 16; j++)
    {
        uint8_t line = ascii_1608[c][j];
        uint8_t rev = 0;

        //逐位反转，解决左右镜像
        rev |= (line & 0x80) >> 7;
        rev |= (line & 0x40) >> 5;
        rev |= (line & 0x20) >> 3;
        rev |= (line & 0x10) >> 1;
        rev |= (line & 0x08) << 1;
        rev |= (line & 0x04) << 3;
        rev |= (line & 0x02) << 5;
        rev |= (line & 0x01) << 7;

        line = rev;

        for(i = 0; i < 8; i++)
        {
            if(line & 0x80)
            {
				uint8_t buf0 = color & 0xFF;
                uint8_t buf1 = color >> 8 ;//？？新高八在前解决颜色异常问题
                softspi_SwapByte(buf0);
				softspi_SwapByte(buf1);
            }
            else
            {
				uint8_t buf0 = bgcolor >> 8;
                uint8_t buf1 = bgcolor & 0xFF;
                softspi_SwapByte(buf0);
				softspi_SwapByte(buf1);
            }
            line <<= 1;
        }
    }

    HAL_GPIO_WritePin(GPIOA, LCD_CS_Pin, GPIO_PIN_SET);
}

// 字符串显示
void LCD_ShowString(uint16_t x,uint16_t y,char *chinese_str,uint16_t color,uint16_t bgcolor)
{
    uint8_t i,j;
    uint16_t k;
    uint16_t total_chars = sizeof(tfont16)/sizeof(typFNT_GB16);

    while(*chinese_str != '\0')  // 只要没到字符串结尾就继续
    {
        // 判断中英文，如果是0就表示一个字节是英文，反之是中文
         if( (*chinese_str & 0x80) != 0 )  
        {
            uint8_t code_high = *chinese_str;
            uint8_t code_low  = *(chinese_str + 1);

			// 遍历字库找汉字
			for(k = 0; k < total_chars; k++)
			{
				if(tfont16[k].Index[0]==code_high && tfont16[k].Index[1]==code_low)
				{
					LCD_SetWindow(x, y, x+15, y+15);

					// 16行
					for(i=0;i<16;i++)
					{
						uint8_t left_bits  = tfont16[k].Msk[i*2+0];  // 左8位
						uint8_t right_bits = tfont16[k].Msk[i*2+1]; // 右8位

						// 反转字节
						uint8_t rev_left = 0, rev_right = 0; 
						rev_left |= (left_bits & 0x80) >> 7;
						rev_left |= (left_bits & 0x40) >> 5;
						rev_left |= (left_bits & 0x20) >> 3;
						rev_left |= (left_bits & 0x10) >> 1;
						rev_left |= (left_bits & 0x08) << 1;
						rev_left |= (left_bits & 0x04) << 3;
						rev_left |= (left_bits & 0x02) << 5;
						rev_left |= (left_bits & 0x01) << 7;

						rev_right |= (right_bits & 0x80) >> 7;
						rev_right |= (right_bits & 0x40) >> 5;
						rev_right |= (right_bits & 0x20) >> 3;
						rev_right |= (right_bits & 0x10) >> 1;
						rev_right |= (right_bits & 0x08) << 1;
						rev_right |= (right_bits & 0x04) << 3;
						rev_right |= (right_bits & 0x02) << 5;
						rev_right |= (right_bits & 0x01) << 7;

						// 左8点
						for(j=0;j<8;j++)
						{
							if(rev_left & (0x80 >> j))
								LCD_WriteData_16Bit(color);
							else                        
								LCD_WriteData_16Bit(bgcolor); 
						}
						// 右8点
						for(j=0;j<8;j++)
						{
							if(rev_right & (0x80 >> j))
								LCD_WriteData_16Bit(color); 
							else
								LCD_WriteData_16Bit(bgcolor); 
						}
					}
					break;
				}
			}
			x += 16;            // 坐标右移16，不重叠
			chinese_str += 2;   // 跳到下一个汉字
		}else{
			LCD_ShowChar(x, y, *chinese_str, color, bgcolor);
			x += 8;
			chinese_str += 1;
		}
	}
}
// 逆序字库数字显示
void LCD_ShowNum(uint16_t x, uint16_t y, uint16_t num, uint16_t color, uint16_t bgcolor)
{
    char buf[8];
    sprintf(buf, "%u", num);
    
    // 先擦除5位数字位置（防止旧数字残留）
    LCD_ShowString(x, y, "     ", color, bgcolor);
    for(int i=0; buf[i]; i++)
    {
        uint8_t c = buf[i];
        LCD_SetWindow(x + i*8, y, x+i*8+7, y+15);
        
        for(int j=0; j<16; j++)
        {
            uint8_t line = ascii_1608[c - ' '][j];
            
            // 逆序反转
            uint8_t rev = 0;
            rev |= (line & 0x80) >> 7;
            rev |= (line & 0x40) >> 5;
            rev |= (line & 0x20) >> 3;
            rev |= (line & 0x10) >> 1;
            rev |= (line & 0x08) << 1;
            rev |= (line & 0x04) << 3;
            rev |= (line & 0x02) << 5;
            rev |= (line & 0x01) << 7;
            line = rev;
            
            for(int k=0; k<8; k++)
            {
                if(line & (0x80 >> k))
                    LCD_WriteData_16Bit(color);
                else
                    LCD_WriteData_16Bit(bgcolor);
            }
        }
    }
}
