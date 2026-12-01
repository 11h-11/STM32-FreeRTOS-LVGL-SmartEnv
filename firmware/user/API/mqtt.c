#include "mqtt.h"
#include "esp.h"
#include "uart1.h"
#include "delay.h"
#include "string.h"
#include "stdio.h"
#include "stdlib.h"
#include "dht.h"
#include "kqm.h"
#include "MQTTPacket.h"
#include "FreeRTOS.h"
#include "task.h"
#include "gui_guider.h"
#include "main.h"

// 引入其它传感器变量
extern uint16_t ADC_DMA_SMOKE_VALUE;
extern float BH1750_Lux_Value;



void MQTT_Publish(void)
{
	MQTTString topicString = MQTTString_initializer;	
	int len = 0;	
	char payload[300] = {0};   
	
	// 如果报错找不到 guider_ui，请确保该文件顶部有:
// #include "gui_guider.h"
// extern lv_ui guider_ui;

	snprintf(payload, sizeof(payload),
"{\
	\"id\": \"123\",\
	\"version\": \"1.0\",\
	\"params\": {\
		\"temp\": {\"value\": %.1f},\
		\"hum\": {\"value\": %d},\
		\"smoke\": {\"value\": %d},\
		\"light\": {\"value\": %.1f},\
		\"VOC\": {\"value\": %.1f},\
		\"CO2\": {\"value\": %d},\
		\"Switch_LED\": {\"value\": %d},\
		\"Switch_2\": {\"value\": %d}\
	}\
}", Dht.Tem, Dht.Hum, ADC_DMA_SMOKE_VALUE, BH1750_Lux_Value, Sensor.VOC, Sensor.CO2,
    lv_switch_get_state(guider_ui.screen_switch_light1) ? 1 : 0,      // 获取灯光开关状态
    lv_switch_get_state(guider_ui.screen_switch_nightlight) ? 1 : 0); // 获取夜灯开关状态

	int payloadlen = strlen(payload);	  
	if(payloadlen >= sizeof(payload)-1)
	{
		printf("检查有效载荷数组是否越界\r\n");
		return;
	}
	
	char dynamic_topic[100];
    // 动态拼接发布 Topic
    sprintf(dynamic_topic, "$sys/%s/%s/thing/property/post", Dev_Cfg.MQTT_UserName, Dev_Cfg.MQTT_ClientID);
    topicString.cstring = dynamic_topic;	
	
	len = MQTTSerialize_publish(Esp.S_Buff, ESP_S_Buff_Length, 0, 0, 0, 0, topicString, (unsigned char*)payload, payloadlen);
	if(len<=0)
	{
		printf("发布报文打包失败\r\n");
		return;
	}
	
	ESP_Clear_R_Buff();  
	UART1_SendBuff(Esp.S_Buff,len);  
	ESP_SendBuff(Esp.S_Buff,len);  
}

void MQTT_Connect(void)
{
	uint16_t time_out=0;
	int len = 0;  
	MQTTPacket_connectData data = MQTTPacket_connectData_initializer;	
	
	// 【注意】：请确保你在其他地方定义的这三个变量字符串和你发我的一模一样
	// ClientID = "YOUR_DEVICE_NAME"
	// UserName = "YOUR_PRODUCT_ID"
	// PassWord = "YOUR_ONENET_TOKEN"
//	data.clientID.cstring = ClientID;   
//	data.keepAliveInterval = 120;     // 保持连接心跳时间
//	data.cleansession = 1;            // 清理旧会话
//	data.username.cstring = UserName;   
//	data.password.cstring = PassWord;	 
	data.clientID.cstring = Dev_Cfg.MQTT_ClientID;   
    data.keepAliveInterval = 120;
    data.cleansession = 1; 
    data.username.cstring = Dev_Cfg.MQTT_UserName;   
    data.password.cstring = Dev_Cfg.MQTT_PassWord;
	
	len = MQTTSerialize_connect(Esp.S_Buff, ESP_S_Buff_Length, &data);	
	if(len<=0)
	{
		printf("连接报文打包失败\r\n");
		return;
	}
	
	ESP_Clear_R_Buff();  
	UART1_SendBuff(Esp.S_Buff,len);  
	ESP_SendBuff(Esp.S_Buff,len);  
	
	time_out=2000;
	while(time_out--)
	{
		vTaskDelay(1); // 必须替换为系统延时，防止 FreeRTOS 卡死
		if(Esp.R_Buff[0]==0x20 && Esp.R_Buff[1]==0x02 && Esp.R_Buff[2]==0x00 && Esp.R_Buff[3]==0x00)
		{
			printf("=================================\r\n");
			printf("MQTT 登录 OneNET 成功！\r\n");
			printf("=================================\r\n");
			// 【关键修改 1】：状态必须切换到 4，才能去执行下一步的订阅！
			NET_State = 4; 
			return;
		}
	}
	printf("未收到正确的连接确认报文\r\n");
	return;
}

void MQTT_Subscribe(void)
{
	uint16_t time_out=0;
	int len = 0;	
	int msgid = 1;	  
	int req_qos = 0;	 
	MQTTString topicString = MQTTString_initializer;	
	
	char dynamic_topic[100];
    // 动态拼接订阅 Topic
    sprintf(dynamic_topic, "$sys/%s/%s/thing/property/set", Dev_Cfg.MQTT_UserName, Dev_Cfg.MQTT_ClientID);
    topicString.cstring = dynamic_topic;	  
	
	len = MQTTSerialize_subscribe(Esp.S_Buff, ESP_S_Buff_Length, 0, msgid, 1, &topicString, &req_qos);
	if(len<=0)
	{
		printf("订阅报文打包失败\r\n");
		return;
	}
	
	ESP_Clear_R_Buff();  
	UART1_SendBuff(Esp.S_Buff,len);  
	ESP_SendBuff(Esp.S_Buff,len);  
	
	time_out=2000;
	while(time_out--)
	{
		vTaskDelay(1); 
		// 【关键修改 3】：放宽长度校验条件，只要收到 90 03 就代表订阅成功
		if(Esp.R_Buff[0]==0x90 && Esp.R_Buff[1]==0x03)
		{
			printf("=================================\r\n");
			printf("MQTT 订阅下行属性主题成功！\r\n");
			printf("=================================\r\n");
			// 【关键修改 4】：状态必须切换到 5，进入解析与数据上传的死循环！
			NET_State = 5; 
			return;
		}
	}
	printf("未收到正确的订阅确认报文\r\n");
	return;
}

// 新增：回复云平台下发的设置指令
void MQTT_Set_Reply(char* msg_id)
{
	MQTTString topicString = MQTTString_initializer;
	int len = 0;
	char payload[128] = {0}; 

	// 组装平台要求的回应格式
	snprintf(payload, sizeof(payload), "{\"id\": \"%s\",\"code\": 200,\"msg\": \"success\"}", msg_id);
	int payloadlen = strlen(payload);

	char dynamic_topic[100];
    sprintf(dynamic_topic, "$sys/%s/%s/thing/property/set_reply", Dev_Cfg.MQTT_UserName, Dev_Cfg.MQTT_ClientID);
    topicString.cstring = dynamic_topic;
	
	len = MQTTSerialize_publish(Esp.S_Buff, ESP_S_Buff_Length, 0, 0, 0, 0, topicString, (unsigned char*)payload, payloadlen);

	if(len > 0)
	{
		ESP_SendBuff(Esp.S_Buff, len);
		printf("回复属性设置确认: %s\r\n", payload);
	}
}
