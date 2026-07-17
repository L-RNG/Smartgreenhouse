#include "softi2c.h"
#include "ccs811.h"
#include "gpio.h"

void ccs811_Reset(void)
{
	uint8_t i,reset_data[4] = {0x11,0xE5,0x72,0x8A};
	//复位
	softi2c_start(2);
	softi2c_sendbyte(2,CCS811_I2C_ADDR);
	softi2c_receiveack(2);
	softi2c_sendbyte(2,0xFF);
	softi2c_receiveack(2);
	for(i=0; i<4; i++)
	{
		softi2c_sendbyte(2,reset_data[i]);
		softi2c_receiveack(2);
	}
	
	softi2c_stop(2);
}

uint8_t ccs811_ReadID(void)
{
	//读ID 软件iic读id步骤 写—重复起始—读
	uint8_t R_ID,R = 0x01;
	softi2c_start(2);
	softi2c_sendbyte(2,CCS811_I2C_ADDR);
	softi2c_receiveack(2);
	softi2c_sendbyte(2,0x20);
	softi2c_receiveack(2);
	softi2c_start(2);
	softi2c_sendbyte(2,CCS811_I2C_ADDR | R);
	softi2c_receiveack(2);
	R_ID = softi2c_receivebyte(2);
	
	softi2c_sendack(2,1);
	softi2c_stop(2);
	
	return R_ID;
}

uint8_t ccs811_ReadStatusReg(void)
{
	uint8_t buf;
	softi2c_start(2);
	softi2c_sendbyte(2,CCS811_I2C_ADDR);
	softi2c_receiveack(2);
	softi2c_sendbyte(2,CCS811_STATUS);
	softi2c_receiveack(2);
	softi2c_start(2);
	softi2c_sendbyte(2,CCS811_I2C_ADDR | 0x01);
	softi2c_receiveack(2);
	
	buf = softi2c_receivebyte(2);
	
	softi2c_sendack(2,1);
	softi2c_stop(2);
	return buf;
}

void ccs811_AppStart(void)
{
	//启动APP
	softi2c_start(2);
	softi2c_sendbyte(2,CCS811_I2C_ADDR);
	softi2c_receiveack(2);
	softi2c_sendbyte(2,CCS811_APP_START);
	softi2c_receiveack(2);

	
	softi2c_stop(2);
}


void ccs811_MeasMode(void)
{
	//开启测量模式
	softi2c_start(2);
	softi2c_sendbyte(2,CCS811_I2C_ADDR);
	softi2c_receiveack(2);
	softi2c_sendbyte(2,CCS811_MEAS_MODE);
	softi2c_receiveack(2);
	
	softi2c_sendbyte(2,CCS811_DRIVE_MODE_1S);
	softi2c_receiveack(2);
	
	
	softi2c_stop(2);
}


void ccs811_Init(void)
{
	
	//上电延迟300ms避免单片机上电太快，CCS811没反应过来时序对不上
	HAL_Delay(300);
	
	//拉低nWake
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_5,GPIO_PIN_RESET);
	HAL_Delay(10);
	
	ccs811_Reset();
	HAL_Delay(100);
	
	ccs811_ReadID();
	uint8_t status = ccs811_ReadStatusReg();
	if((status & CCS811_STATUS_APP_VALID) == 0)
	{
		return;
	}
	
	HAL_Delay(20);
	ccs811_AppStart();
	HAL_Delay(100);
	
	ccs811_MeasMode();
	HAL_Delay(100);
}

uint8_t ccs811_GetData(uint16_t *eco2, uint16_t *tvoc)
{
    uint8_t buf[4],i,R = 0x01;
	uint8_t status = ccs811_ReadStatusReg();
	//读取状态寄存器，判断是否为1，1表示有新数据
	if((status & CCS811_STATUS_DATA_READY)==0)
	{
		return 0;
	}

	softi2c_start(2);
	softi2c_sendbyte(2,CCS811_I2C_ADDR);
	softi2c_receiveack(2);
	softi2c_sendbyte(2,CCS811_ALG_RESULT_DATA);
	softi2c_receiveack(2);
	softi2c_start(2);
	softi2c_sendbyte(2,CCS811_I2C_ADDR | R);
	softi2c_receiveack(2);
	
	
	for(i=0; i<4; i++)
	{
		buf[i] = softi2c_receivebyte(2);
		if(i < 3)
		{
			softi2c_sendack(2,0);
		}else{
			softi2c_sendack(2,1);
		}
	}
    
	softi2c_stop(2);

    *eco2 = (buf[0] << 8) | buf[1];
    *tvoc = (buf[2] << 8) | buf[3];
    return 1;
}
