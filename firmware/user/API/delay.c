#include "delay.h"


/*构造时间点任务作用：使while不需要调用阻塞延时
构造时间点任务步骤
1.定义数组
uint16_t LED_Period[2]={0,1000};     //成员1：初始值(在定时器累加)  成员2：周期值(一般不变)
2.在中断服务函数中累加第一个成员，可以选择系统定时器
  LED_Period[0]++;
3.在delay.h文件中，声明该数组
	extern uint16_t LED_Period[2];
4.在main函数，编写调用周期
		if(LED_Period[0]>=LED_Period[1])
		{
			LED_Period[0]=0;  //一定要有这句话
		}	
5.对应的定时器一定要初始化，如果使用系统定时器，要调用系统定时器初始化，SysTick_Config(SystemCoreClock/1000);*/


uint64_t system_time=0;        //表示系统运行时间
uint16_t LED_Period[2]={0,1000};     //成员1：初始值(在定时器累加)  成员2：周期值(一般不变)
uint16_t KEY_Period[2]={0,10};
uint16_t ADC_Period[2]={0,2000};
uint16_t RGB_B_Period[2]={0,10};
uint16_t DHT_Period[2]={0,2000};
uint16_t BH1750_Period[2]={0,2000};
uint16_t PUB_Period[2]={0,20000};


/*单片机主频是72MHZ,那么执行1条机器指令所需时间t=1/72000000s
连续执行72条机器指令,所需时间T=72t=72*(1/72000000s)=1us
__NOP就是1个机器指令
*/
//延时1us
void Delay_1us(void)
{
	__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
	__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
	__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
	__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();	
	__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
	__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
	__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
	__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();	
	__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();		
}

//延时指定的us数
void Delay_us(uint16_t time)
{//i一定要给初值,同时注意变量类型
	for(uint16_t i=0;i<time;i++)
	{
		Delay_1us();
	}
}

//延时指定的ms数
void Delay_ms(uint16_t time)
{//i一定要给初值,同时注意变量类型
	uint32_t Time=time*1000;    //ms变成us
	for(uint32_t i=0;i<Time;i++)
	{
		Delay_1us();
	}	
}


//系统定时器构造准确ms延时
void Delay_ms_systick(uint16_t time)
{
	uint64_t Time = system_time+time;
	while(Time>=system_time)
	{//延时时间未到
	}
}


/*
1.必须调用初始化   SysTick_Config(SystemCoreClock/1000);
2.按照指定周期自动调用
3.把stm32f10x_it.c中的相同函数名的函数屏蔽掉
*/
//void SysTick_Handler(void)
//{
//	system_time++;
//	LED_Period[0]++;
//	KEY_Period[0]++;
//	ADC_Period[0]++;
//	RGB_B_Period[0]++;
//	DHT_Period[0]++;	
//	BH1750_Period[0]++;
//	PUB_Period[0]++;
//}




