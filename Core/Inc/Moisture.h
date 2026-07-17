#ifndef __Moisture_h
#define __Moisture_h

#include "main.h"

void Moisture_Init(void);
uint16_t Read_ADC(void);
float Moisture_GetValue(uint16_t adc_val);
#endif
