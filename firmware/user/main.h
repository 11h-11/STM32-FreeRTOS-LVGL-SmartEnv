#ifndef __MAIN_H_
#define __MAIN_H_

#include "stm32f10x.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "event_groups.h"

#define USE_STD_LIB   1 //0寄存器编程  1库函数编程

#define CFG_FLASH_ADDR 0x010000 // 挪到这里，作为 Flash 存放首地址
// 定义系统配置结构体
typedef struct {
    uint16_t ConfigFlag;      // 标志位：0x55AA 表示已经配网
    char WIFI_SSID[32];       // WiFi名称
    char WIFI_PWD[64];        // WiFi密码
    char MQTT_ClientID[32];   // OneNET 设备名称
    char MQTT_UserName[32];   // OneNET 产品ID
    char MQTT_PassWord[128];  // OneNET 鉴权密码
} Device_Config_t;

extern Device_Config_t Dev_Cfg;


extern const unsigned char gImage_pic[24576];

extern TaskHandle_t xHandle_LED1;   //LED1任务句柄
extern TaskHandle_t xHandle_KEY;   //KEY任务句柄


#define SU03T_BIT_0	( 1 << 0 )

extern SemaphoreHandle_t xSemaphore_KQM;   
extern QueueHandle_t xQueue_KQM;
extern EventGroupHandle_t xCreatedEventGroup_SU03T;
extern SemaphoreHandle_t xSemaphore_Mutex_Printf;




void vNETTaskFunction(void * pvParameters);
void vSensorTaskCode( void * pvParameters );
void vTaskLED1Code( void * pvParameters );
void vTaskKEYCode( void * pvParameters );
void vTaskKQMCode( void * pvParameters );
void vTaskSU03TCode( void * pvParameters );  
void vLvglTaskFunction( void * pvParameters );     //接口的适配27
void vLvglTaskCode( void * pvParameters );
void vCallback1SFunction( TimerHandle_t xTimer );
#endif
