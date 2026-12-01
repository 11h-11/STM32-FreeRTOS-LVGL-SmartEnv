#ifndef __APP_H_
#define __APP_H_

#include "stm32f10x.h"


//0x000000-0x7FFFFF
#define PARA_W25_ADDR   0x7FF000  //W25Q64最后1个扇区

typedef struct
{
	uint8_t Name[15];
	uint8_t Pwd[15];
	uint8_t Cs;    //0  校验未通过   1 校验通过
}WIFI;  

extern WIFI Wifi;

void PARA_Init(void);

#endif

