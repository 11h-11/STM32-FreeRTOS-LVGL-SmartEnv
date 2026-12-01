#include "flash_in.h"

//半字写入
//参数1   待写入的地址
//参数2   待写入的数据
//FLASH_Status FLASH_ProgramHalfWord(uint32_t Address, uint16_t Data);
void ST_FLASH_ProgramHalfWord(uint32_t Address, uint16_t Data)
{
	//1.解锁
	FLASH_Unlock();
	//2.写入数据
	FLASH_ProgramHalfWord(Address,Data);
	//3.上锁
	FLASH_Lock();
}

//页擦除
//FLASH_Status FLASH_ErasePage(uint32_t Page_Address);
void ST_FLASH_ErasePage(uint32_t Page_Address)
{
	//1.解锁
	FLASH_Unlock();
	//2.页擦除
	FLASH_ErasePage(Page_Address);
	//3.上锁
	FLASH_Lock();	
}

//半字读取
//参数1   待读取的地址
//返回值  读取的结果
//FLASH_Status FLASH_ProgramHalfWord(uint32_t Address, uint16_t Data);
uint16_t ST_FLASH_ReadHalfWord(uint32_t Address)
{
	uint16_t Data=0;
	Data = *(uint16_t *)Address;
	return Data;
}