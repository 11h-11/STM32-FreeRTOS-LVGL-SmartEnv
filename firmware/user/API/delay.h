#ifndef __DELAY_H_
#define __DELAY_H_

#include "stm32f10x.h"

extern uint16_t LED_Period[2];
extern uint16_t KEY_Period[2];
extern uint16_t ADC_Period[2];
extern uint16_t RGB_B_Period[2];
extern uint16_t DHT_Period[2];
extern uint16_t BH1750_Period[2];
extern uint16_t PUB_Period[2];

void Delay_us(uint16_t time);
void Delay_ms(uint16_t time);
void Delay_ms_systick(uint16_t time);
#endif
