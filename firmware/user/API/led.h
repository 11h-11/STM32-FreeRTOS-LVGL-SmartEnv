#ifndef __LED_H_
#define __LED_H_

#include "stm32f10x.h"

//x==1 ¿ªµÆ  x==0¹ØµÆ
#define RGB_R(x)   (x==1)?(GPIOA->ODR &=~(0x01<<8)):(GPIOA->ODR |=(0x01<<8))
#define RGB_G(x)   (x==1)?(GPIOA->ODR &=~(0x01<<7)):(GPIOA->ODR |=(0x01<<7))
#define RGB_B(x)   (x==1)?(GPIOA->ODR &=~(0x01<<6)):(GPIOA->ODR |=(0x01<<6))

void LED_Config(void);
void LED1_ON(void);
void LED1_OFF(void);
void LED1_TOGGLE(void);
void LED2_ON(void);
void LED2_OFF(void);
void LED2_TOGGLE(void);
void LED3_ON(void);
void LED3_OFF(void);
void LED3_TOGGLE(void);
void LED4_ON(void);
void LED4_OFF(void);
void LED4_TOGGLE(void);
void RGB_Config(void);
void RGB_SHOW(void);
#endif
