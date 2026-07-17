#ifndef __bh1750_H
#define __bh1750_H

#include <stdint.h>

// BH1750 光照传感器 指令宏定义（完整注释版）
#define BHAddWrite     0x46      // I2C从机地址 + 写指令（主机向传感器写入数据）
#define BHAddRead      0x47      // I2C从机地址 + 读指令（主机从传感器读取数据）

#define BHPowDown      0x00      // 关机指令 / 掉电模式（低功耗，不测量）
#define BHPowOn        0x01      // 开机指令 / 上电模式（唤醒，等待测量指令）
#define BHReset        0x07      // 重置数据寄存器（仅上电模式有效，清除上次测量值）

// 连续测量模式（传感器持续自动测量，无需重复触发）
#define BHModeH1       0x10      // 连续高分辨率模式1  分辨率1lx   测量时间120ms
#define BHModeH2       0x11      // 连续高分辨率模式2  分辨率0.5lx 测量时间120ms（精度更高）
#define BHModeL        0x13      // 连续低分辨率模式  分辨率4lx    测量时间16ms（速度更快）

// 单次测量模式（测量一次后自动进入掉电模式，省电）
#define BHSigModeH     0x20      // 单次高分辨率模式1  分辨率1lx   测量后自动断电
#define BHSigModeH2    0x21      // 单次高分辨率模式2  分辨率0.5lx 测量后自动断电
#define BHSigModeL     0x23      // 单次低分辨率模式  分辨率4lx    测量后自动断电

uint8_t BH1750_Init(void);
uint8_t BH1750_ReadLux(uint16_t *lux);
#endif
