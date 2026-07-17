#include "tim.h"
#include "DHT11.h"

void DHT11_Delay_us(uint32_t us)
{
	__HAL_TIM_SET_COUNTER(&htim3,0);
	while(__HAL_TIM_GET_COUNTER(&htim3) < us);
}

void DHT11_SetDataInput(void)
{
	GPIO_InitTypeDef GPIO_InitStructure = {0};
	GPIO_InitStructure.Mode=GPIO_MODE_INPUT;
	GPIO_InitStructure.Pin=GPIO_PIN_11;
	GPIO_InitStructure.Pull=GPIO_NOPULL;
	GPIO_InitStructure.Speed=GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOA,&GPIO_InitStructure);
}

void DHT11_SetDataOutput(void)
{
	GPIO_InitTypeDef GPIO_InitStructure = {0};
	GPIO_InitStructure.Pin = GPIO_PIN_11;
  GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStructure.Pull = GPIO_NOPULL;
  GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStructure);
}

void DHT11_Init(void)
{
	DHT11_SetDataOutput();
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_11,GPIO_PIN_SET);
	HAL_Delay(1000);
}

HAL_StatusTypeDef DHT11_Start(void)
{
	HAL_StatusTypeDef status = HAL_ERROR;
	uint8_t timeout = 0;
	
	DHT11_SetDataOutput();
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_11,GPIO_PIN_RESET);
	DHT11_Delay_us(18000); 
	
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_11,GPIO_PIN_SET);
	DHT11_Delay_us(30); 
	
	DHT11_SetDataInput();
	
	timeout = 0;
	while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_11) == GPIO_PIN_SET && timeout < 50)
	{
		DHT11_Delay_us(1);
		timeout++;
	}
	if (timeout >= 50) return HAL_ERROR;
	
	timeout = 0;
	while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_11) == GPIO_PIN_RESET && timeout < 80)
	{
		DHT11_Delay_us(1);
		timeout++;
	}
	if (timeout >= 80) return HAL_ERROR;
	
	timeout = 0;
	while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_11) == GPIO_PIN_SET && timeout < 80)
	{
		DHT11_Delay_us(1);
		timeout++;
	}
	if (timeout >= 80) return HAL_ERROR;
	
	return HAL_OK;
}

uint8_t DHT11_ReadByte(void)
{
	uint8_t i, data = 0;
	uint8_t timeout;

	for(i=0; i<8; i++)
	{
		// 等待低电平，超时 100us，不卡死
		timeout = 0;
		while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_11) == GPIO_PIN_RESET && timeout < 100)
		{
			DHT11_Delay_us(1);
			timeout++;
		}
		if(timeout >= 100) return 0;

		// 延时判断 0/1
		DHT11_Delay_us(30);
		
		if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_11) == SET)
		{
			data |= (0x80 >> i);
			
			// 等待高电平结束，超时保护
			timeout = 0;
			while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_11) == SET && timeout < 100)
			{
				DHT11_Delay_us(1);
				timeout++;
			}
		}
	}
	return data;
}

HAL_StatusTypeDef DHT11_ReadData(DHT11_Data_TypeDef* dht11_data)
{
	if(dht11_data == NULL) return HAL_ERROR;
	
	// 启动失败直接返回，不继续读
	if(DHT11_Start() != HAL_OK) return HAL_ERROR;
	
	dht11_data->hum_int  = DHT11_ReadByte();
	dht11_data->hum_deci = DHT11_ReadByte();
	dht11_data->temp_int = DHT11_ReadByte();
	dht11_data->temp_deci = DHT11_ReadByte();
	dht11_data->check_sum = DHT11_ReadByte();
	
	uint8_t sum = dht11_data->hum_int + dht11_data->hum_deci +
				dht11_data->temp_int + dht11_data->temp_deci;
	
	if(dht11_data->check_sum == sum)
	{
		return HAL_OK;
	}
	return HAL_ERROR;
}

float DHT11_GetTemperature(DHT11_Data_TypeDef* data)
{
	if(data == NULL) return 0.0f;
	return (float)data->temp_int + (float)data->temp_deci * 0.1f;
}

float DHT11_GetHumidity(DHT11_Data_TypeDef* data)
{
	if(data == NULL) return 0.0f;
	return (float)data->hum_int + (float)data->hum_deci * 0.1f;
}
