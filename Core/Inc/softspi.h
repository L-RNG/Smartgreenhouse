#ifndef __softspi_H
#define __softspi_H
#include <stdint.h>

#define soft_spi_SDA_MOSI_Pin			GPIO_PIN_10
#define soft_spi_SDA_MOSI_Port			GPIOB
#define soft_spi_SCL_Pin				GPIO_PIN_11
#define soft_spi_SCL_Port				GPIOB
#define soft_spi_CS_Pin					GPIO_PIN_5
#define soft_spi_CS_Port				GPIOA


void softspi_Init(void);
void softspi_start(void);
void softspi_stop(void);
void softspi_SwapByte(uint8_t TxData);
#endif
