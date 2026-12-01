#include "hard_iic.h"


//硬件IIC的初始化
/*
主要分为两大部分   
GPIO  复用开漏模式   1.参考手册8.1.11   2.官方例程
IIC
*/

void HARD_IIC_Config(void)
{
	//1.开启GPIOB端口的时钟  
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE); //中文固件库翻译手册  15.2.22
		
	//2.定义结构体,给XXX_Init函数准备参数
	GPIO_InitTypeDef GPIO_InitStruct={0}; //变量名无所谓
	
	//3.给结构体赋值
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_OD;//引脚模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6|GPIO_Pin_7;//待设置的引脚
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;//引脚的速率
	
	//4.调用XXX_Init函数,将参数写入到寄存器中
	GPIO_Init(GPIOB,&GPIO_InitStruct);

	//5.开启IIC1的时钟
//void RCC_APB2PeriphClockCmd(uint32_t RCC_APB2Periph, FunctionalState NewState);   stm32f10x_rcc.h 693行
//void RCC_APB1PeriphClockCmd(uint32_t RCC_APB1Periph, FunctionalState NewState);		
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1,ENABLE);
	
	//6.定义IIC的结构体
//void I2C_Init(I2C_TypeDef* I2Cx, I2C_InitTypeDef* I2C_InitStruct);
	I2C_InitTypeDef I2C_InitStruct={0};
	
	//7.给结构体赋值
	I2C_InitStruct.I2C_Ack = I2C_Ack_Enable;  //开启自动应答，接收到1个字节之后,自动发送应答信号
	I2C_InitStruct.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit; //7位地址
	I2C_InitStruct.I2C_ClockSpeed = 100000;   //STM32最大支持400KHz
	I2C_InitStruct.I2C_DutyCycle = I2C_DutyCycle_2; //该参数快速模式（时钟工作频率高于 100KHz）下才有意义。
	I2C_InitStruct.I2C_Mode = I2C_Mode_I2C;  //IIC模式
	I2C_InitStruct.I2C_OwnAddress1 = 0;//STM32的IIC自身地址,STM32作为从设备才用

	//8.调用XXX_Init将参数写入到寄存器中
	I2C_Init(I2C1,&I2C_InitStruct);
	
	//9.使能IIC的外设
//void I2C_Cmd(I2C_TypeDef* I2Cx, FunctionalState NewState);	
	I2C_Cmd(I2C1,ENABLE);
}



