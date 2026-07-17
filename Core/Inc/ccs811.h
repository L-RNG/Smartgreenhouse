#ifndef __ccs811_H
#define __ccs811_H

#include "main.h"

#define CCS811_HW_ID   			0x20  //硬件ID 0x81
#define CCS811_STATUS   		0x00  //状态寄存器
#define CCS811_MEAS_MODE  		0x01  //测量模式和条件寄存器
#define CCS811_ALG_RESULT_DATA  0x02  //读取eCO2跟TVOC的值
#define CCS811_APP_START   		0xF4  //切换应用模式
#define CCS811_SW_RESET   		0xFF  //重置

#define CCS811_I2C_ADDR			0x5A << 1 //手册上是7位，但I2C要求数据位是8位所以左移一位
#define CCS811_DRIVE_MODE_1S	0x10  //每一秒测量一次

#define CCS811_STATUS_ERROR			(1 << 0) 	//0x01
#define CCS811_STATUS_DATA_READY    (1 << 3)	//0x08
#define CCS811_STATUS_APP_VALID		(1 << 4)	//0x10
#define CCS811_STATUS_FW_MODE		(1 << 7)	//0x80


void ccs811_Init(void);
uint8_t ccs811_GetData(uint16_t *eco2, uint16_t *tvoc);
uint8_t ccs811_ReadID(void);
uint8_t ccs811_ReadStatusReg(void);

#endif
