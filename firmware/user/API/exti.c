#include "exti.h"
#include "led.h"
#include "relay.h"
#include "main.h"

//EXTI初始化
//主要分为三大部分  GPIO EXTI NVIC   
void EXTI_Config(void)
{
#if (USE_STD_LIB==0)
	//1.开启GPIOA和GPIOC的端口时钟,KEY接在PA0 PC4 PC5 PC6  参考手册6.3.6--6.3.8
//	RCC->APB2ENR |= (0x01<<2);	 //RCC->APB2ENR的位2置1  
//	RCC->APB2ENR |= (0x01<<4);	 //RCC->APB2ENR的位4置1	
	RCC->APB2ENR |= (0x05<<2);   //RCC->APB2ENR的位2、4置1
	
	//2.设置GPIO口的工作模式   参考手册8.2.1--8.2.2	
	GPIOA->CRL &= ~(0x0F<<0);   //GPIOA_CRL的位3:0清0
	GPIOA->CRL |= (0x04<<0);    //GPIOA_CRL的位3:0写入0100	
	
	GPIOC->CRL &= ~(0x0FFF<<16);   //GPIOC_CRL的位27:16清0
	GPIOC->CRL |= (0x0444<<16);    //GPIOC_CRL的位27:16写入0100,浮空输入

	//3.开启AFIO的时钟  参考手册9.2.5中描述,必须开启AFIO
	RCC->APB2ENR |= (0x01<<0);	 //RCC->APB2ENR的位0置1 

	//4.将GPIO口映射到对应的EXTI线上  参考手册8.4.3--8.4.6
	AFIO->EXTICR[0] &= ~(0x0F<<0);  //AFIO->EXTICR[0]的位3:0清0  PA0映射到EXTI0上

	AFIO->EXTICR[1] &= ~(0xFFF<<0);  //AFIO->EXTICR[1]的位11:0清0
	AFIO->EXTICR[1] |= (0x222<<0);   //AFIO->EXTICR[1]的位11:0写入0010  PC6映射到EXTI6上
	
	//5.设置对应的边沿模式
	EXTI->FTSR |= (0x01<<0);    //EXTI->FTSR的位0置1  KEY1的PA0所在的EXTI0配置成下降沿
	EXTI->RTSR |= (0x01<<4); 	  //EXTI->FTSR的位4置1  KEY2的PC4所在的EXTI4配置成上降沿
	EXTI->RTSR |= (0x01<<5); 	  //EXTI->FTSR的位5置1  KEY3的PC5所在的EXTI5配置成上降沿
	EXTI->RTSR |= (0x01<<6); 	  //EXTI->FTSR的位6置1  KEY4的PC6所在的EXTI6配置成上降沿

/*边沿的选择：结合按键的电路，选择第二个边沿(按下并松手)*/	

	//6.开启对应EXTI的中断
	EXTI->IMR |= (0x01<<0);     //EXTI->IMR的位0置1  KEY1的PA0所在的EXTI0和允许中断
	EXTI->IMR |= (0x01<<4);	    //EXTI->IMR的位4置1  KEY2的PC4所在的EXTI4和允许中断
	EXTI->IMR |= (0x01<<5);	    //EXTI->IMR的位5置1  KEY3的PC5所在的EXTI5和允许中断
	EXTI->IMR |= (0x01<<6);	    //EXTI->IMR的位6置1  KEY4的PC6所在的EXTI6和允许中断
	
	//7.NVIC层面设置EXTI通道的优先级
	NVIC_SetPriority(EXTI0_IRQn,5);  //core_cm3.h 1439行   操作NVIC_IPRx寄存器
	NVIC_SetPriority(EXTI4_IRQn, 8);		
	NVIC_SetPriority(EXTI9_5_IRQn, 14);	
/*假如设置中断优先级分组  2位抢占   2位次级
 中断通道     抢占优先级 次级优先级   优先级寄存器填入
EXTI0_IRQn		1          1			      0b01010000，通过NVIC_SetPriority(EXTI0_IRQn,5)实现
EXTI4_IRQn		2          0			      0b10000000，通过NVIC_SetPriority(EXTI4_IRQn,8) 实现
EXTI9_5_IRQn	3          2			      0b11100000，通过NVIC_SetPriority(EXTI9_5_IRQn,14) 实现
填入优先级，直接填入高4位，函数内部会自动移位
*/
	//8.NVIC层面使能通道的中断
	NVIC_EnableIRQ(EXTI0_IRQn);      //core_cm3.h 1432行 操作NVIC_ISERx寄存器
	NVIC_EnableIRQ(EXTI4_IRQn); 	
	NVIC_EnableIRQ(EXTI9_5_IRQn);  
#elif (USE_STD_LIB==1)
	//1.开启GPIOA和GPIOC的端口时钟,KEY接在PA0 PC4 PC5 PC6  参考手册6.3.6--6.3.8  中文固件库翻译手册15.2.22
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOC,ENABLE);
	
	//2.定义结构体,给XXX_Init函数准备参数   中文固件库翻译手册10.2.3
