#include "led.h"
#include "main.h"

//LED灯初始化
//LED灯初始化
void LED_Config(void)
{
	//1.开启GPIOE端口的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE);
	
	//2.定义结构体
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	//3.给结构体变量赋值
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP; // 推挽输出
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5; // PE2-PE5
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
	
	//4.调用库函数初始化
	GPIO_Init(GPIOE, &GPIO_InitStruct);

	// 【关键补充】：初始化默认把这四个灯全部关掉（输出高电平）
	GPIO_SetBits(GPIOE, GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5);
}


//LED1开灯
void LED1_ON(void)
{	
#if (USE_STD_LIB==0)	
		//3.输出低电平,开灯  参考手册8.2.4
		GPIOE->ODR &=~(0x01<<2);   //GPIOE_ODR的位2清0	
#elif (USE_STD_LIB==1)	
//void GPIO_ResetBits(GPIO_TypeDef* GPIOx, u16 GPIO_Pin)	  中文固件库翻译手册10.2.10
		GPIO_ResetBits(GPIOE,GPIO_Pin_2);
#endif
}


//LED1关灯
void LED1_OFF(void)
{
#if (USE_STD_LIB==0)	
		//4.输出高电平,关灯  参考手册8.2.4
		GPIOE->ODR |=(0x01<<2);    //GPIOE_ODR的位2置1	
#elif (USE_STD_LIB==1)	
//void GPIO_SetBits(GPIO_TypeDef* GPIOx, u16 GPIO_Pin)	  中文固件库翻译手册10.2.9
		GPIO_SetBits(GPIOE,GPIO_Pin_2);
#endif	
}


//LED1翻转
void LED1_TOGGLE(void)
{
#if (USE_STD_LIB==0)	
	GPIOE->ODR ^=(0x01<<2);
#elif (USE_STD_LIB==1)
////方法1
////u8 GPIO_ReadOutputDataBit(GPIO_TypeDef* GPIOx, u16 GPIO_Pin)	 中文固件库翻译手册10.2.7
//	if(GPIO_ReadOutputDataBit(GPIOE,GPIO_Pin_2)==Bit_SET)
//	{//目前输出高电平,翻转输出低电平
////void GPIO_ResetBits(GPIO_TypeDef* GPIOx, u16 GPIO_Pin)	  中文固件库翻译手册10.2.10
//		GPIO_ResetBits(GPIOE,GPIO_Pin_2);		
//	}
//	else
//	{//目前输出低电平,翻转输出高电平
////void GPIO_SetBits(GPIO_TypeDef* GPIOx, u16 GPIO_Pin)	  中文固件库翻译手册10.2.9
//		GPIO_SetBits(GPIOE,GPIO_Pin_2);		
//	}
//方法2
//void GPIO_WriteBit(GPIO_TypeDef* GPIOx, u16 GPIO_Pin, BitAction BitVal)	 中文固件库翻译手册10.2.11
	GPIO_WriteBit(GPIOE,GPIO_Pin_2,(BitAction)(1-GPIO_ReadOutputDataBit(GPIOE,GPIO_Pin_2)));
#endif	
}

//LED2开灯
void LED2_ON(void)
{	
		//3.输出低电平,开灯  参考手册8.2.4
		GPIOE->ODR &=~(0x01<<3);   //GPIOE_ODR的位3清0		
}


//LED2关灯
void LED2_OFF(void)
{
		//4.输出高电平,关灯  参考手册8.2.4
		GPIOE->ODR |=(0x01<<3);    //GPIOE_ODR的位3置1	
}


//LED2翻转
void LED2_TOGGLE(void)
{
		GPIOE->ODR ^=(0x01<<3);
}

//LED3开灯
void LED3_ON(void)
{	
		//3.输出低电平,开灯  参考手册8.2.4
		GPIOE->ODR &=~(0x01<<4);   //GPIOE_ODR的位4清0		
}


