#include "uart1.h"
#include "string.h"
#include "led.h"
#include "relay.h"
#include "time.h"
#include "rtc.h"

uint8_t  U1_Rec_Buff[100];    //接收缓冲区
uint8_t  U1_Rec_Cnt;          //已经接收到的数量
uint8_t  U1_Rec_Idle;         //空闲标志位


/*串口1
PA9    UART1_TX   复用推挽输出
PA10   UART1_RX   浮空输入
  GPIO口的模式 (1)看官方例程  (2)查看参考手册8.1.11
*/
//串口1的初始化
void UART1_Config(void)
{
	//1.开启GPIOA的端口时钟,UART1接在PA9 PA10  参考手册6.3.6--6.3.8
	RCC->APB2ENR |= (0x01<<2);	 //RCC->APB2ENR的位2置1

	//2.设置PA9为复用推挽输出  //参考手册 8.2.2
	GPIOA->CRH &= ~(0x0F<<4);   //GPIOA_CRH的位7:4清0
	GPIOA->CRH |= (0x09<<4);    //GPIOA_CRL的位7:4写入1001,速率10MHZ

	//3.设置PA10为浮空输入   //参考手册 8.2.2
	GPIOA->CRH &= ~(0x0F<<8);   //GPIOA_CRH的位11:8清0
	GPIOA->CRH |= (0x04<<8);    //GPIOA_CRH的位11:8写入0100
	
	//4.开启UART1的时钟    //参考手册 6.3.7
	RCC->APB2ENR |= (0x01<<14);	  //RCC->APB2ENR的位14置1	
	
	//5.使能UART1        //参考手册 25.6.4
	USART1->CR1 |= (0x01<<13);   //USART1->CR1的位13置1
	
	//6.设置字长,8个数据位   //参考手册 25.6.4
	USART1->CR1 &= ~(0x01<<12);   //USART1->CR1的位13清0

	//7.设置停止位,1位    //参考手册 25.6.5
	USART1->CR2 &= ~(0x03<<12);   //USART1->CR2的位13:12清0
	
	//8.设置校验方式,无校验  //参考手册 25.6.4
	USART1->CR1 &= ~(0x01<<10);   //USART1->CR1的位10清0	
	
	//9.设置波特率    //参考手册 25.6.3
//	USART1->BRR = 0x1D4C;   //9600
	USART1->BRR = 0x271;   //115200
/*参考手册  25.3.4
UART1挂载APB2(72M)，UART2--5挂载APB1(36M)
假如想要波特率：9600
USARTDIV = fck / (波特率 * 16) = 72000000/(9600*16) = 468.75
小数部分：0.75*16=12=0xC
整数部分：468=0x1D4
写入寄存器的值：0x1D4C
假如想要波特率：115200
USARTDIV = fck / (波特率 * 16) = 72000000/(115200*16)  = 39.0625
小数部分：0.0625*16=1=0x01
整数部分：39=0x27
写入寄存器的值：0x271
*/	
	//10.发送使能  //参考手册 25.6.4
	USART1->CR1 |= (0x01<<3);   //USART1->CR1的位3置1
	
	//11.接收使能  //参考手册 25.6.4
	USART1->CR1 |= (0x01<<2);   //USART1->CR1的位2置1	
	
	//12.开启接收中断
	USART1->CR1 |= (0x01<<5);    //USART1->CR1寄存器的位5置1	
	
	//13.开启空闲中断	
	USART1->CR1 |= (0x01<<4);    //USART1->CR1寄存器的位4置1		
	
	//14.NVIC中设置中断优先级
	NVIC_SetPriority(USART1_IRQn,5);   //core_cm3.h 1439行      	
	
	//15.NVIC中设置中断使能
	NVIC_EnableIRQ(USART1_IRQn);       //core_cm3.h 1432行 
	
}


/*读参考手册 25.3.2的单字节通信部分理解
读参考手册  25.6.1的位6和位7理解，TC比TXE更靠后
根据参考手册25.6.1的寄存器复位值，TC位复位就是1
*/
void UART1_SendByte(uint8_t Byte)
{
	//1.检测上一次是否发完  判断25.6.2的位6是否为1
	//复位第一次为什么满足条件：因为该位复位后默认值是1 
	while((USART1->SR & (0x01<<6))==0)
	{//上次还未发送完成 位6是0
		
	}
	//2.发送完成发送新的数据
	USART1->DR=Byte;
	
	//3.清除标志位 参考手册25.6.1的位6描述 清除标志位两种方法
	 //两种方法清除 1.软件序列清除该位(先读USART_SR，然后写入USART_DR) 2.写0清0
//	USART1->SR &=~(0x01<<6);
}

//发送数组
//参数1  数组的首地址
//参数2  待发送数组的长度
void UART1_SendBuff(uint8_t *Buff , uint16_t Length)
{//注意 Length和i的类型
	for(uint16_t i=0;i<Length;i++)
	{
		UART1_SendByte(*Buff++);   //循环发送
//		UART1_SendByte(Buff[i]);   
	}
}

