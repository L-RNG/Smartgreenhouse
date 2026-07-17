#include "page.h"
#include "LCD.h"

void Page1_Sensor(void)
{
	LCD_Clear(WHITE);
	LCD_ShowString(25, 0, "实时数据",BLACK,WHITE);
	LCD_ShowString(0, 20, "空气温度:     ℃",BLACK,WHITE);
	LCD_ShowString(0, 40, "空气湿度:     %",BLACK,WHITE);
	LCD_ShowString(0, 60, "土壤湿度:     %",BLACK,WHITE);
	LCD_ShowString(0, 80, "光照强度:     lx",BLACK,WHITE);
	LCD_ShowString(0, 100,"二氧化碳:     pm",BLACK,WHITE);
	
	LCD_ShowString(25, 128, "手动", BLACK, WHITE);
	LCD_ShowString(70, 128, "自动", BLACK, WHITE);
}

void Page2_Setup(void)
{
	LCD_Clear(WHITE);
	LCD_ShowString(25, 0, "阈值设置",BLACK,WHITE);
	LCD_ShowString(6, 20, "温度阈值:",BLACK,WHITE);
	LCD_ShowString(6, 40, "湿度阈值:",BLACK,WHITE);
	LCD_ShowString(6, 60, "土湿阈值:",BLACK,WHITE);
	LCD_ShowString(6, 80, "光照阈值:",BLACK,WHITE);
	LCD_ShowString(6, 100," CO2阈值:",BLACK,WHITE);
	
	LCD_ShowString(25, 128, "手动", BLACK, WHITE);
	LCD_ShowString(70, 128, "自动", BLACK, WHITE);
}

void Page3_Control(void)
{
	LCD_Clear(WHITE);
	LCD_ShowString(25, 0, "执行器",BLACK,WHITE);
	LCD_ShowString(6, 20, "灯光:",BLACK,WHITE);
	LCD_ShowString(6, 40, "风扇:",BLACK,WHITE);
	LCD_ShowString(6, 60, "水泵:",BLACK,WHITE);
	
	LCD_ShowString(53, 20, "关",BLACK,WHITE);
	LCD_ShowString(53, 40, "关",BLACK,WHITE);
	LCD_ShowString(53, 60, "关",BLACK,WHITE);
	
	LCD_ShowString(25, 128, "手动", BLACK, WHITE);
	LCD_ShowString(70, 128, "自动", BLACK, WHITE);
}

void Show_Cursor(uint8_t select)
{
	LCD_ShowString(0,20," ",BLACK,WHITE);
	LCD_ShowString(0,40," ",BLACK,WHITE);
	LCD_ShowString(0,60," ",BLACK,WHITE);
	LCD_ShowString(0,80," ",BLACK,WHITE);
	LCD_ShowString(0,100," ",BLACK,WHITE);

	switch(select)
	{
		case 1:
			LCD_ShowString(0,20,"*",BLACK,WHITE);
		break;
		case 2:
			LCD_ShowString(0,40,"*",BLACK,WHITE);
		break;
		case 3:
			LCD_ShowString(0,60,"*",BLACK,WHITE);
		break;
		case 4:
			LCD_ShowString(0,80,"*",BLACK,WHITE);
		break;
		case 5:
			LCD_ShowString(0,100,"*",BLACK,WHITE);
		break;
	}
}