#ifndef __RELAY_H_
#define __RELAY_H_

#include "stm32f10x.h"
#include "main.h"

#if (USE_STD_LIB==0)
#define Relay_ON()     GPIOA->ODR |=(0x01<<11)    //GPIOA_ODR的位11置1  
#define Relay_OFF()    GPIOA->ODR &=~(0x01<<11)   //GPIOA_ODR的位11清0
#define Relay_TOGLLE() GPIOA->ODR ^=(0x01<<11)
#elif (USE_STD_LIB==1)
#define Relay_ON()     GPIO_SetBits(GPIOA,GPIO_Pin_11)    
#define Relay_OFF()    GPIO_ResetBits(GPIOA,GPIO_Pin_11)   
#define Relay_TOGLLE() GPIO_WriteBit(GPIOA,GPIO_Pin_11,(BitAction)(1-GPIO_ReadOutputDataBit(GPIOA,GPIO_Pin_11)))
#endif

void Relay_Config(void);

#endif
