#include "spi.h"


/*实现SPI和W25Q64通信
PB12   FLASH_CS     通用推挽输出
PB13   SPI_SCK      复用推挽输出
PB14   SPI_MISO     浮空输入
PB15   SPI_MOSI     复用推挽输出
关于PB12的模式的确定：
  如果STM32作为从机，PB12必须是STM32的片选引脚，配置成输入模式
	如果STM32作为主机，我们只需要输出高低电平的片选功能，随便一个
	IO口可以，如果使用PB12作为从机的片选，需要配置成通用推挽输出
	看官方例程,
*/
void SPI_Config(void)
{
	//1.开启GPIOB端口的时钟
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE); //中文固件库翻译手册  15.2.22
		
	//2.定义结构体,给XXX_Init函数准备参数
	GPIO_InitTypeDef GPIO_InitStruct={0}; //变量名无所谓
	
	//3.给结构体赋值
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;//引脚模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12;//待设置的引脚
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;//引脚的速率
	
	//4.调用XXX_Init函数,将参数写入到寄存器中
	GPIO_Init(GPIOB,&GPIO_InitStruct);	
	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;//引脚模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_13|GPIO_Pin_15;//待设置的引脚	
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;//引脚的速率,SPI速率最大18M(数据手册首页)
	GPIO_Init(GPIOB,&GPIO_InitStruct);	
	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;//引脚模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_14;//待设置的引脚	
	GPIO_Init(GPIOB,&GPIO_InitStruct);

	//5.开启SPI的时钟
//void RCC_APB2PeriphClockCmd(uint32_t RCC_APB2Periph, FunctionalState NewState);   stm32f10x_rcc.h 693行
//void RCC_APB1PeriphClockCmd(uint32_t RCC_APB1Periph, FunctionalState NewState);		
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2,ENABLE);
	
	//6.定义SPI的结构体
//void SPI_Init(SPI_TypeDef* SPIx, SPI_InitTypeDef* SPI_InitStruct);	
	SPI_InitTypeDef SPI_InitStruct={0};

	//7.给结构体赋值
	SPI_InitStruct.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2;//速率,根据从设备确定,W25Q64手册中文描述支持80M
/*根据数据手册图1,SPI2挂载在APB1总线(36M),至少是2分频,也就是36M/2=18M*/		
	SPI_InitStruct.SPI_CPHA = SPI_CPHA_2Edge;//时钟相位,根据从设备确定  W25Q64手册中文描述,支持模式0和3
	SPI_InitStruct.SPI_CPOL = SPI_CPOL_High;//时钟极性,根据从设备确定  W25Q64手册中文描述,支持模式0和3
//	SPI_InitStruct.SPI_CRCPolynomial = //CRC校验,可以选择不使用,
	SPI_InitStruct.SPI_DataSize = SPI_DataSize_8b;//数据位的宽度,根据从设备确定  W25Q64手册中文描述,支持8位数据宽度
	SPI_InitStruct.SPI_Direction = SPI_Direction_2Lines_FullDuplex; //双线双向全双工
	SPI_InitStruct.SPI_FirstBit = SPI_FirstBit_MSB;//高/低位先发,根据从设备确定 W25Q64手册中文描述,支持高位先发
	SPI_InitStruct.SPI_Mode = SPI_Mode_Master;//作为主机
	SPI_InitStruct.SPI_NSS = SPI_NSS_Soft; //软件模式,NSS作为普通IO口使用
	//(1).参考手册 8.1.11  (2).参考官方例程序
	
	//8.调用XXX_Init将参数写入到寄存器中
	SPI_Init(SPI2,&SPI_InitStruct);
	
	//9.将外设使能
//void SPI_Cmd(SPI_TypeDef* SPIx, FunctionalState NewState);	
	SPI_Cmd(SPI2,ENABLE);
	
	//10.把片选拉高,避免从机被选中
	GPIO_SetBits(GPIOB,GPIO_Pin_12);  		
}


//单字节的发送和接收函数
uint8_t SPI_Send_Rec_Byte(uint8_t Byte)
{
	uint8_t Data=0;
//FlagStatus SPI_I2S_GetFlagStatus(SPI_TypeDef* SPIx, uint16_t SPI_I2S_FLAG);
//void SPI_I2S_ClearFlag(SPI_TypeDef* SPIx, uint16_t SPI_I2S_FLAG);	
	//1.检测上一次是否发完
	while(SPI_I2S_GetFlagStatus(SPI2,SPI_I2S_FLAG_TXE)!=SET)
		{//上一次数据还未发送完成,等待发送完成
	}
//void SPI_I2S_SendData(SPI_TypeDef* SPIx, uint16_t Data);	
	//2.上一次发送完成,发送新的数据
	SPI_I2S_SendData(SPI2,Byte);
	//3.清除接收完成标志位
	//参数手册 23.3.7描述，当写入SPI_DR时， TXE标志被清除		
	//4.检测是否收到新的数据
	while(SPI_I2S_GetFlagStatus(SPI2,SPI_I2S_FLAG_RXNE)!=SET)
		{//未接收到新的数据,等待接收完成
	}	
	//5.接收到新的数据,返回收到的结果
//uint16_t SPI_I2S_ReceiveData(SPI_TypeDef* SPIx);		
	Data=SPI_I2S_ReceiveData(SPI2);
	//6.清除标志位 
	//参数手册 23.3.7描述，读SPI_DR寄存器将清除RXNE	
	return Data;
}


