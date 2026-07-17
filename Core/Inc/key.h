#ifndef __key_H
#define __key_H

#include <stdint.h>

#define	key1_PIN			GPIO_PIN_8
#define key1_GPIO_PORT		GPIOA
#define	key2_PIN			GPIO_PIN_12
#define key2_GPIO_PORT		GPIOA
#define	key3_PIN			GPIO_PIN_15
#define key3_GPIO_PORT		GPIOC
#define	key4_PIN			GPIO_PIN_14
#define key4_GPIO_PORT		GPIOC
#define	key5_PIN			GPIO_PIN_15
#define key5_GPIO_PORT		GPIOA


#define key1	HAL_GPIO_ReadPin(key1_GPIO_PORT,key1_PIN)
#define key2	HAL_GPIO_ReadPin(key2_GPIO_PORT,key2_PIN)
#define key3	HAL_GPIO_ReadPin(key3_GPIO_PORT,key3_PIN)
#define key4	HAL_GPIO_ReadPin(key4_GPIO_PORT,key4_PIN)
#define key5	HAL_GPIO_ReadPin(key5_GPIO_PORT,key5_PIN)

void key_Init(void);
uint8_t Key_GetNum(void);

#endif
