#ifndef __sotfi2c_H
#define __sotfi2c_H

#include "main.h"


void softi2c_Init(void);
void softi2c_start(uint8_t idx);
void softi2c_stop(uint8_t idx);
void softi2c_sendbyte(uint8_t idx, uint8_t byte);
uint8_t softi2c_receivebyte(uint8_t idx);
void softi2c_sendack(uint8_t idx, uint8_t ackbit);
uint8_t softi2c_receiveack(uint8_t idx);

#endif
