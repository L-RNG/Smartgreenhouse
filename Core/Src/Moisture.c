#include "gpio.h"
#include "adc.h"
#include "Moisture.h"

void Moisture_Init(void)
{
	MX_GPIO_Init();
}

uint16_t Read_ADC(void)
{
	uint16_t adc_val = 0;
	HAL_ADC_Start(&hadc1);
	HAL_ADC_PollForConversion(&hadc1,100);
	adc_val = HAL_ADC_GetValue(&hadc1);
	HAL_ADC_Stop(&hadc1);
	
	return adc_val;
}

float Moisture_GetValue(uint16_t adc_val)
{
	const uint16_t DRY_VlALUE = 4000;
	const uint16_t WET_VlALUE = 1500;
	float moisture = 100.0f * (DRY_VlALUE - adc_val)/(DRY_VlALUE - WET_VlALUE);
	
	if(moisture < 0)moisture = 0;
	if(moisture > 100)moisture = 100;
	return moisture;
}
