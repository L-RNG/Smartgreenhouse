/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "bh1750.h"
#include "key.h"
#include "actuator.h"
#include "LCD.h"
#include "page.h"
#include "ccs811.h"
#include "Moisture.h"
#include "DHT11.h"
#include "usart.h"
#include "gizwits_product.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define BIT_SENSOR_CTRL    (1U << 0)
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
	typedef struct {
    // 传感器数据
    float temperature;
    float humidity;
    uint16_t lux;
    uint16_t co2;
    uint16_t tvoc;
    uint16_t soil;
} SensorData_t;
osMessageQueueId_t SensorMessageQueue;
// 共享变量结构体
typedef struct {
    // 传感器数据
    float temperature;
    float humidity;
    uint16_t lux;
    uint16_t co2;
    uint16_t tvoc;
    uint16_t soil;
    // 阈值配置
    uint16_t temp_th;
    uint16_t humi_th;
    uint16_t soil_th;
    uint16_t light_th;
    uint16_t co2_th;
    // 状态控制
    uint8_t now_page;
    uint8_t select;
    uint8_t mode;
    uint8_t led_state;
    uint8_t beep_state;
    uint8_t fan_state;
    uint8_t pump_state;
	uint8_t old_mode;
} SharedData_t;

// 共享变量初始化
SharedData_t sharedData = {
    .temp_th = 30, .humi_th = 60, .soil_th = 50, .light_th = 200, .co2_th = 800,
    .now_page = 1, .select = 1, .mode = 0
};

