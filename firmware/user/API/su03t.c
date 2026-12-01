#include "su03t.h" 
#include "string.h"
#include "stdio.h"
#include "led.h"
#include "kqm.h"
#include "rtc.h"
#include "time.h"
#include "main.h"
#include "gui_guider.h"
#include "dht.h"

// 声明外部全局变量和结构体，解决未定义报错
extern lv_ui guider_ui; 
extern DHT Dht;
extern uint16_t ADC_DMA_SMOKE_VALUE;
SU03T Su03t;

void SU03T_Config(void)
{
	//1.开时钟     
	/*中文固件库翻译手册  RCC_APB2PeriphClockCmd  15.2.22
	stm32f10x_rcc.h  693行*/	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);  //中文固件库翻译手册  Table 373
		
	//2.定义结构体,目的是给XXX_Init函数准备参数
	//void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct)	
	/*中文固件库翻译手册  GPIO_Init  10.2.3
	stm32f10x_gpio.h  351行*/
	GPIO_InitTypeDef GPIO_InitStruct={0};   //变量名无所谓
	
	//3.给结构体赋值
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP; //复用推挽输出   中文固件库翻译手册  Table 185
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10; //待设置的引脚 中文固件库翻译手册  Table 183
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;  //GPIO口的速率(输入可以不配置)  中文固件库翻译手册  Table 184 
	
	//4.调用XXX_Init函数，将参数写入到寄存器中
	GPIO_Init(GPIOC,&GPIO_InitStruct);	
	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING; //浮空输入   中文固件库翻译手册  Table 185	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11; //待设置的引脚 中文固件库翻译手册  Table 183	
	GPIO_Init(GPIOC,&GPIO_InitStruct);	

	//5.开启串口4的时钟
	//void RCC_APB2PeriphClockCmd(uint32_t RCC_APB2Periph, FunctionalState NewState); stm32f10x_rcc.h 693行
	//void RCC_APB1PeriphClockCmd(uint32_t RCC_APB1Periph, FunctionalState NewState);	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART4,ENABLE);
	
	//6.定义串口的结构体
	//void USART_Init(USART_TypeDef* USARTx, USART_InitTypeDef* USART_InitStruct);	stm32f10x_rcc.h 366行
	USART_InitTypeDef USART_InitStruct={0};
	
	//7.给结构体赋值
	USART_InitStruct.USART_BaudRate = 9600;//波特率  和通信的对方SU03T保持一致
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None; //硬件流控制(无)
	USART_InitStruct.USART_Mode = USART_Mode_Rx|USART_Mode_Tx; //发送和接收模式
	USART_InitStruct.USART_Parity = USART_Parity_No; //校验方式
	USART_InitStruct.USART_StopBits = USART_StopBits_1; //停止位
	USART_InitStruct.USART_WordLength = USART_WordLength_8b;//数据位
	
	//8.调用XXX_Init函数，将参数写入到寄存器中
	USART_Init(UART4,&USART_InitStruct);
	
	//9.使能空闲中断
	//void USART_ITConfig(USART_TypeDef* USARTx, uint16_t USART_IT, FunctionalState NewState);	  stm32f10x_rcc.h 371行
	USART_ITConfig(UART4,USART_IT_IDLE,ENABLE);
	
	//10.使能接收中断
	USART_ITConfig(UART4,USART_IT_RXNE,ENABLE);	
	
	//11.调用XXX_Cmd函数使能外设
	//void USART_Cmd(USART_TypeDef* USARTx, FunctionalState NewState);	stm32f10x_rcc.h 370行
	USART_Cmd(UART4,ENABLE);		
	
	//12.定义NVIC相关的结构体
	//void NVIC_Init(NVIC_InitTypeDef* NVIC_InitStruct);	misc.h 197行
	NVIC_InitTypeDef NVIC_InitStruct={0};
	
	//13.给结构体赋值
	NVIC_InitStruct.NVIC_IRQChannel = UART4_IRQn;//中断通道
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;//通道是否使能
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;//抢占优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority =2;//子(次级)优先级
	
	//14.调用XXX_Init函数将参数写入到寄存器中
	NVIC_Init(&NVIC_InitStruct);		
}


