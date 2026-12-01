#include "dht.h"
#include "delay.h"
#include "stdio.h"
#include "FreeRTOS.h"
#include "task.h"

DHT Dht;

/*
1.根据硬件原理图,DHT11接单片机的PG11
2.IO模式的选择
   (1)开漏输出   (2)通用推挽输出和浮空输入两种模式切换
*/
void DHT_Config(void)
{
	//1.开启GPIOG端口的时钟  
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOG,ENABLE); //中文固件库翻译手册  15.2.22
		
	//2.定义结构体,给XXX_Init函数准备参数
	GPIO_InitTypeDef GPIO_InitStruct={0}; //变量名无所谓
	
	//3.给结构体赋值
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;//引脚模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11;//待设置的引脚
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;//引脚的速率
	
	//4.调用XXX_Init函数,将参数写入到寄存器中
	GPIO_Init(GPIOG,&GPIO_InitStruct);	
	
	//5.释放总线
	GPIO_SetBits(GPIOG,GPIO_Pin_11);  //中文固件库翻译手册 10.2.9	
}

//DHT11处理函数
//DHT11正常执行的过程中,不能打印printf,会耽误时间,导致时序错乱
uint8_t DHT_Handle(void)
{
	uint8_t time_out=0;  //超时时间
	uint8_t i,j;
	uint8_t Buff[5]={0};
	uint8_t Data_Cs;
	//1.主机产生开始信号  执行完这步 刚到位置1
	GPIO_ResetBits(GPIOG,GPIO_Pin_11);  //中文固件库翻译手册 10.2.9	
	//2.延时指定的时间   执行完这步 刚到位置2
	vTaskDelay(20);
	//3.释放总线  
	GPIO_SetBits(GPIOG,GPIO_Pin_11);  //中文固件库翻译手册 10.2.9	
	
	// --- 从这里开始进入微秒级高精度时序，关闭FreeRTOS调度中断 ---
    taskENTER_CRITICAL();
	
	//4.检测响应信号的低电平,在响应信号未到来之前,一直是高电平
	while(GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_11)==Bit_SET)
	{//未检测到响应信号低电平部分
		time_out++;
		Delay_us(1);
		if(time_out>=100)
		{//等待100us,仍未等到响应信号低电平部分,超时退出,返回失败
			return 0;
		}
	}
	//执行完上述步骤 刚到位置3
	//5.检测响应信号的高电平,在响应信号高电平未到来之前,一直是低电平
	time_out=0;
	while(GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_11)==Bit_RESET)
	{//未检测到响应信号高电平部分
		time_out++;
		Delay_us(1);
		if(time_out>=100)
		{//等待100us,仍未等到响应信号高电平部分,超时退出,返回失败
			//等待的100us中,83us是正常的响应信号的低电平部分,剩下17us等待响应信号高电平
			return 0;
		}
	}	
	//执行完上述步骤 刚到位置4
	for(i=0;i<5;i++)
	{
		for(j=0;j<8;j++)
		{
			//6.检测数据位的低电平,在数据位的低电平未到来之前,一直是高电平	
			time_out=0;	
			while(GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_11)==Bit_SET)
			{//未检测到数据位低电平部分
				time_out++;
				Delay_us(1);
				if(time_out>=100)
				{//等待100us,仍未等到数据位低电平部分,超时退出,返回失败
				 //等待的100us中,87us是正常的响应信号的高电平部分,剩下13us等待数据位的低电平			
					return 0;
				}
			}	
			//执行完上述步骤 刚到位置5	
			//7.检测数据位的高电平,在数据位高电平未到来之前,一直是低电平
			time_out=0;
			while(GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_11)==Bit_RESET)
			{//未检测到数据位高电平部分
				time_out++;
				Delay_us(1);
				if(time_out>=100)
				{//等待100us,仍未等到数据位高电平部分,超时退出,返回失败
					//等待的100us中,54us是正常的数据位的低电平部分,剩下46us等待数据位高电平
					return 0;
				}
			}	
			//执行完上述步骤 刚到位置6	
			Delay_us(30);  //对着手册的数据0和数据1的图查看，延时30us区分数据0和数据1,高位先出
			if(GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_11)==Bit_RESET)
			{//数据 
				Buff[i] &= ~(0x01<<(7-j));
			}
			else
			{//数据1
				Buff[i] |= (0x01<<(7-j));
			}
		}
	}
	
	// --- 数据读取完毕，退出临界区恢复系统调度 ---
    taskEXIT_CRITICAL();
	
	//8.判断校验是否通过
	Data_Cs = Buff[0]+Buff[1]+Buff[2]+Buff[3];
	if(Data_Cs==Buff[4])
	{//校验通过
		if((Buff[3]&0x80)!=0)
		{//负温
			Dht.Tem = 0-(Buff[2] + (Buff[3]&0x7F)*0.1);
		}
		else 
		{//正温
			Dht.Tem = Buff[2] + Buff[3]*0.1;		
		}
		Dht.Hum = Buff[0];
//		printf("温度=%.1f,湿度=%d\r\n",Dht.Tem,Dht.Hum);
		return 1;			
	}
	else
	{
//		printf("DHT11校验不通过\r\n");
		return 0;
	}
}


/*
j=0   收到数据0
(0x01<<(7-j))             1000 0000
~(0x01<<(7-j))            0111 1111
Buff[i]                   XXXX XXXX
Buff[i] &= ~(0x01<<(7-j)) 0XXX XXXX
j=1   收到数据1
(0x01<<(7-j))             0100 0000
Buff[i]                   0XXX XXXX
Buff[i]	|= 	(0x01<<(7-j)) 01XX XXXX
*/