//发送字符串
//参数   字符串的首地址
void UART1_SendStr(uint8_t *Str)
{
	while(*Str != '\0')
	{
		UART1_SendByte(*Str++);
	}
}

#include "stdio.h"
/*在STM32上实现printf
1.重写fputc函数，内部调用单字节发送函数
2.包含头文件  #include "stdio.h"
3.魔法棒中，勾选Use MicroLIB
注意：
如果仿真，发现无法进入main函数，但是连续多次点击可以正常运行，因为未勾选Use MicroLIB*/

//重写fputc，实现printf
int fputc(int ch, FILE *f)
{
	UART1_SendByte(ch);
	return ch;
}


//阻塞接收 -- 用的少
uint8_t UART1_RecByte(void)
{
	uint8_t Data=0;
	//1.判断是否接收到数据  判断参考手册25.6.1的位5(RXNE)是否为1	
	while((USART1->SR & (0x01<<5))==0)
	{//参考手册25.6.2的位5(RXNE)是0
		//未收到数据，等数据	
	}
	//2.已经收到数据,读数据   参考手册25.6.2的位1(RXNE)是1
	Data = USART1->DR;   //参考手册25.6.2描述，虽然读写操作同一个寄存器，但是内部分两个
	//3.清除标志位  查看参考手册25.6.1的位5的描述，清除有两种方法
	//方法1  USART_DR的读操作可以将该位清零  方法2 写0清0
//	USART1->SR &=~(0x01<<5);   //选择方法1
	//4.返回读取的结果
	return Data;
}

/*
接收中断触发条件：当RDR移位寄存器中的数据被转移到USART_DR寄存器中，该位被硬件置位。
							如果USART_CR1寄存器中的RXNEIE为1，则产生中断。
空闲中断触发条件：当检测到总线空闲时，该位被硬件置位。如果USART_CR1中的IDLEIE为’1’，则产生中断。
检测到总线空闲：指有1个完整字符的时间，RX线都是高电平
检测到空闲之后，直到下次数据到来，一直是空闲状态，会反复触发吗？不会，参考手册 25.6.1的位4描述
举个例子：对方连续发送数组  0x31 0x32 0x33 0x34 0x35 0x36
共触发7次中断，其中6次接收中断，1次空闲中断
对方连续发送数组  0x31 0x32 0x33 0x34 0x35 0x36，0x31 0x32 0x33之后延时1s，再发送0x34 0x35 0x36
总共触发8次中断，其中6次接收中断，2次空闲中断
*/
void USART1_IRQHandler(void)
{
	uint8_t Data;
	//1.判断接收中断是否触发  SR寄存器的位5是否为1
	if((USART1->SR & (0x01<<5))!=0)
	{
		//2.已经接收到数据，读取接收到的数据
		Data = USART1->DR;
		USART_SendData(USART3,Data); //调用串口3的发送函数,将收到的数据转发给ESP8266，,不会触发串口3中断
		U1_Rec_Buff[U1_Rec_Cnt++]=Data;
		//3.清除SR寄存器的位5 根据参考手册 25.6.1的位5描述，清除方法有两种    
		//(1)对USART_DR的读操作可以将该位清零  (2)RXNE位也可以通过写入0来清除
// USART1->SR &= ~(0x01<<5);  //选择方法1清除，这句话对应的是方法2清除
		if(U1_Rec_Cnt>=sizeof(U1_Rec_Buff))
		{//避免数组越界
			U1_Rec_Cnt=0;
		}
	}
	//1.判断空闲中断是否触发  SR寄存器的位4是否为1
	if((USART1->SR & (0x01<<4))!=0)
	{
		//2.执行中断服务内容
		U1_Rec_Idle=1;   //空闲标志位置1
		//3.清除SR寄存器的位4 根据参考手册 25.6.1的位4描述，清除方法只能通过软件序列清除
		//软件序列清除：先读USART_SR，然后读USART_DR
		Data = USART1->DR;  //只是为了通过软件序列清除标志位
		Data = Data;    //防止编译器报警告
	}
}

void U1_CLEAR_R_Buff(void)
{
	memset(U1_Rec_Buff,0,sizeof(U1_Rec_Buff));
	U1_Rec_Cnt=0;
}


