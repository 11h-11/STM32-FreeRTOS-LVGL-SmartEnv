#include "soft_iic.h"
#include "delay.h"

//模拟(软件)IIC的初始化
/*
SCL   PB6   通用开漏输出  
SDA   PB7   通用开漏输出
*/
void SOFT_IIC_Config(void)
{
	//1.开启GPIOB端口的时钟  
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE); //中文固件库翻译手册  15.2.22
		
	//2.定义结构体,给XXX_Init函数准备参数
	GPIO_InitTypeDef GPIO_InitStruct={0}; //变量名无所谓
	
	//3.给结构体赋值
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;//引脚模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6|GPIO_Pin_7;//待设置的引脚
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;//引脚的速率
	
	//4.调用XXX_Init函数,将参数写入到寄存器中
	GPIO_Init(GPIOB,&GPIO_InitStruct);	
	
	//5.释放总线
	SOFT_IIC_W_SDA(1);
	SOFT_IIC_W_SCL(1);	
}

//控制SCL输出高低电平
void SOFT_IIC_W_SCL(uint8_t BitValue)
{
	GPIO_WriteBit(GPIOB,GPIO_Pin_6,(BitAction)BitValue);
	Delay_us(10);
}


//控制SDA输出高低电平
void SOFT_IIC_W_SDA(uint8_t BitValue)
{
	GPIO_WriteBit(GPIOB,GPIO_Pin_7,(BitAction)BitValue);
	Delay_us(10);
}


//读取SDA输出高低电平
uint8_t SOFT_IIC_R_SDA(void)
{
	uint8_t BitValue=0;
	BitValue=GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_7);
	Delay_us(10);
	return BitValue;
}

//起始信号
void SOFT_IIC_START(void)
{
	//初始化之后,两根线都是高电平;结束之后再次开始,两根线也都是高电平
	SOFT_IIC_W_SDA(0);
	SOFT_IIC_W_SCL(0);	
}

//结束信号
void SOFT_IIC_STOP(void)
{
	//6段中,除了停止信号SCL都以低电平结束
	SOFT_IIC_W_SDA(0);	//拉低是为了创造SDA上升沿
	SOFT_IIC_W_SCL(1);	
	SOFT_IIC_W_SDA(1);	
}

//发送1个字节
void SOFT_IIC_SendByte(uint8_t Byte)
{
	uint8_t BitValue=0;	
	//6段中,除了停止信号SCL都以低电平结束
	for(uint8_t i=0;i<8;i++)
	{//高位先发
		BitValue=Byte>>(7-i);  //把待发送的位移到最低位
		BitValue=BitValue&0x01;  //最低位(待发送的位)保留,其他位清0
		SOFT_IIC_W_SDA(BitValue); //根据要发送的数据,控制SDA的电平
		SOFT_IIC_W_SCL(1); //产生高电平,让从机读取SDA的电平
		SOFT_IIC_W_SCL(0); //产生低电平,准备发送下一位数据		
	}
}

//接收1个字节
uint8_t SOFT_IIC_RecByte(void)
{
	//6段中,除了停止信号SCL都以低电平结束	
	uint8_t Byte=0;	
	uint8_t BitValue=0;		
	SOFT_IIC_W_SDA(1); //释放SDA,让从机控制这根线的高低电平	
	for(uint8_t i=0;i<8;i++)
	{//高位先发	
		SOFT_IIC_W_SCL(1); //产生高电平,让主机读取SDA的电平	
		BitValue=	SOFT_IIC_R_SDA(); //主机读取SDA的电平
		Byte |= BitValue<<(7-i);  //将数据移到对应的位
		SOFT_IIC_W_SCL(0);	//产生低电平,让从机控制这根线的高低电平,发送下一位	
	}
	return Byte;
}
/*假如第1次收到高电平 i=0;
BitValue=0x01
BitValue<<(7-i)            10000000
Byte |= BitValue<<(7-i) 
Byte               0000 0000
BitValue<<(7-i)    1000 0000
结果               1000 0000
假如第2次收到高电平 i=1;
BitValue=0x01
BitValue<<(7-i)            01000000
Byte |= BitValue<<(7-i) 
Byte               1000 0000
BitValue<<(7-i)    0100 0000
结果               1100 0000
假如第3次收到低电平 i=2;
BitValue=0x00
BitValue<<(7-i)            00000000
Byte |= BitValue<<(7-i) 
Byte               1100 0000
BitValue<<(7-i)    0000 0000
结果               1100 0000
*/

//发送应答
//参数1  发送应答信号   0  发送非应答信号
void SOFT_IIC_SendACK(uint8_t ACK)
{
	//6段中,除了停止信号SCL都以低电平结束
	if(ACK==1)
	{//发送应答信号
		SOFT_IIC_W_SDA(0); //产生应答信号
	}
	else
	{
		SOFT_IIC_W_SDA(1); //产生非应答信号		
	}
	SOFT_IIC_W_SCL(1); //产生高电平,让从机读取SDA的电平,读取应答信号
	SOFT_IIC_W_SCL(0); //产生低电平		
}



//接收应答
//返回值1  收到应答信号   0  未收到应答信号
uint8_t SOFT_IIC_RecACK(void)
{
	//6段中,除了停止信号SCL都以低电平结束	
	uint8_t BitValue=0;		
	SOFT_IIC_W_SDA(1); //释放SDA,让从机控制这根线的高低电平		
	SOFT_IIC_W_SCL(1); //产生高电平,让主机读取SDA的电平,读取应答信号
	BitValue = SOFT_IIC_R_SDA(); //主机读取SDA的电平,读取应答信号
	SOFT_IIC_W_SCL(0); //产生低电平	
	if(BitValue==1)
	{//未收到应答信号
		return 0;
	}
	else
	{//收到应答信号
		return 1;		
	}
}