//void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct)
	GPIO_InitTypeDef GPIO_InitStruct={0};  //名字无所谓
	
	//3.给结构体变量赋值
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;//GPIO口的工作模式 浮空输入  中文固件库翻译手册 Table 185
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;//GPIO口引脚 中文固件库翻译手册 Table 183
//	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;//GPIO口速率,输入不配置  中文固件库翻译手册 Table 184
	
	//4.调用XXX_Init函数,将参数写入到寄存器中
	GPIO_Init(GPIOA,&GPIO_InitStruct);	
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6;//GPIO口引脚 中文固件库翻译手册 Table 183
	GPIO_Init(GPIOC,&GPIO_InitStruct);
	
	//4.开启AFIO的时钟  参考手册9.2.5中描述,必须开启AFIO
//	RCC->APB2ENR |= (0x01<<0);	 //RCC->APB2ENR的位0置1 
//void RCC_AHBPeriphClockCmd(uint32_t RCC_AHBPeriph, FunctionalState NewState);  stm32f10x_rcc.h 693行
//void RCC_APB2PeriphClockCmd(uint32_t RCC_APB2Periph, FunctionalState NewState);
//void RCC_APB1PeriphClockCmd(uint32_t RCC_APB1Periph, FunctionalState NewState);	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	
	//5.将GPIO口映射到对应的EXTI线上  参考手册8.4.3--8.4.6
//void GPIO_EXTILineConfig(uint8_t GPIO_PortSource, uint8_t GPIO_PinSource);  stm32f10x_gpio.h 365行	
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource0);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC,GPIO_PinSource4);	
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC,GPIO_PinSource5);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC,GPIO_PinSource6);		
	
	//6.定义EXTI的结构体,给XXX_Init函数准备参数
//void EXTI_Init(EXTI_InitTypeDef* EXTI_InitStruct);	 stm32f10x_exti.h 159行
	EXTI_InitTypeDef EXTI_InitStruct={0};
	
	//7.给结构体赋值
	EXTI_InitStruct.EXTI_Line = EXTI_Line0; //待配置EXTI线
	EXTI_InitStruct.EXTI_LineCmd = ENABLE;  //待配置EXTI线是否使能
	EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;  //中断模式
	EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Falling;  //下降沿
	/*边沿的选择：结合按键的电路，选择第二个边沿(按下并松手)*/
	
	//8.XXX_Init函数,将参数写入到寄存器中
	EXTI_Init(&EXTI_InitStruct);
	
	EXTI_InitStruct.EXTI_Line = EXTI_Line4|EXTI_Line5|EXTI_Line6; //待配置EXTI线	
	EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Rising;  //上降沿	
	
	EXTI_Init(&EXTI_InitStruct);
	
	//9.定义NVIC的结构体,给XXX_Init函数准备参数
//void NVIC_Init(NVIC_InitTypeDef* NVIC_InitStruct);	 misc.h 197行
	NVIC_InitTypeDef NVIC_InitStruct={0};
	
	//10.给结构体赋值	
	NVIC_InitStruct.NVIC_IRQChannel = EXTI0_IRQn;//中断通道
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;//中断通道是否使能
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;//抢占优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority =1;//次级优先级
	
	//11.调用XXX_Init函数,将参数写入到寄存器中
	NVIC_Init(&NVIC_InitStruct);
	
	NVIC_InitStruct.NVIC_IRQChannel = EXTI4_IRQn;//中断通道
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 2;//抢占优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority =0;//次级优先级	
	
	NVIC_Init(&NVIC_InitStruct);

	NVIC_InitStruct.NVIC_IRQChannel = EXTI9_5_IRQn;//中断通道
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 3;//抢占优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority =2;//次级优先级	
	
	NVIC_Init(&NVIC_InitStruct);
