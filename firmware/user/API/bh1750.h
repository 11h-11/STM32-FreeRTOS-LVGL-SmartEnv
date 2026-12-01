#ifndef __BH1750_H_
#define __BH1750_H_

#include "stm32f10x.h"

#define BH1750_IIC_TYPE 0//0  模拟IIC   1  硬件IIC

#define  IIC_WRITE_Bit  0  //写
#define  IIC_READ_Bit   1  //读


#define BH1750_ADDR_TYPE  1//0未左移   1  左移1位
#if (BH1750_ADDR_TYPE==0)
#define BH1750_ADDR   0x23
#elif (BH1750_ADDR_TYPE==1)
#define BH1750_ADDR   0x46
#endif


/*
1.器件地址根据从设备的手册确定
2.分为7/10位
3.总线上器件地址必须都不一样，一般可以更改
4.对于BH1750,BH1750小板的硬件原理图已经决定ADDR是低电平
   ADDR是高电平   1011100
   ADDR是低电平   0100011
5.器件地址两种表示方法
   以ADDR是低电平为例,              0x23(0b0100011)
   以ADDR是低电平为例,直接左移1位   0x46(0b01000110)	 
*/



void BH1750_Config(void);
void BH1750_SendCMD(uint8_t cmd);
float BH1750_Handle(void);

#endif