//LED3关灯
void LED3_OFF(void)
{
		//4.输出高电平,关灯  参考手册8.2.4
		GPIOE->ODR |=(0x01<<4);    //GPIOE_ODR的位4置1	
}


//LED3翻转
void LED3_TOGGLE(void)
{
		GPIOE->ODR ^=(0x01<<4);
}

//LED4开灯
void LED4_ON(void)
{	
		//3.输出低电平,开灯  参考手册8.2.4
		GPIOE->ODR &=~(0x01<<5);   //GPIOE_ODR的位5清0		
}


//LED4关灯
void LED4_OFF(void)
{
		//4.输出高电平,关灯  参考手册8.2.4
		GPIOE->ODR |=(0x01<<5);    //GPIOE_ODR的位5置1	
}


//LED4翻转
void LED4_TOGGLE(void)
{
		GPIOE->ODR ^=(0x01<<5);
}


/*
目前PE5输出低电平
GPIOE->ODR               XXXX XXXX XX0X XXXX
(0x01<<5)                0000 0000 0010 0000
GPIOE->ODR ^= (0x01<<5)  XXXX XXXX XX1X XXXX

目前PE5输出高电平
GPIOE->ODR               XXXX XXXX XX1X XXXX
(0x01<<5)                0000 0000 0010 0000
GPIOE->ODR ^= (0x01<<5)  XXXX XXXX XX0X XXXX
*/


void RGB_Config(void)
{
	/*目的是实现PA6 PA7 PA8的亮灭的控制,最终选择通用推挽输出,2MHZ
	输入和输出的选择：向外控制是输出,向内检测是输入,所以选择输出
	推挽和开漏的选择：推挽可输出高/低电平,开漏只能低,结合电路推挽/开漏都可以,
		所以选择推挽。
	通用和复用的选择：操作ODR寄存器输出高低电平,都是通用
	速率的选择：都可以*/
#if (USE_STD_LIB==0)		
	//1.开启GPIOA端口的时钟,RGB灯接在PA6--PA8  参考手册6.3.6--6.3.8
	RCC->APB2ENR |=(0x01<<2);  //RCC_APB2ENR的位6置1
	//2.设置GPIO口的工作模式     参考手册8.2.1--8.2.2
	GPIOA->CRL &= ~(0xFFUL<<24);  //GPIOA->CRL的位31:24清0
	GPIOA->CRL |= (0x22UL<<24);   //GPIOA->CRL的位31:24写入0010	

	GPIOA->CRH &= ~(0x0F<<0);  //GPIOA->CRH的位3:0清0
	GPIOA->CRH |= (0x02<<0);   //GPIOA->CRH的位23:8写入0010	
#elif (USE_STD_LIB==1)	
	//1.开启GPIOA端口的时钟,RGB灯接在PA6--PA8  中文固件库翻译手册15.2.22
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	//2.定义结构体,给XXX_Init函数准备参数   中文固件库翻译手册10.2.3
//void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct)
	GPIO_InitTypeDef GPIO_InitStruct={0};  //名字无所谓
	
	//3.给结构体变量赋值
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;//GPIO口的工作模式 通用推挽输出  中文固件库翻译手册 Table 185
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6|GPIO_Pin_7|GPIO_Pin_8;//GPIO口引脚 中文固件库翻译手册 Table 183
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;//GPIO口速率 中文固件库翻译手册 Table 184
	
	//4.调用XXX_Init函数,将参数写入到寄存器中
	GPIO_Init(GPIOA,&GPIO_InitStruct);	
#endif	
}


void RGB_SHOW(void)
{
	static uint8_t RGB_State=0;
	switch(RGB_State)
	{
		case 0:
			RGB_R(1);RGB_G(0);RGB_B(0);
		  RGB_State=1;
			break;
		case 1:
			RGB_R(0);RGB_G(1);RGB_B(0);
		  RGB_State=2;			
			break;	
		case 2:
			RGB_R(0);RGB_G(0);RGB_B(1);
		  RGB_State=0;				
			break;			
		default:
			break;		
	}
}




