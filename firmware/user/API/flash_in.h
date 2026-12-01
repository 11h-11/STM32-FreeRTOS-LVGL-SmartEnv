#ifndef __FLASH_IN_
#define __FLASH_IN_

#include "stm32f10x.h"

void ST_FLASH_ProgramHalfWord(uint32_t Address, uint16_t Data);
void ST_FLASH_ErasePage(uint32_t Page_Address);
uint16_t ST_FLASH_ReadHalfWord(uint32_t Address);

#endif