//串口的基本解析结构
void UART1_Handle(void)
{
	uint8_t Data_Cs=0;
	if(U1_Rec_Idle==1)
	{//数据接收完成
		U1_Rec_Idle=0;
		//解析数据
		if(U1_Rec_Buff[0]==0x5A)
		{//帧头正确
			if(U1_Rec_Buff[1]==0x06)
			{//剩余长度正确
				Data_Cs=U1_Rec_Buff[0]+U1_Rec_Buff[1]+U1_Rec_Buff[2]+U1_Rec_Buff[3]+U1_Rec_Buff[4]+U1_Rec_Buff[5]+U1_Rec_Buff[6];
				if(Data_Cs==U1_Rec_Buff[7])
				{//校验通过
					Set_Time.tm_year = U1_Rec_Buff[2]+2000-1900;
					Set_Time.tm_mon = U1_Rec_Buff[3]-1;
					Set_Time.tm_mday = U1_Rec_Buff[4];
					Set_Time.tm_hour = U1_Rec_Buff[5];
					Set_Time.tm_min = U1_Rec_Buff[6];
					Time_Adjust();   //将时间更新到RTC中
				}
				else
				{
					printf("串口1校验不正确\r\n");				
				}				
			}
			else
			{
				printf("串口1剩余长度不正确\r\n");				
			}
		}
		else 
		{
			printf("串口1帧头不正确\r\n");
		}
		U1_CLEAR_R_Buff();
	}
//		U1_CLEAR_R_Buff();	 不能在这里调用
}


////串口的基本解析结构
//void UART1_Handle(void)
//{
//	uint8_t Data_Cs=0;
//	if(U1_Rec_Idle==1)
//	{//数据接收完成
//		U1_Rec_Idle=0;
//		//解析数据
//		if(U1_Rec_Buff[0]==0x5A)
//		{//帧头正确
//			if(U1_Rec_Buff[1]==0x02)
//			{//剩余长度正确
//				Data_Cs=U1_Rec_Buff[0]+U1_Rec_Buff[1]+U1_Rec_Buff[2];
//				if(Data_Cs==U1_Rec_Buff[3])
//				{//校验通过
//					switch(U1_Rec_Buff[2])
//					{
//						case 0:
//							break;
//						case 1:
//							LED1_ON();LED2_ON();LED3_ON();LED4_ON();
//							break;	
//						case 2:
//							LED1_OFF();LED2_OFF();LED3_OFF();LED4_OFF();							
//							break;
//						case 3:
//							Relay_ON();
//							break;	
//						case 4:
//							Relay_OFF();							
//							break;
//						default:
//							break;							
//					}
//				}
//				else
//				{
//					printf("串口1校验不正确\r\n");				
//				}				
//			}
//			else
//			{
//				printf("串口1剩余长度不正确\r\n");				
//			}
//		}
//		else 
//		{
//			printf("串口1帧头不正确\r\n");
//		}
//		U1_CLEAR_R_Buff();
//	}
////		U1_CLEAR_R_Buff();	 不能在这里调用
//}


//void UART1_Handle(void)
//{
//	uint8_t temp_number=0;
//	uint8_t temp_length=0;	
//	uint8_t temp_add=0;  //和校验  
//	if(U1_Rec_Cnt<4)
//	{//未收购一帧数据，不解析
//		return;
//	}
//	while(temp_number<U1_Rec_Cnt)
//	{
//		if(U1_Rec_Buff[temp_number]==0x5A)
//		{//找到帧头
//			temp_length=U1_Rec_Buff[temp_number+1];  //偏移到下个位置，取长度
//			temp_add=0;
//			for(uint8_t i=0;i<temp_length+1;i++)
//			{
//				temp_add+=U1_Rec_Buff[temp_number+i];//计算和校验
//			}
//			if(temp_add==U1_Rec_Buff[temp_number+temp_length+1])
//			{//校验通过
//				switch(U1_Rec_Buff[temp_number+temp_length])
//				{
//					case 0:
//						break;
//					case 1:
//						printf("开灯\r\n");
//						break;		
//					case 2:
//						printf("关灯\r\n");						
//						break;
//					case 3:
//						printf("开继电器\r\n");							
//						break;	
//					case 4:
//						printf("关继电器\r\n");								
//						break;
//					default:
//						break;						
//				}
//				temp_number=temp_number+temp_length+2;//偏移到未解析部分
//			}
//			else
//			{//校验不通过
//				temp_number++; 
//			}
//		}
//		else
//		{
//			temp_number++; //偏移到下个字节继续查找帧头
//		}
//	}
//	U1_CLEAR_R_Buff(); //清空接收缓冲区
//}

#include <stdarg.h>

//互斥机制pirntf  抄的deepseek的
//启动调度器后的printf函数,可以换成safe_printf函数
int safe_printf(const char *format, ...)
{
    if (xSemaphore_Mutex_Printf == NULL) {
        return -1;  // 信号量未初始化
    }	
    va_list args;
    int len;
    // 获取互斥信号量
    if(xSemaphoreTake(xSemaphore_Mutex_Printf, portMAX_DELAY) == pdTRUE)
    {
        va_start(args, format);
        len = vprintf(format, args);
        va_end(args);   
        // 释放互斥信号量
        xSemaphoreGive(xSemaphore_Mutex_Printf);
        return len;
    }
    return -1;
}


