#include "gpio.h"
#include "softi2c.h"

//Œ¢√Îº∂—”≥Ÿ10us
void softi2c_delay(void)
{
	uint16_t t = 500;
	while(t--);
}

void softi2c_w_scl(uint8_t idx, uint8_t value)
{
	if(idx == 1)
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,value ? GPIO_PIN_SET : GPIO_PIN_RESET);
	}else{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_6,value ? GPIO_PIN_SET : GPIO_PIN_RESET);
	}
	softi2c_delay();
}

void softi2c_w_sda(uint8_t idx, uint8_t value)
{
	if(idx == 1)
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_8, value ? GPIO_PIN_SET : GPIO_PIN_RESET);
	}else{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_7, value ? GPIO_PIN_SET : GPIO_PIN_RESET);
	}
	softi2c_delay();
}

uint8_t softi2c_r_sda(uint8_t idx)
{
	uint8_t value;
	
	if(idx == 1)
	{
		value = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_8); 
	}
	else{
		value = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_7);
	}
	softi2c_delay();
	return value;
}

void softi2c_Init(void)
{
	
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.Pin = GPIO_PIN_6|GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

void softi2c_start(uint8_t idx)
{
	softi2c_w_sda(idx, 1);
	softi2c_w_scl(idx, 1);
	softi2c_w_sda(idx, 0);
	softi2c_w_scl(idx, 0);
}
void softi2c_stop(uint8_t idx)
{
	softi2c_w_sda(idx, 0);
	softi2c_w_scl(idx, 1);
	softi2c_w_sda(idx, 1);
}
void softi2c_sendbyte(uint8_t idx, uint8_t byte)
{
	uint8_t i;
	for(i=0; i<8; i++)
	{
		softi2c_w_sda(idx, byte & (0x80 >> i));
		softi2c_w_scl(idx, 1);
		softi2c_w_scl(idx, 0);
	}
}

uint8_t softi2c_receivebyte(uint8_t idx)
{
	uint8_t i,byte = 0x00;
	softi2c_w_sda(idx, 1);
	
	for(i=0; i<8; i++)
	{
		softi2c_w_scl(idx, 1);
		if(softi2c_r_sda(idx) == 1)
		{
			byte |= (0x80 >> i);
		}
		softi2c_w_scl(idx, 0);
	}
	return byte;
}

void softi2c_sendack(uint8_t idx, uint8_t ackbit)
{
	softi2c_w_sda(idx, ackbit);
	softi2c_w_scl(idx, 1);
	softi2c_w_scl(idx, 0);
}

uint8_t softi2c_receiveack(uint8_t idx)
{
	uint8_t ackbyte;
	softi2c_w_sda(idx, 1);
	softi2c_w_scl(idx, 1);
	
	ackbyte = softi2c_r_sda(idx);
	softi2c_w_scl(idx, 0);
	return ackbyte;
}
