#ifndef __MQTT_H_
#define __MQTT_H_

#include "stm32f10x.h"

// 替换为你刚刚提供的 OneNET 平台三要素
#define ClientID        "YOUR_DEVICE_NAME"
#define UserName        "YOUR_PRODUCT_ID"
#define PassWord        "YOUR_ONENET_TOKEN"

// 替换为标准物模型的主题
#define Pub_Topic_Post      "$sys/YOUR_PRODUCT_ID/YOUR_DEVICE_NAME/thing/property/post"
#define Sub_Topic_Post      "$sys/YOUR_PRODUCT_ID/YOUR_DEVICE_NAME/thing/property/set"
#define Pub_Topic_Set_Reply "$sys/YOUR_PRODUCT_ID/YOUR_DEVICE_NAME/thing/property/set_reply"

extern uint8_t NET_State; // 声明外部网络状态变量

void MQTT_Connect(void);
void MQTT_Publish(void);
void MQTT_Subscribe(void);
void MQTT_Set_Reply(char* msg_id); // 新增下发响应函数

#endif
