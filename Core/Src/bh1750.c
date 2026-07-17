#include "bh1750.h"
#include "softi2c.h"
#include "main.h"

/**
 * @brief  BH1750 初始化（软件I2C版）
 * @retval 0:成功  1:失败
 */
uint8_t BH1750_Init(void)
{
    // 先初始化软件I2C
    softi2c_Init();

    // 步骤1：发送断电指令
    softi2c_start(1);                // I2C起始信号
    softi2c_sendbyte(1,BHAddWrite);   // 发送写地址
    if(softi2c_receiveack(1) != 0)   // 等待从机应答
    {
        softi2c_stop(1);
        return 1;                   // 应答失败返回错误
    }
    softi2c_sendbyte(1,BHPowDown);    // 发送断电指令
    if(softi2c_receiveack(1) != 0)
    {
        softi2c_stop(1);
        return 1;
    }
    softi2c_stop(1);                 // I2C停止信号
    HAL_Delay(10);                  // 短延时确保指令生效

    // 步骤2：发送上电指令
    softi2c_start(1);
    softi2c_sendbyte(1,BHAddWrite);
    if(softi2c_receiveack(1) != 0)
    {
        softi2c_stop(1);
        return 1;
    }
    softi2c_sendbyte(1,BHPowOn);
    if(softi2c_receiveack(1) != 0)
    {
        softi2c_stop(1);
        return 1;
    }
    softi2c_stop(1);
    HAL_Delay(10);

    // 步骤3：设置高分辨率模式1（BHModeH1）
    softi2c_start(1);
    softi2c_sendbyte(1,BHAddWrite);
    if(softi2c_receiveack(1) != 0)
    {
        softi2c_stop(1);
        return 1;
    }
    softi2c_sendbyte(1,BHModeH1);
    if(softi2c_receiveack(1) != 0)
    {
        softi2c_stop(1);
        return 1;
    }
    softi2c_stop(1);
    HAL_Delay(120);  // 高分辨率模式需要等待120ms
    
    return 0; // 初始化成功
}

/**
 * @brief  读取BH1750光照值（软件I2C版）
 * @param  lux: 存储光照值的指针
 * @retval 0:成功  1:失败
 */
uint8_t BH1750_ReadLux(uint16_t *lux)
{
    uint8_t Data[2] = {0};
    uint16_t raw_data;

    // 步骤1：发送读地址，读取2字节数据
    softi2c_start(1);
    softi2c_sendbyte(1,BHAddRead);    // 发送读地址
    if(softi2c_receiveack(1) != 0)
    {
        softi2c_stop(1);
        *lux = 0;
        return 1;
    }

    // 读取第一个字节（高8位），发送ACK
    Data[0] = softi2c_receivebyte(1);
    softi2c_sendack(1,0);  // 继续接收，发送应答

    // 读取第二个字节（低8位），发送NACK
    Data[1] = softi2c_receivebyte(1);
    softi2c_sendack(1,1);  // 接收完成，发送非应答

    softi2c_stop(1);      // 停止信号

    // 计算光照值
    raw_data = (Data[0] << 8) | Data[1];
    *lux = (raw_data * 5) / 6;  // 转换为实际光照值（整数）

    return 0; // 读取成功
}
