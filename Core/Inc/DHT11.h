#ifndef __DHT11_H
#define __DHT11_H

#include "main.h"

typedef struct{
	uint8_t hum_int;
	uint8_t hum_deci;
	uint8_t temp_int;
	uint8_t temp_deci;
	uint8_t check_sum;
}DHT11_Data_TypeDef;

void DHT11_Init(void);
HAL_StatusTypeDef DHT11_ReadData(DHT11_Data_TypeDef* data);
float DHT11_GetTemperature(DHT11_Data_TypeDef* data);
float DHT11_GetHumidity(DHT11_Data_TypeDef* data);
void DHT11_Delay_us(uint32_t us);
void DHT11_SetDataOutput(void);

#endif