void UART4_IRQHandler(void)
{
	uint8_t Data;
	//ITStatus USART_GetITStatus(USART_TypeDef* USARTx, uint16_t USART_IT);  stm32f10x_usart.h 392行
	//void USART_ClearITPendingBit(USART_TypeDef* USARTx, uint16_t USART_IT);
	//1.判断接收中断是否触发
	if(USART_GetITStatus(UART4,USART_IT_RXNE)==SET)
	{
		//2.接收中断触发，将数据放入接收缓冲区
		//uint16_t USART_ReceiveData(USART_TypeDef* USARTx);  stm32f10x_usart.h 379行
		Data = USART_ReceiveData(UART4);
		Su03t.R_Buff[Su03t.R_Cnt++]= Data;
		if(Su03t.R_Cnt>=SU03T_R_Buff_Length)
		{//避免数组越界
			Su03t.R_Cnt=0;
		}
		//3.清除标志位 查看参考手册25.6.2的位5的描述，清除有两种方法
	//方法1  USART_DR的读操作可以将该位清零  方法2 写0清0
	//		USART_ClearITPendingBit(UART4,USART_IT_RXNE);
	}
	//1.判断空闲中断是否触发
	if(USART_GetITStatus(UART4,USART_IT_IDLE)==SET)
	{
		//2.空闲中断触发，将接收完成标志位置1
		//    Su03t.R_Idle=1;	
		if(xCreatedEventGroup_SU03T!=NULL)
		{//如果事件还未创建,直接释放,导致程序宕机
			//参数1  事件句柄
			//参数2  待设置的位
			//参数3  从 FreeRTOS V7.3.0 开始，pxHigherPriorityTaskWoken 为可选参数， 可设置为 NULL
			xEventGroupSetBitsFromISR(xCreatedEventGroup_SU03T,SU03T_BIT_0,NULL);
		}
		//3.清除标志位 查看参考手册25.6.2的位4的描述，软件序列清除(先读USART_SR，然后读USART_DR)
		//		USART_ClearITPendingBit(UART4,USART_IT_IDLE);		 //不支持这样方法
		Data=USART_ReceiveData(UART4);
		Data=Data;  //没有意义，防止警告
	}
}


/*读参考手册 25.3.2的单字节通信部分理解
读参考手册  25.6.1的位6和位7理解，TC比TXE更靠后
根据参考手册25.6.1的寄存器复位值，TC位复位就是1
*/
void SU03T_SendByte(uint8_t Byte)
{
	//1.检测上一次是否发完  判断25.6.2的位6是否为1
	//复位第一次为什么满足条件：因为该位复位后默认值是1 
	//FlagStatus USART_GetFlagStatus(USART_TypeDef* USARTx, uint16_t USART_FLAG);  stm32f10x_usart.h 390行
	//void USART_ClearFlag(USART_TypeDef* USARTx, uint16_t USART_FLAG);	
	while(USART_GetFlagStatus(UART4,USART_FLAG_TC)!=SET)
	{//上次还未发送完成 位6是0
		
	}
	//2.发送完成发送新的数据
	//void USART_SendData(USART_TypeDef* USARTx, uint16_t Data);  stm32f10x_usart.h 370行
	USART_SendData(UART4,Byte);
	
	//3.清除标志位 参考手册25.6.1的位6描述 清除标志位两种方法
	 //两种方法清除 1.软件序列清除该位(先读USART_SR，然后写入USART_DR) 2.写0清0
	//	USART_ClearFlag(UART4,USART_FLAG_TC);
}

//发送数组
//参数1  数组的首地址
//参数2  待发送数组的长度
void SU03T_SendBuff(uint8_t *Buff , uint16_t Length)
{//注意 Length和i的类型
	for(uint16_t i=0;i<Length;i++)
	{
		SU03T_SendByte(*Buff++);   //循环发送
//		SU03T_SendByte(Buff[i]);   
	}
}


//清除接收缓冲区
void SU03T_Clear_R_Buff(void)
{
	memset(Su03t.R_Buff,0,sizeof(Su03t.R_Buff));
	Su03t.R_Cnt=0;
}


// 串口通信消息头
const unsigned char g_uart_send_head[] = {
  0xaa, 0x55
};

// 串口通信消息尾
const unsigned char g_uart_send_foot[] = {
  0x55, 0xaa
};

// 串口发送函数实现
void _uart_send_impl(unsigned char* buff, int len) {
  // TODO: 调用项目实际的串口发送函数
  /*
  int i = 0;
  unsigned char c;
  for (i = 0; i < len; i++) {
    c = buff[i];
    printf("%02X ", c);
  }
  printf("\n");
  */
	SU03T_SendBuff(buff,len);
}


