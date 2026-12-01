#ifndef __DHT_H_
#define __DHT_H_

#include "stm32f10x.h"

typedef struct
{
	float Tem;
	uint8_t Hum;
}DHT;

extern DHT Dht;

void DHT_Config(void);
uint8_t DHT_Handle(void);

#endif
