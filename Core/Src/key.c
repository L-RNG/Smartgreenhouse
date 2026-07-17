#include "key.h"
#include "gpio.h"

void key_Init(void)
{
	MX_GPIO_Init();
}

uint8_t Key_GetNum(void)
{
	uint8_t KeyNum = 0;
	
	if(key1 == 0)
	{
		HAL_Delay(20);
		while(key1 == 0);
		HAL_Delay(20);
		KeyNum = 1;
	}
	if(key2 == 0)
	{
		HAL_Delay(20);
		while(key2 == 0);
		HAL_Delay(20);
		KeyNum = 2;
	}
	if(key3 == 0)
	{
		HAL_Delay(20);
		while(key3 == 0);
		HAL_Delay(20);
		KeyNum = 3;
	}
	if(key4 == 0)
	{
		HAL_Delay(20);
		while(key4 == 0);
		HAL_Delay(20);
		KeyNum = 4;
	}
	if(key5 == 0)
	{
		HAL_Delay(20);
		while(key5 == 0);
		HAL_Delay(20);
		KeyNum = 5;
	}
	
	
	return KeyNum;
}
