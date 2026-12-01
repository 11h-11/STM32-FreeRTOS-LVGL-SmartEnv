#include "bh1750.h"
#include "soft_iic.h"
#include "stdio.h"
#include "hard_iic.h"

void BH1750_Config(void)
{
//为啥发0x01和0x10,BH1750手册测量程序步骤和指令集合结构和实例1	
#if (BH1750_IIC_TYPE==0)		
	SOFT_IIC_Config();
#elif (BH1750_IIC_TYPE==1)
	HARD_IIC_Config();
#endif
	BH1750_SendCMD(0x01);   //通电指令
	BH1750_SendCMD(0x10);   //连续高分辨率测量指令	
}

//给BH1750发送命令
//按照BH1750的手册实例1进行编程	
void BH1750_SendCMD(uint8_t cmd)
{
#if (BH1750_IIC_TYPE==0)
	SOFT_IIC_START();
#if (BH1750_ADDR_TYPE==0)	
	SOFT_IIC_SendByte(BH1750_ADDR<<1+IIC_WRITE_Bit);  //7位器件地址+读写位
#elif (BH1750_ADDR_TYPE==1)
	SOFT_IIC_SendByte(BH1750_ADDR+IIC_WRITE_Bit);
#endif
	SOFT_IIC_RecACK();
	SOFT_IIC_SendByte(cmd);   //发送命令
	SOFT_IIC_RecACK();
	SOFT_IIC_STOP();
#elif (BH1750_IIC_TYPE==1)
//按照参考手册图245编程
//void I2C_GenerateSTART(I2C_TypeDef* I2Cx, FunctionalState NewState);
	//1.产生起始信号
	I2C_GenerateSTART(I2C1,ENABLE);	
	//2.确认起始信号是否产生成功,检测EV5标志位,未检测到一直等
//ErrorStatus I2C_CheckEvent(I2C_TypeDef* I2Cx, uint32_t I2C_EVENT);	
	while(I2C_CheckEvent(I2C1,I2C_EVENT_MASTER_MODE_SELECT)!=SUCCESS);
	//3.发送器件地址+读写位(写)   BH1750_ADDR必须是0x46,因为内部没有移位的操作
//void I2C_Send7bitAddress(I2C_TypeDef* I2Cx, uint8_t Address, uint8_t I2C_Direction);	
#if (BH1750_ADDR_TYPE==0)	
	I2C_Send7bitAddress(I2C1,BH1750_ADDR<<1,I2C_Direction_Transmitter);  //7位器件地址+读写位
#elif (BH1750_ADDR_TYPE==1)
	I2C_Send7bitAddress(I2C1,BH1750_ADDR,I2C_Direction_Transmitter);
#endif
	//4.检测EV6标志位,未检测到一直等,函数参数没有EV8_1
	while(I2C_CheckEvent(I2C1,I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED)!=SUCCESS);	
	//5.发送数据
//void I2C_SendData(I2C_TypeDef* I2Cx, uint8_t Data);	
	I2C_SendData(I2C1,cmd);
	//6.检测EV8_2标志位,未检测到一直等
	while(I2C_CheckEvent(I2C1,I2C_EVENT_MASTER_BYTE_TRANSMITTED)!=SUCCESS);	
//7.发送停止信号
//void I2C_GenerateSTOP(I2C_TypeDef* I2Cx, FunctionalState NewState);	
	I2C_GenerateSTOP(I2C1,ENABLE);

#endif
}

//接收测量结果
//按照BH1750的手册实例1进行编程
float BH1750_Handle(void)
{
	uint8_t Buff[2]={0};	
#if (BH1750_IIC_TYPE==0)	
	SOFT_IIC_START();	
#if (BH1750_ADDR_TYPE==0)	
	SOFT_IIC_SendByte(BH1750_ADDR<<1+IIC_READ_Bit);  //7位器件地址+读写位
#elif (BH1750_ADDR_TYPE==1)
	SOFT_IIC_SendByte(BH1750_ADDR+IIC_READ_Bit);
#endif
	SOFT_IIC_RecACK();
	Buff[0]=SOFT_IIC_RecByte();
	SOFT_IIC_SendACK(1);
	Buff[1]=SOFT_IIC_RecByte();	
	SOFT_IIC_SendACK(0);	
	SOFT_IIC_STOP();	
#elif (BH1750_IIC_TYPE==1)
//按照参考手册图246编程
//void I2C_GenerateSTART(I2C_TypeDef* I2Cx, FunctionalState NewState);
	//1.产生起始信号
	I2C_GenerateSTART(I2C1,ENABLE);	
	//2.确认起始信号是否产生成功,检测EV5标志位,未检测到一直等
//ErrorStatus I2C_CheckEvent(I2C_TypeDef* I2Cx, uint32_t I2C_EVENT);	
	while(I2C_CheckEvent(I2C1,I2C_EVENT_MASTER_MODE_SELECT)!=SUCCESS);	
	//3.发送器件地址+读写位(读)   BH1750_ADDR必须是0x46,因为内部没有移位的操作
//void I2C_Send7bitAddress(I2C_TypeDef* I2Cx, uint8_t Address, uint8_t I2C_Direction);	
#if (BH1750_ADDR_TYPE==0)	
	I2C_Send7bitAddress(I2C1,BH1750_ADDR<<1,I2C_Direction_Receiver);  //7位器件地址+读写位
#elif (BH1750_ADDR_TYPE==1)
	I2C_Send7bitAddress(I2C1,BH1750_ADDR,I2C_Direction_Receiver);
#endif
	//4.检测EV6标志位,未检测到一直等,函数参数没有EV8_1
	while(I2C_CheckEvent(I2C1,I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED)!=SUCCESS);	
	//5.检测EV7标志位,确定数据是否到来,没到来一直等
	while(I2C_CheckEvent(I2C1,I2C_EVENT_MASTER_BYTE_RECEIVED)!=SUCCESS);	
	//6.来了就接收数据
//uint8_t I2C_ReceiveData(I2C_TypeDef* I2Cx);	
	Buff[0]=I2C_ReceiveData(I2C1);
	//参考手册 图246位置上面的关闭通信文字描述
	//7.收到倒数第二个字节之后,关闭自动应答,这样收到最后1个字节之后,产生非应答
//void I2C_AcknowledgeConfig(I2C_TypeDef* I2Cx, FunctionalState NewState);
	I2C_AcknowledgeConfig(I2C1,DISABLE);
	//8.收到倒数第二个字节之后,使能停止信号,停止信号不会立马发出,收到最后1个字节之后,产生停止信号
//void I2C_GenerateSTOP(I2C_TypeDef* I2Cx, FunctionalState NewState);	
	I2C_GenerateSTOP(I2C1,ENABLE);
	//9.检测EV7标志位,确定数据是否到来,没到来一直等
	while(I2C_CheckEvent(I2C1,I2C_EVENT_MASTER_BYTE_RECEIVED)!=SUCCESS);	
	//10.来了就接收数据
//uint8_t I2C_ReceiveData(I2C_TypeDef* I2Cx);	
	Buff[1]=I2C_ReceiveData(I2C1);
	//11.开启自动应答,方便后续的通信
//void I2C_AcknowledgeConfig(I2C_TypeDef* I2Cx, FunctionalState NewState);
	I2C_AcknowledgeConfig(I2C1,ENABLE);
#endif
	float lux_value = ((Buff[0]<<8)+Buff[1])/1.2;
//	printf("BH1750的光照值=%.2flx\r\n", lux_value);
	
	return lux_value; // 返回真实的光照度数据
}