// 十六位整数转32位整数
void _int16_to_int32(uart_param_t* param) {
  if (sizeof(int) >= 4)
    return;
  unsigned long value = param->d_long;
  unsigned long sign = (value >> 15) & 1;
  unsigned long v = value;
  if (sign)
    v = 0xFFFF0000 | value;
  uart_param_t p;
  p.d_long = v;
  param->d_ucs[0] = p.d_ucs[0];
  param->d_ucs[1] = p.d_ucs[1];
  param->d_ucs[2] = p.d_ucs[2];
  param->d_ucs[3] = p.d_ucs[3];
}

// 浮点数转双精度 
void _float_to_double(uart_param_t* param) {
  if (sizeof(int) >= 4)
    return;
  unsigned long value = param->d_long;
  unsigned long sign = value >> 31;
  unsigned long M = value & 0x007FFFFF;
  unsigned long e =  ((value >> 23 ) & 0xFF) - 127 + 1023;
  uart_param_t p0, p1;  
  p1.d_long = ((sign & 1) << 31) | ((e & 0x7FF) << 20) | (M >> 3);
  p0.d_long = (M & 0x7) << 29;
  param->d_ucs[0] = p0.d_ucs[0];
  param->d_ucs[1] = p0.d_ucs[1];
  param->d_ucs[2] = p0.d_ucs[2];
  param->d_ucs[3] = p0.d_ucs[3];
  param->d_ucs[4] = p1.d_ucs[0];
  param->d_ucs[5] = p1.d_ucs[1];
  param->d_ucs[6] = p1.d_ucs[2];
  param->d_ucs[7] = p1.d_ucs[3];
}

// action: PlayVoc
void _uart_PlayVoc(double VOC) {
  uart_param_t param;
  int i = 0;
  unsigned char buff[UART_SEND_MAX] = {0};
  for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
      buff[i + 0] = g_uart_send_head[i];
  }
  buff[2] = U_MSG_PlayVoc;
  param.d_double = VOC;
  _float_to_double(&param);
  buff[3] = param.d_ucs[0];
  buff[4] = param.d_ucs[1];
  buff[5] = param.d_ucs[2];
  buff[6] = param.d_ucs[3];
  buff[7] = param.d_ucs[4];
  buff[8] = param.d_ucs[5];
  buff[9] = param.d_ucs[6];
  buff[10] = param.d_ucs[7];
  for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
      buff[i + 11] = g_uart_send_foot[i];
  }
  _uart_send_impl(buff, 13);
}

// action: PlayCh2o
void _uart_PlayCh2o(double Ch20) {
  uart_param_t param;
  int i = 0;
  unsigned char buff[UART_SEND_MAX] = {0};
  for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
      buff[i + 0] = g_uart_send_head[i];
  }
  buff[2] = U_MSG_PlayCh2o;
  param.d_double = Ch20;
  _float_to_double(&param);
  buff[3] = param.d_ucs[0];
  buff[4] = param.d_ucs[1];
  buff[5] = param.d_ucs[2];
  buff[6] = param.d_ucs[3];
  buff[7] = param.d_ucs[4];
  buff[8] = param.d_ucs[5];
  buff[9] = param.d_ucs[6];
  buff[10] = param.d_ucs[7];
  for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
      buff[i + 11] = g_uart_send_foot[i];
  }
  _uart_send_impl(buff, 13);
}

// action: PlayCo2
void _uart_PlayCo2(int CO2) {
  uart_param_t param;
  int i = 0;
  unsigned char buff[UART_SEND_MAX] = {0};
  for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
      buff[i + 0] = g_uart_send_head[i];
  }
  buff[2] = U_MSG_PlayCo2;
  param.d_int = CO2;
  _int16_to_int32(&param);
  buff[3] = param.d_ucs[0];
  buff[4] = param.d_ucs[1];
  buff[5] = param.d_ucs[2];
  buff[6] = param.d_ucs[3];
  for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
      buff[i + 7] = g_uart_send_foot[i];
  }
  _uart_send_impl(buff, 9);
}

// action: PlayTime
void _uart_PlayTime(char Hour, char Min) {
  uart_param_t param;
  int i = 0;
  unsigned char buff[UART_SEND_MAX] = {0};
  for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
      buff[i + 0] = g_uart_send_head[i];
  }
  buff[2] = U_MSG_PlayTime;
  param.d_char = Hour;
  buff[3] = param.d_uchar;
  param.d_char = Min;
  buff[4] = param.d_uchar;
  for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
      buff[i + 5] = g_uart_send_foot[i];
  }
  _uart_send_impl(buff, 7);
}


