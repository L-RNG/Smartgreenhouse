#include "gpio.h"
#include "softspi.h"

void softspi_Init(void)
{
	HAL_GPIO_WritePin(GPIOA,soft_spi_CS_Pin,GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOB,soft_spi_SCL_Pin,GPIO_PIN_RESET);
}

void softspi_start(void)
{
	HAL_GPIO_WritePin(GPIOA,soft_spi_CS_Pin,GPIO_PIN_RESET);
}

void softspi_stop(void)
{
	HAL_GPIO_WritePin(GPIOA,soft_spi_CS_Pin,GPIO_PIN_SET);
}

void softspi_SwapByte(uint8_t TxData)
{
	uint8_t i;
	
	for(i = 0; i<8; i++)
	{
		if(TxData & (0x80 >> i))
		{
			HAL_GPIO_WritePin(GPIOB,soft_spi_SDA_MOSI_Pin,GPIO_PIN_SET);
		}else{
			HAL_GPIO_WritePin(GPIOB,soft_spi_SDA_MOSI_Pin,GPIO_PIN_RESET);
		}
		HAL_GPIO_WritePin(GPIOB,soft_spi_SCL_Pin,GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOB,soft_spi_SCL_Pin,GPIO_PIN_RESET);
	}
}