#endif
}

/*
调用条件：对应中断产生之后，内核自动加载
中断服务函数的编写要求
1.无参  无返回值     
2.不需要声明，不需要自己调用
3.中断服务的名字，必须从启动文件复制   startup_stm32f10x_hd.s
4.中断服务函数中，尽量精简，不要有延时的操作
5.退出的时候，清除标志位
*/
void EXTI0_IRQHandler(void)
{
#if (USE_STD_LIB==0)	
	//1.检测中断是否发生
	if((EXTI->PR & (0x01<<0))!=0)  //判断EXTI->PR寄存器的位0是否为1
	{//EXTI->PR寄存器的位0是1,证明期望的边沿已经发生了
		//2.执行中断服务的具体内容
		LED1_ON();LED2_ON();LED3_ON();LED4_ON();
		//3.清除中断标志位	
		EXTI->PR |= (0x01<<0);  //参考手册  9.3.6描述,写1清0
	}
#elif (USE_STD_LIB==1)	
//中断中使用挂IT的函数,非中断中使用不挂IT的函数
//FlagStatus EXTI_GetFlagStatus(uint32_t EXTI_Line);  stm32f10x_exti.h 162行
//void EXTI_ClearFlag(uint32_t EXTI_Line);
//ITStatus EXTI_GetITStatus(uint32_t EXTI_Line);
//void EXTI_ClearITPendingBit(uint32_t EXTI_Line);
	//1.检测中断是否发生
	if(EXTI_GetITStatus(EXTI_Line0)==SET)  //判断EXTI->PR寄存器的位0是否为1
	{//EXTI->PR寄存器的位0是1,证明期望的边沿已经发生了
		//2.执行中断服务的具体内容
		LED1_ON();LED2_ON();LED3_ON();LED4_ON();
		//3.清除中断标志位	
		EXTI_ClearITPendingBit(EXTI_Line0);  //参考手册  9.3.6描述,写1清0
	}	
#endif
}

/*
EXTI0产生期望的边沿，PR寄存器的位0置1
EXTI->PR            XXXX XXXX XXXX XXX1
0x01<<0              0000 0000 0000 0001
EXTI->PR & (0x01<<0) 0000 0000 0000 0001
*/


void EXTI4_IRQHandler(void)
{
#if (USE_STD_LIB==0)		
	//1.检测中断是否发生
	if((EXTI->PR & (0x01<<4))!=0)  //判断EXTI->PR寄存器的位4是否为1
	{//EXTI->PR寄存器的位4是1,证明期望的边沿已经发生了
		//2.执行中断服务的具体内容
		LED1_OFF();LED2_OFF();LED3_OFF();LED4_OFF();
		//3.清除中断标志位	
		EXTI->PR |= (0x01<<4);  //参考手册  9.3.6描述,写1清0
	}
#elif (USE_STD_LIB==1)	
	//1.检测中断是否发生
	if(EXTI_GetITStatus(EXTI_Line4)==SET)  //判断EXTI->PR寄存器的位4是否为1
	{//EXTI->PR寄存器的位4是1,证明期望的边沿已经发生了
		//2.执行中断服务的具体内容
		LED1_OFF();LED2_OFF();LED3_OFF();LED4_OFF();
		//3.清除中断标志位	
		EXTI_ClearITPendingBit(EXTI_Line4);  //参考手册  9.3.6描述,写1清0
	}	
#endif
}

void EXTI9_5_IRQHandler (void)
{
	//1.检测中断是否发生
	if((EXTI->PR & (0x01<<5))!=0)  //判断EXTI->PR寄存器的位5是否为1
	{//EXTI->PR寄存器的位5是1,证明期望的边沿已经发生了
		//2.执行中断服务的具体内容
		Relay_ON();	
		//3.清除中断标志位	
		EXTI->PR |= (0x01<<5);  //参考手册  9.3.6描述,写1清0
	}		
	//1.检测中断是否发生
	if((EXTI->PR & (0x01<<6))!=0)  //判断EXTI->PR寄存器的位6是否为1
	{//EXTI->PR寄存器的位6是1,证明期望的边沿已经发生了
		//2.执行中断服务的具体内容
		Relay_OFF();	
		//3.清除中断标志位	
		EXTI->PR |= (0x01<<6);  //参考手册  9.3.6描述,写1清0
	}	
}


