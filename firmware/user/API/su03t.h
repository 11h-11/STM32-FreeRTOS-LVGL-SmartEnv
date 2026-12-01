#ifndef __SU03T_H_
#define __SU03T_H_

#include "stm32f10x.h"


#define SU03T_R_Buff_Length  6
#define SU03T_S_Buff_Length  13

typedef struct
{
	uint8_t R_Buff[SU03T_R_Buff_Length];
	uint8_t S_Buff[SU03T_S_Buff_Length];	
	uint8_t R_Cnt;
	uint8_t R_Idle;
}SU03T;

// 串口发送消息最大长度
#define UART_SEND_MAX      32
#define UART_MSG_HEAD_LEN  2
#define UART_MSG_FOOT_LEN  2

// 串口发送消息号
#define U_MSG_PlayVoc      1
#define U_MSG_PlayCh2o      2
#define U_MSG_PlayCo2      3
#define U_MSG_PlayTime      4
// 串口发送消息号追加
#define U_MSG_PlayTemp   5
#define U_MSG_PlayHum    6
#define U_MSG_PlaySmoke  7

// 函数声明追加
void _uart_PlayTemp(int Temp);
void _uart_PlayHum(int Hum);
void _uart_PlaySmoke(int Smoke);
// 串口消息参数类型
typedef union {
  double d_double;
  int d_int;
  unsigned char d_ucs[8];
  char d_char;
  unsigned char d_uchar;
  unsigned long d_long;
  short d_short;
  float d_float;
}uart_param_t;



void SU03T_Config(void);
void SU03T_Handle(void);
// action: PlayVoc
void _uart_PlayVoc(double VOC);

// action: PlayCh2o
void _uart_PlayCh2o(double Ch20);

// action: PlayCo2
void _uart_PlayCo2(int CO2);

// action: PlayTime
void _uart_PlayTime(char Hour, char Min);

#endif
