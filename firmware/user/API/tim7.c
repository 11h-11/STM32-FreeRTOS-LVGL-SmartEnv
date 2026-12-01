#include "tim7.h"
#include "relay.h"

void TIM7_Config(void)
{
//void RCC_AHBPeriphClockCmd(uint32_t RCC_AHBPeriph, FunctionalState NewState);  stm32f10x_rcc.h 693行
//void RCC_APB2PeriphClockCmd(uint32_t RCC_APB2Periph, FunctionalState NewState);
//void RCC_APB1PeriphClockCmd(uint32_t RCC_APB1Periph, FunctionalState NewState);
	//1.开启TIM7的时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM7,ENABLE);
	
	//2.定义TIM相关的结构体,给XXX_Init函数准备参数
//void TIM_TimeBaseInit(TIM_TypeDef* TIMx, TIM_TimeBaseInitTypeDef* TIM_TimeBaseInitStruct);  stm32f10x_tim.h 1055行
  TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct={0};
	
	//3.给结构体赋值
//	TIM_TimeBaseInitStruct.TIM_ClockDivision = //基本定时器不需要设置,调到TIM_TimeBaseInit原型确定的
//	TIM_TimeBaseInitStruct.TIM_CounterMode = //基本定时器不需要设置
	TIM_TimeBaseInitStruct.TIM_Period = 20000-1;//重装载值
	TIM_TimeBaseInitStruct.TIM_Prescaler = 7200-1;//预分频值
//	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = //基本定时器不需要设置
	
	//4.调用XXX_Init函数,将参数写入到寄存器中
	TIM_TimeBaseInit(TIM7,&TIM_TimeBaseInitStruct);
	
	//5.调用XXX_Cmd函数,将外设使能
//void TIM_Cmd(TIM_TypeDef* TIMx, FunctionalState NewState);	 //stm32f10x_tim.h 1067行
	TIM_Cmd(TIM7,ENABLE);
	
	//6.调用XXX_ITConfig函数,将外设中断使能
//void TIM_ITConfig(TIM_TypeDef* TIMx, uint16_t TIM_IT, FunctionalState NewState);	 //stm32f10x_tim.h 1069行
	TIM_ITConfig(TIM7,TIM_IT_Update,ENABLE);
	
	//7.定义NVIC的结构体,给XXX_Init函数准备参数
//void NVIC_Init(NVIC_InitTypeDef* NVIC_InitStruct);	 misc.h 197行
	NVIC_InitTypeDef NVIC_InitStruct={0};
	
	//8.给结构体赋值	
	NVIC_InitStruct.NVIC_IRQChannel = TIM7_IRQn;//中断通道
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;//中断通道是否使能
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;//抢占优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority =1;//次级优先级
	
	//9.调用XXX_Init函数,将参数写入到寄存器中
	NVIC_Init(&NVIC_InitStruct);
}

//FlagStatus TIM_GetFlagStatus(TIM_TypeDef* TIMx, uint16_t TIM_FLAG);  stm32f10x_tim.h 1142行
//void TIM_ClearFlag(TIM_TypeDef* TIMx, uint16_t TIM_FLAG);
//ITStatus TIM_GetITStatus(TIM_TypeDef* TIMx, uint16_t TIM_IT);
//void TIM_ClearITPendingBit(TIM_TypeDef* TIMx, uint16_t TIM_IT);
void TIM7_IRQHandler(void)
{
	//1.检测中断是否发生  参考手册  15.4.4描述
	if(TIM_GetITStatus(TIM7,TIM_IT_Update)==SET)  
	{//更新中断产生了
		//2.执行中断服务的具体内容
		Relay_TOGLLE();
		//3.清除中断标志位	
		TIM_ClearITPendingBit(TIM7,TIM_IT_Update);  //参考手册  15.4.4描述,写0清0
	}		
}