void _uart_PlayTemp(int Temp) {
  uart_param_t param;
  unsigned char buff[UART_SEND_MAX] = {0};
  for (int i = 0; i < UART_MSG_HEAD_LEN; i++) buff[i] = g_uart_send_head[i];
  buff[2] = U_MSG_PlayTemp;
  param.d_int = Temp;
  _int16_to_int32(&param);
  buff[3] = param.d_ucs[0]; buff[4] = param.d_ucs[1]; buff[5] = param.d_ucs[2]; buff[6] = param.d_ucs[3];
  for (int i = 0; i < UART_MSG_FOOT_LEN; i++) buff[i + 7] = g_uart_send_foot[i];
  _uart_send_impl(buff, 9);
}

void _uart_PlayHum(int Hum) {
  uart_param_t param;
  unsigned char buff[UART_SEND_MAX] = {0};
  for (int i = 0; i < UART_MSG_HEAD_LEN; i++) buff[i] = g_uart_send_head[i];
  buff[2] = U_MSG_PlayHum;
  param.d_int = Hum;
  _int16_to_int32(&param);
  buff[3] = param.d_ucs[0]; buff[4] = param.d_ucs[1]; buff[5] = param.d_ucs[2]; buff[6] = param.d_ucs[3];
  for (int i = 0; i < UART_MSG_FOOT_LEN; i++) buff[i + 7] = g_uart_send_foot[i];
  _uart_send_impl(buff, 9);
}

void _uart_PlaySmoke(int Smoke) {
  uart_param_t param;
  unsigned char buff[UART_SEND_MAX] = {0};
  for (int i = 0; i < UART_MSG_HEAD_LEN; i++) buff[i] = g_uart_send_head[i];
  buff[2] = U_MSG_PlaySmoke;
  param.d_int = Smoke;
  _int16_to_int32(&param);
  buff[3] = param.d_ucs[0]; buff[4] = param.d_ucs[1]; buff[5] = param.d_ucs[2]; buff[6] = param.d_ucs[3];
  for (int i = 0; i < UART_MSG_FOOT_LEN; i++) buff[i + 7] = g_uart_send_foot[i];
  _uart_send_impl(buff, 9);
}



//串口的基本解析结构
void SU03T_Handle(void)
{
//	if(Su03t.R_Idle==1)
//	{//数据接收完成
//		Su03t.R_Idle=0;
		if(Su03t.R_Buff[0]==0xAA&&Su03t.R_Buff[1]==0x55&&Su03t.R_Buff[4]==0x55&&Su03t.R_Buff[5]==0xAA)
		{//帧头帧尾正确
			switch(Su03t.R_Buff[3])
			{
				case 0x00:
					break;
				case 0x01:
					LED1_ON();LED2_ON();LED3_ON();LED4_ON();
					break;
				case 0x02:
					LED1_OFF();LED2_OFF();LED3_OFF();LED4_OFF();					
					break;
				case 0x03:
					_uart_PlayVoc(Sensor.VOC);
					break;
				case 0x04:
					_uart_PlayCh2o(Sensor.CH2O);
					break;
				case 0x05:
					_uart_PlayCo2(Sensor.CO2);
					break;	
				case 0x06: // 收到 06：单片机回传时间让模块播报
					{
						// 1. 独立抓取最新时间戳，彻底避免与 LCD 的多任务指针冲突
						uint32_t current_cnt = RTC_GetCounter();
						struct tm *safe_time = localtime((time_t *)&current_cnt);
						
						uint8_t send_hour = safe_time->tm_hour;
						uint8_t send_min  = safe_time->tm_min;

						_uart_PlayTime(send_hour, send_min);
						printf("=> 语音唤醒：请求播报时间 %02d:%02d\r\n", safe_time->tm_hour, safe_time->tm_min);
					}
					break;
				case 0x07: // 打开夜灯
                    LED3_ON(); LED4_ON();
                    break;
                case 0x08: // 关闭夜灯
                    LED3_OFF(); LED4_OFF();
                    break;
                case 0x09: // 播报温度
                    _uart_PlayTemp((int)Dht.Tem);
                    break;
                case 0x0A: // 播报湿度
                    _uart_PlayHum((int)Dht.Hum);
                    break;
                case 0x0B: // 播报烟雾
                    _uart_PlaySmoke(ADC_DMA_SMOKE_VALUE);
                    break;
				default:
					break;				
			}
		}
		else
		{
			printf("帧头帧尾不正确");
		}
		SU03T_Clear_R_Buff();
//	}
//		SU03T_Clear_R_Buff();	 不能在这里调用
}



