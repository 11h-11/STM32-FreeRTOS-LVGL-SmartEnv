#include "kqm.h"
#include "string.h"
#include "stdio.h"
#include "main.h"

KQM Kqm;
SENSOR Sensor;

/*选择串口2和KQM6600通信，为啥选择串口通信，因为它的接口就是串口
PA2   TX    复用推挽输出  -- 可以不配置
PA3   RX    浮空输入
分为几大块：GPIO   UART   NVIC
*/
//KQM的初始化
void KQM_Config(void)
{
	//1.开时钟     
/*中文固件库翻译手册  RCC_APB2PeriphClockCmd  15.2.22
	stm32f10x_rcc.h  693行*/	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);  //中文固件库翻译手册  Table 373
		
	//2.定义结构体,目的是给XXX_Init函数准备参数
//void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct)	
/*中文固件库翻译手册  GPIO_Init  10.2.3
	stm32f10x_gpio.h  351行*/
	GPIO_InitTypeDef GPIO_InitStruct={0};   //变量名无所谓
	
	//3.给结构体赋值
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP; //复用推挽输出   中文固件库翻译手册  Table 185
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2; //待设置的引脚 中文固件库翻译手册  Table 183
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;  //GPIO口的速率(输入可以不配置)  中文固件库翻译手册  Table 184 
	
	//4.调用XXX_Init函数，将参数写入到寄存器中
	GPIO_Init(GPIOA,&GPIO_InitStruct);	
	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING; //浮空输入   中文固件库翻译手册  Table 185	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3; //待设置的引脚 中文固件库翻译手册  Table 183	
	GPIO_Init(GPIOA,&GPIO_InitStruct);	
	
	//5.开启串口2的时钟
//void RCC_APB2PeriphClockCmd(uint32_t RCC_APB2Periph, FunctionalState NewState); stm32f10x_rcc.h 693行
//void RCC_APB1PeriphClockCmd(uint32_t RCC_APB1Periph, FunctionalState NewState);	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2,ENABLE);
	
	//6.定义串口的结构体
//void USART_Init(USART_TypeDef* USARTx, USART_InitTypeDef* USART_InitStruct);	stm32f10x_rcc.h 366行
	USART_InitTypeDef USART_InitStruct={0};
	
	//7.给结构体赋值
	USART_InitStruct.USART_BaudRate = 9600;//波特率  和通信的对方KQM6600保持一致
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None; //硬件流控制(无)
	USART_InitStruct.USART_Mode = USART_Mode_Rx|USART_Mode_Tx; //发送和接收模式
	USART_InitStruct.USART_Parity = USART_Parity_No; //校验方式
	USART_InitStruct.USART_StopBits = USART_StopBits_1; //停止位
	USART_InitStruct.USART_WordLength = USART_WordLength_8b;//数据位
	
	//8.调用XXX_Init函数，将参数写入到寄存器中
	USART_Init(USART2,&USART_InitStruct);
	
	//9.使能空闲中断
//void USART_ITConfig(USART_TypeDef* USARTx, uint16_t USART_IT, FunctionalState NewState);	  stm32f10x_rcc.h 371行
	USART_ITConfig(USART2,USART_IT_IDLE,ENABLE);
	
	//10.使能接收中断
	USART_ITConfig(USART2,USART_IT_RXNE,ENABLE);	
	
	//11.调用XXX_Cmd函数使能外设
//void USART_Cmd(USART_TypeDef* USARTx, FunctionalState NewState);	stm32f10x_rcc.h 370行
	USART_Cmd(USART2,ENABLE);
	
	//12.定义NVIC相关的结构体
//void NVIC_Init(NVIC_InitTypeDef* NVIC_InitStruct);	misc.h 197行
	NVIC_InitTypeDef NVIC_InitStruct={0};
	
	//13.给结构体赋值
	NVIC_InitStruct.NVIC_IRQChannel = USART2_IRQn;//中断通道
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;//通道是否使能
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;//抢占优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority =2;//子(次级)优先级
	
	//14.调用XXX_Init函数将参数写入到寄存器中
	NVIC_Init(&NVIC_InitStruct);	
}

