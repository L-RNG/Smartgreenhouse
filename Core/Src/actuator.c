#include "actuator.h"
#include "gpio.h"


void actuator_Init(void)
{
	LED_OFF();
	FAN_OFF();
	BEEP_OFF();
	Pump_OFF();
	
}

void LED_ON(void)
{
	HAL_GPIO_WritePin(GPIOB,LED_PIN,GPIO_PIN_SET);
}

void LED_OFF(void)
{
	HAL_GPIO_WritePin(GPIOB,LED_PIN,GPIO_PIN_RESET);
}
void Led_Toggle(void)
{
    HAL_GPIO_TogglePin(GPIOB,LED_PIN);
}
void FAN_ON(void)
{
	HAL_GPIO_WritePin(GPIOB,FAN_PIN,GPIO_PIN_SET);
	HAL_Delay(10);
}

void FAN_OFF(void)
{
	HAL_GPIO_WritePin(GPIOB,FAN_PIN,GPIO_PIN_RESET);
}

void BEEP_ON(void)
{
    HAL_GPIO_WritePin(GPIOB, BEEP_PIN, GPIO_PIN_SET);
}

void BEEP_OFF(void)
{
    HAL_GPIO_WritePin(GPIOB, BEEP_PIN, GPIO_PIN_RESET);
}
void Pump_ON(void)
{
    HAL_GPIO_WritePin(GPIOB,WATERPUMP_PIN, GPIO_PIN_SET);
}

void Pump_OFF(void)
{
    HAL_GPIO_WritePin(GPIOB,WATERPUMP_PIN, GPIO_PIN_RESET);
}
