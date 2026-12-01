#ifndef __RTC_H_
#define __RTC_H_

#include "stm32f10x.h"

extern uint8_t Sencond_Flag;
extern struct tm Set_Time;  //待设置的时间结构体
extern uint32_t Set_Time_Cnt;   //待设置的时间
extern struct tm *Now_Time;   //当前时间结构体
extern uint32_t Now_Time_Cnt;   //当前时间戳

void RTC_Config(void);
void Time_Adjust(void);
#endif
