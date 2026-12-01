#include "beep.h"

void BEEP_Config(void)
{
#if (USE_STD_LIB==0)
    RCC->APB2ENR |= (0x01<<4);  // 开启GPIOC时钟
    GPIOC->CRL &= ~(0x0F<<0);   // 清除PC0配置
    GPIOC->CRL |= (0x02<<0);    // 通用推挽输出，2MHz
#elif (USE_STD_LIB==1)
    // 1. 根据原理图，蜂鸣器接在 PC0，开启 GPIOC 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStruct = {0}; 
    
    // 2. 初始化 PC0 为推挽输出
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    
    GPIO_Init(GPIOC, &GPIO_InitStruct); 
    
    // 3. 默认上电先让蜂鸣器处于关闭状态 (低电平)
    BEEP_OFF();
#endif	
}