#ifndef __BEEP_H_
#define __BEEP_H_

#include "stm32f10x.h"
#include "main.h"

#if (USE_STD_LIB==0)
// 寄存器版本
#define BEEP_ON()      GPIOC->ODR |= (0x01<<0)    
#define BEEP_OFF()     GPIOC->ODR &= ~(0x01<<0)   
#define BEEP_TOGGLE()  GPIOC->ODR ^= (0x01<<0)
#elif (USE_STD_LIB==1)
// 库函数版本 (NPN三极管驱动，高电平导通鸣叫)
#define BEEP_ON()      GPIO_SetBits(GPIOC, GPIO_Pin_0)    
#define BEEP_OFF()     GPIO_ResetBits(GPIOC, GPIO_Pin_0)   
#define BEEP_TOGGLE()  GPIO_WriteBit(GPIOC, GPIO_Pin_0, (BitAction)(1-GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_0)))
#endif

void BEEP_Config(void);

#endif