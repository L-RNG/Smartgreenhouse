#ifndef __actuator_H
#define __actuator_H

#include <stdint.h>

#define LED_PIN					GPIO_PIN_1
#define FAN_PIN					GPIO_PIN_13
#define BEEP_PIN				GPIO_PIN_12
#define WATERPUMP_PIN			GPIO_PIN_14

void actuator_Init(void);
void LED_ON(void);
void LED_OFF(void);
void Led_Toggle(void);
void FAN_ON(void);
void FAN_OFF(void);
void BEEP_ON(void);
void BEEP_OFF(void);
void Pump_ON(void);
void Pump_OFF(void);
#endif