// 互斥锁句柄（保护共享变量）
osMutexId_t dataMutexHandle;
//事件标志组句柄
osEventFlagsId_t EventFlagHandle;

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for LcdTask */
osThreadId_t LcdTaskHandle;
const osThreadAttr_t LcdTask_attributes = {
  .name = "LcdTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for KeyTask */
osThreadId_t KeyTaskHandle;
const osThreadAttr_t KeyTask_attributes = {
  .name = "KeyTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityHigh7,
};
/* Definitions for SensorTask */
osThreadId_t SensorTaskHandle;
const osThreadAttr_t SensorTask_attributes = {
  .name = "SensorTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal5,
};
/* Definitions for CtrlTask */
osThreadId_t CtrlTaskHandle;
const osThreadAttr_t CtrlTask_attributes = {
  .name = "CtrlTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityHigh3,
};
/* Definitions for WifiTask */
osThreadId_t WifiTaskHandle;
const osThreadAttr_t WifiTask_attributes = {
  .name = "WifiTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal3,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StartLcdTask(void *argument);
void StartKeyTask(void *argument);
void StartSensorTask(void *argument);
void StartCtrlTask(void *argument);
void StartWifiTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */
void userSetModeFromCloud(uint8_t mode)
{
  osMutexAcquire(dataMutexHandle, osWaitForever);
  sharedData.mode = mode;
  currentDataPoint.valuemode = mode;
  if (mode == 0)
  {
    sharedData.led_state = 0;
    sharedData.fan_state = 0;
    sharedData.pump_state = 0;
    LED_OFF();
    FAN_OFF();
    Pump_OFF();
    BEEP_OFF();
  }
  osMutexRelease(dataMutexHandle);
}
/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
	osMutexAttr_t dataMutexAttr = {
	.name = "dataMutex"
	};
	dataMutexHandle = osMutexNew(&dataMutexAttr);
	if (dataMutexHandle == NULL) {
	  Error_Handler(); // 互斥锁创建失败处理
	}
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
	const osMessageQueueAttr_t osMessageQueueAttr = {
		.name = "SensorQueue",
	};
	SensorMessageQueue = osMessageQueueNew(20, sizeof(SensorData_t),&osMessageQueueAttr);
	if(SensorMessageQueue != NULL)
	{
		
	}
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of LcdTask */
  LcdTaskHandle = osThreadNew(StartLcdTask, NULL, &LcdTask_attributes);

  /* creation of KeyTask */
  KeyTaskHandle = osThreadNew(StartKeyTask, NULL, &KeyTask_attributes);

  /* creation of SensorTask */
  SensorTaskHandle = osThreadNew(StartSensorTask, NULL, &SensorTask_attributes);

  /* creation of CtrlTask */
  CtrlTaskHandle = osThreadNew(StartCtrlTask, NULL, &CtrlTask_attributes);

  /* creation of WifiTask */
  WifiTaskHandle = osThreadNew(StartWifiTask, NULL, &WifiTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  const osEventFlagsAttr_t osEventFlagsAttr = {
	.name = "EventFlag",
  };
  EventFlagHandle = osEventFlagsNew(&osEventFlagsAttr);
  if(EventFlagHandle == NULL)
  {
	  printf("事件标志组未创建");
  }
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
	  
	  osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartLcdTask */
/**
* @brief Function implementing the LcdTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartLcdTask */
void StartLcdTask(void *argument)
{
  /* USER CODE BEGIN StartLcdTask */
  /* Infinite loop */
  LCD_Clear(WHITE);
  Page1_Sensor();
 static SensorData_t rxBuf;
  osStatus_t mqSta;
	
  for(;;)
  {
   mqSta = osMessageQueueGet(SensorMessageQueue,&rxBuf,	NULL,osWaitForever);
	  if(mqSta == osOK)
	  {
		  printf("温度:%.f,湿度:%.f,CO2:%d,土壤:%d,光照:%d\r\n",
		  rxBuf.temperature,
		  rxBuf.humidity,
		  rxBuf.co2,
		  rxBuf.soil,
		  rxBuf.lux);
	  }
    // 页面1：传感器数据
    if(sharedData.now_page == 1)
    {
      LCD_ShowNum(68, 20, rxBuf.temperature, BLACK, WHITE);
      LCD_ShowNum(68, 40, rxBuf.humidity, BLACK, WHITE);
      LCD_ShowNum(68, 60, rxBuf.soil, BLACK, WHITE);
      LCD_ShowNum(68, 80, rxBuf.lux, BLACK, WHITE);
      LCD_ShowNum(68, 100, rxBuf.co2, BLACK, WHITE);
    }
	osMutexAcquire(dataMutexHandle, osWaitForever);
    // 页面2：阈值设置
    if(sharedData.now_page == 2)
    {
      Show_Cursor(sharedData.select);
      LCD_ShowNum(76,20, sharedData.temp_th, BLACK,WHITE);
      LCD_ShowNum(76,40, sharedData.humi_th, BLACK,WHITE);
      LCD_ShowNum(76,60, sharedData.soil_th, BLACK,WHITE);
      LCD_ShowNum(76,80, sharedData.light_th, BLACK,WHITE);
      LCD_ShowNum(76,100, sharedData.co2_th,  BLACK,WHITE);
    }
    // 页面3：执行器状态
    else if(sharedData.now_page == 3)
    {
      LCD_ShowString(53, 20, sharedData.led_state ? "开":"关",BLACK,WHITE);
      LCD_ShowString(53, 40, sharedData.fan_state ? "开":"关",BLACK,WHITE);
      LCD_ShowString(53, 60, sharedData.pump_state ? "开":"关",BLACK,WHITE);
    }

    // 显示手动/自动模式
    if(sharedData.mode == 0)
    {
      LCD_ShowString(25, 128, "手动", BLUE, WHITE);
      LCD_ShowString(70, 128, "自动", BLACK, WHITE);
    }
    else
    {
      LCD_ShowString(70, 128, "自动", BLUE, WHITE);
      LCD_ShowString(25, 128, "手动", BLACK, WHITE);
    }

    osMutexRelease(dataMutexHandle);
    osDelay(200); // 200ms刷新一次屏幕
  }
  /* USER CODE END StartLcdTask */
}

/* USER CODE BEGIN Header_StartKeyTask */
/**
* @brief Function implementing the KeyTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartKeyTask */
void StartKeyTask(void *argument)
{
  /* USER CODE BEGIN StartKeyTask */
  /* Infinite loop */
  uint8_t KeyNum = 0;
  for(;;)
  {
    KeyNum = Key_GetNum();
    if(KeyNum != 0)
    {
      osMutexAcquire(dataMutexHandle, osWaitForever);

      // 页面切换 Key1
      if(KeyNum == 1)
      {
        sharedData.now_page++;
        if(sharedData.now_page > 3)
          sharedData.now_page = 1;

        if(sharedData.now_page == 1) Page1_Sensor();
        if(sharedData.now_page == 2) Page2_Setup();
        if(sharedData.now_page == 3) Page3_Control();
      }
      // 手动/自动模式切换 Key5
      else if(KeyNum == 5)
      {
		sharedData.old_mode = sharedData.mode;
        sharedData.mode = !sharedData.mode;
        currentDataPoint.valuemode = sharedData.mode;

      }
	  if(sharedData.old_mode == 1 && sharedData.mode == 0)
	  {
		sharedData.led_state = 0;
		sharedData.fan_state = 0;
		sharedData.pump_state = 0;
		// 同步关闭硬件
		LED_OFF();
		FAN_OFF();
		Pump_OFF();
	  }

      // 阈值选择 Key2
      if(sharedData.now_page == 2 && KeyNum == 2)
      {
        sharedData.select ++;
        if(sharedData.select > 5)
          sharedData.select = 1;
      }
      // 阈值 + Key4
      if(sharedData.now_page == 2 && KeyNum == 4)
      {
        switch(sharedData.select)
        {
          case 1: sharedData.temp_th++; break;
          case 2: sharedData.humi_th++; break;
          case 3: sharedData.soil_th++; break;
          case 4: sharedData.light_th += 50; break;
          case 5: sharedData.co2_th += 100; break;
        }
      }
      // 阈值 - Key3
      if(sharedData.now_page == 2 && KeyNum == 3)
      {
        switch(sharedData.select)
        {
          case 1: sharedData.temp_th--; break;
          case 2: sharedData.humi_th--; break;
          case 3: sharedData.soil_th--; break;
          case 4: sharedData.light_th -= 50; break;
          case 5: sharedData.co2_th -= 100; break;
        }
      }

      // 手动模式 执行器控制
      if(sharedData.now_page == 3 && sharedData.mode == 0)
      {
        switch(KeyNum)
        {
          case 2:
            sharedData.led_state  = !sharedData.led_state;
            if(sharedData.led_state) LED_ON(); else LED_OFF();
            break;
          case 3:
            sharedData.fan_state  = !sharedData.fan_state;
            if(sharedData.fan_state) FAN_ON(); else FAN_OFF();
            break;
          case 4:
            sharedData.pump_state = !sharedData.pump_state;
            if(sharedData.pump_state) Pump_ON(); else Pump_OFF();
            break;
          default: break;
        }
      }

      osMutexRelease(dataMutexHandle);
      osDelay(20); // 按键消抖，hal_delay被freertos所接管需重新进行一次软件消抖osdelay
    }
    osDelay(10);
  }
  /* USER CODE END StartKeyTask */
}

/* USER CODE BEGIN Header_StartSensorTask */
/**
* @brief Function implementing the SensorTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartSensorTask */
void StartSensorTask(void *argument)
{
  /* USER CODE BEGIN StartSensorTask */
  uint16_t soil_adc_value = 0;
  uint16_t lux, co2, tvoc, soil;
  DHT11_Data_TypeDef dht11_data;
  float temperature = 0, humidity = 0;
 static SensorData_t sendBuf;
  osStatus_t mqSta;
//	char msg[500];
  for(;;)
  {
    // 采集传感器
    DHT11_ReadData(&dht11_data);
    temperature = DHT11_GetTemperature(&dht11_data);
    humidity    = DHT11_GetHumidity(&dht11_data);

    BH1750_ReadLux(&lux);
    ccs811_GetData(&co2, &tvoc);
	  printf("二氧化碳:%dppm, 乙醇=%d ppb\r\n", co2, tvoc);
	  
    soil_adc_value = Read_ADC();
    soil = Moisture_GetValue(soil_adc_value);

    // 加锁更新共享数据
    sendBuf.temperature = temperature;
    sendBuf.humidity    = humidity;
    sendBuf.lux          = lux;
    sendBuf.co2          = co2;
    sendBuf.tvoc         = tvoc;
    sendBuf.soil         = soil;
	mqSta = osMessageQueuePut(SensorMessageQueue,&sendBuf,0U,0U);
	  if(mqSta != osOK)
	  {
		  printf("队列满，不可入队");
	  }
	osMutexAcquire(dataMutexHandle, osWaitForever);
	sharedData.temperature = temperature;
	sharedData.humidity    = humidity;
	sharedData.lux         = lux;
	sharedData.co2         = co2;
	sharedData.soil        = soil;
	osMutexRelease(dataMutexHandle);
	  
	osEventFlagsSet(EventFlagHandle, BIT_SENSOR_CTRL);  //由传感器方发出采集信号，将BIT_SENSOR_CTRL置1
    osDelay(1000); // 1秒采集一次
  }
  /* USER CODE END StartSensorTask */
}

/* USER CODE BEGIN Header_StartCtrlTask */
/**
* @brief Function implementing the CtrlTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartCtrlTask */
void StartCtrlTask(void *argument)
{
  /* USER CODE BEGIN StartCtrlTask */
  /* Infinite loop */
	uint32_t flags;
	SharedData_t tempShare;

  for(;;)
  {
	  //逻辑控制方负责接收传感器采集发出的BIT_SENSOR_CTRL置1的信号，执行相应操作如：开灯
	flags = osEventFlagsWait(EventFlagHandle,BIT_SENSOR_CTRL,osFlagsWaitAny, osWaitForever);
	  if(flags & BIT_SENSOR_CTRL)
	  {
		  printf("传感器采集标志触发");
	  }
    osMutexAcquire(dataMutexHandle, osWaitForever);
	memcpy(&tempShare,&sharedData,sizeof(SharedData_t));
	osMutexRelease(dataMutexHandle);
	  
    if(tempShare.mode == 1) // 自动模式
    {
      // 光照控制LED
      if(tempShare.lux < tempShare.light_th)
      {
        LED_ON();
        tempShare.led_state = 1;
      }
      else
      {
        LED_OFF();
        tempShare.led_state = 0;
      }
      // CO2控制蜂鸣器
      if(tempShare.co2 > tempShare.co2_th)
      {
        BEEP_ON();
        tempShare.beep_state = 1;
      }
      else
      {
        BEEP_OFF();
        tempShare.beep_state = 0;
      }
      // 温度控制风扇
      if(tempShare.temperature > tempShare.temp_th)
      {
        FAN_ON();
        tempShare.fan_state = 1;
      }
      else
      {
        FAN_OFF();
        tempShare.fan_state = 0;
      }
      // 土壤湿度控制水泵
      if(tempShare.soil < tempShare.soil_th)
      {
        Pump_ON();
        tempShare.pump_state = 1;
      }
      else
      {
        Pump_OFF();
        tempShare.pump_state = 0;
      }
	  //将更新数据上传回云端
	  osMutexAcquire(dataMutexHandle,osWaitForever);
	  sharedData.beep_state = tempShare.beep_state;
	  sharedData.fan_state = tempShare.fan_state;
	  sharedData.led_state = tempShare.led_state;
	  sharedData.pump_state = tempShare.pump_state;
	  osMutexRelease(dataMutexHandle);
    }
  }
  
  /* USER CODE END StartCtrlTask */
}

/* USER CODE BEGIN Header_StartWifiTask */
/**
* @brief Function implementing the WifiTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartWifiTask */
void StartWifiTask(void *argument)
{
  /* USER CODE BEGIN StartWifiTask */
  /* Infinite loop */
  for(;;)
  {
    osMutexAcquire(dataMutexHandle, osWaitForever);

    // 填充机智云数据点
    currentDataPoint.valuetemperature = sharedData.temperature;
    currentDataPoint.valuehumidity    = sharedData.humidity;
    currentDataPoint.valuesoil         = sharedData.soil;
    currentDataPoint.valueco2          = sharedData.co2;
    currentDataPoint.valuelux          = sharedData.lux;
    currentDataPoint.valuemode         = sharedData.mode;

    osMutexRelease(dataMutexHandle);

    gizwitsHandle((dataPoint_t *)&currentDataPoint);
    osDelay(100);
  }
  /* USER CODE END StartWifiTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

