#include "relay.h"
#include "main.h"

void Relay_Config(void)
{
	/*目的是实现控制继电器通断,最终选择通用推挽输出,2MHZ
	输入和输出的选择：向外控制是输出,向内检测是输入,所以选择输出
	推挽和开漏的选择：推挽可输出高/低电平,开漏只能低,结合电路推挽/开漏都可以,
		所以选择推挽。
	通用和复用的选择：操作ODR寄存器输出高低电平,都是通用
	速率的选择：都可以*/
#if (USE_STD_LIB==0)
	//1.开启GPIOA端口的时钟,继电器接在PA11  参考手册6.3.6--6.3.8
	RCC->APB2ENR |=(0x01<<2);  //RCC_APB2ENR的位2置1
	//2.设置GPIO口的工作模式     参考手册8.2.1--8.2.2
	GPIOA->CRH &= ~(0x0F<<12);  //GPIOA_CRH的位15:12清0
	GPIOA->CRH |= (0x02<<12);   //GPIOE_CRL的位15:12写入0010	
#elif (USE_STD_LIB==1)
	//1.开启GPIOA端口的时钟,继电器接在PA11  中文固件库翻译手册15.2.22
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	//2.定义结构体,给XXX_Init函数准备参数   中文固件库翻译手册10.2.3
//void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct)
	GPIO_InitTypeDef GPIO_InitStruct={0};  //名字无所谓
	
	//3.给结构体变量赋值
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;//GPIO口的工作模式 通用推挽输出  中文固件库翻译手册 Table 185
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11;//GPIO口引脚 中文固件库翻译手册 Table 183
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;//GPIO口速率 中文固件库翻译手册 Table 184
	
	//4.调用XXX_Init函数,将参数写入到寄存器中
	GPIO_Init(GPIOA,&GPIO_InitStruct);	
#endif	
}


