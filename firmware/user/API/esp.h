#ifndef __ESP_H_
#define __ESP_H_

#include "stm32f10x.h"

#define ESP_R_Buff_Length  500
#define ESP_S_Buff_Length  512

typedef struct
{
	uint8_t R_Buff[ESP_R_Buff_Length];
	uint8_t S_Buff[ESP_S_Buff_Length];	
	uint16_t R_Cnt;
	uint8_t R_Idle;
}ESP;

extern ESP Esp;
extern uint8_t NET_State;//设备网络状态  0 未和服务器建立透传  1  已经和服务器建立透传
extern uint8_t NET_Step;//设备联网的步骤

void ESP_Config(void);
void ESP_SendBuff(uint8_t *Buff , uint16_t Length);
void ESP_SendStr(uint8_t *Str);
void ESP_Connect_NET(void);
void ESP_Clear_R_Buff(void);

void ESP_AP_Config_Mode(void);
void Time_Adjust2(void);
void ESP_Connetc_Time(void);
void ESP_Connect_Weather(void);

uint8_t ESP_SendCmd_CheckRes(uint8_t *Cmd,uint8_t *Buff,uint8_t *Res,uint16_t Time_out,uint8_t Flag);
#endif