void USART2_IRQHandler(void)
{
	uint8_t Data;
//ITStatus USART_GetITStatus(USART_TypeDef* USARTx, uint16_t USART_IT);  stm32f10x_usart.h 392行
//void USART_ClearITPendingBit(USART_TypeDef* USARTx, uint16_t USART_IT);
	//1.判断接收中断是否触发
	if(USART_GetITStatus(USART2,USART_IT_RXNE)==SET)
	{
		//2.接收中断触发，将数据放入接收缓冲区
//uint16_t USART_ReceiveData(USART_TypeDef* USARTx);  stm32f10x_usart.h 379行
    Data = USART_ReceiveData(USART2);
		Kqm.R_Buff[Kqm.R_Cnt++]= Data;
		if(Kqm.R_Cnt>=KQM_R_Buff_Length)
		{//避免数组越界
			Kqm.R_Cnt=0;
		}
		//3.清除标志位 查看参考手册25.6.2的位5的描述，清除有两种方法
	//方法1  USART_DR的读操作可以将该位清零  方法2 写0清0
//		USART_ClearITPendingBit(USART2,USART_IT_RXNE);
	}
	//1.判断空闲中断是否触发
	if(USART_GetITStatus(USART2,USART_IT_IDLE)==SET)
	{
		//2.空闲中断触发，将接收完成标志位置1
//    Kqm.R_Idle=1;	
		if(xSemaphore_KQM!=NULL)
		{//如果二值信号量还未创建,直接释放,导致程序宕机
			//参数1  二值信号量句柄
			//参数2  从 FreeRTOS V7.3.0 开始，pxHigherPriorityTaskWoken 为可选参数， 可设置为 NULL
			xSemaphoreGiveFromISR(xSemaphore_KQM, NULL );
		}
		//3.清除标志位 查看参考手册25.6.2的位4的描述，软件序列清除(先读USART_SR，然后读USART_DR)
//		USART_ClearITPendingBit(USART2,USART_IT_IDLE);		 //不支持这样方法
		Data=USART_ReceiveData(USART2);
		Data=Data;  //没有意义，防止警告
	}
}

//清除接收缓冲区
void KQM_Clear_R_Buff(void)
{
	memset(Kqm.R_Buff,0,sizeof(Kqm.R_Buff));
	Kqm.R_Cnt=0;
}

//KQM的处理函数
void KQM_Handle(void)
{
	uint8_t data_cs=0;
//	if(Kqm.R_Idle==1)
//	{//数据接收完成
//		Kqm.R_Idle=0;
		if(Kqm.R_Buff[0]==0x5F)
		{//地址码正确
			data_cs=Kqm.R_Buff[0]+Kqm.R_Buff[1]+Kqm.R_Buff[2]+Kqm.R_Buff[3]+Kqm.R_Buff[4]+Kqm.R_Buff[5]+Kqm.R_Buff[6];
			if(data_cs==Kqm.R_Buff[7])
			{//校验通过
				Sensor.VOC = ((Kqm.R_Buff[1]<<8)+Kqm.R_Buff[2])*0.1;
//				Sensor.VOC = (Kqm.R_Buff[1]*0x100+Kqm.R_Buff[2])*0.1;
				Sensor.CH2O = ((Kqm.R_Buff[3]<<8)+Kqm.R_Buff[4])*0.01;
				Sensor.CO2 = (Kqm.R_Buff[5]<<8)+Kqm.R_Buff[6];
//				printf("VOC=%.1f,CH2O=%.2f,CO2=%d\r\n",Sensor.VOC,Sensor.CH2O,Sensor.CO2);
			}
			else
			{//校验不通过
				printf("校验不通过\r\n");
			}
		}
		else
		{//地址码不正确
			printf("地址码不正确\r\n");
		}
		KQM_Clear_R_Buff();
//	}
//		KQM_Clear_R_Buff();	 不能在这里调用
}


//串口的基本解析结构
//void KQM_Handle(void)
//{
//	if(Kqm.R_Idle==1)
//	{//数据接收完成
//		Kqm.R_Idle=0;
//		//解析数据
//		KQM_Clear_R_Buff();
//	}
////		KQM_Clear_R_Buff();	 不能在这里调用
//}
