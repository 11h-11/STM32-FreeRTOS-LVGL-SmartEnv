#include "rtc.h"
#include "time.h"

struct tm Set_Time={0,8,14,12,8-1,2026-1900};  //待设置的时间结构体
uint32_t Set_Time_Cnt=0;   //待设置的时间
struct tm *Now_Time=&Set_Time;   //当前时间结构体
uint32_t Now_Time_Cnt=0;   //当前时间戳

void RTC_Config(void)
{
	//1.开启PWR和BKP的时钟,参考手册16.1描述,参考手册6.3.8的位28:27置1
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR | RCC_APB1Periph_BKP, ENABLE);

  //2.使能对后备寄存器和RTC的访问,参考手册16.1描述,参考手册4.4.1的PWR_CR的位8置1
  PWR_BackupAccessCmd(ENABLE);

  //3.使能LSE,参考手册6.3.9的位0置1
  RCC_LSEConfig(RCC_LSE_ON);
  
	//4.等待LSE起振就绪,等待参考手册6.3.9的位1置1
  while (RCC_GetFlagStatus(RCC_FLAG_LSERDY) == RESET)
  {}

	//5.选择LSE作为RTC的时钟源,参考手册6.3.9的位9:8写入01
  RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);

  //6.使能RTC时钟,参考手册6.3.9的位15置1
  RCC_RTCCLKCmd(ENABLE);

  //7.等待时钟同步完成,参考手册16.3.3描述,等待参考手册16.4.2的位3置1
  RTC_WaitForSynchro();

  //8.等待上一次操作完成,参考手册16.3.4描述,等待参考手册16.4.2的位5置1
  RTC_WaitForLastTask();

  //9.设置预分频值,操作16.4.3
  RTC_SetPrescaler(32767); /* RTC period = RTCCLK/RTC_PR = (32.768 KHz)/(32767+1) */
//分频之后的频率f=32768HZ/32768=1HZ
		
  //8.等待上一次操作完成,参考手册16.3.4描述,等待参考手册16.4.2的位5置1
  RTC_WaitForLastTask();	
		
	//9.定义NVIC的结构体
  NVIC_InitTypeDef NVIC_InitStructure={0};

  //10.给结构体赋值
  NVIC_InitStructure.NVIC_IRQChannel = RTC_IRQn;
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
  NVIC_Init(&NVIC_InitStructure);		
		
	//11使能秒中断,
  RTC_ITConfig(RTC_IT_SEC, ENABLE);

  //12.等待上一次操作完成,参考手册16.3.4描述,等待参考手册16.4.2的位5置1
  RTC_WaitForLastTask();	

  //13.设置时间
	Time_Adjust();
}

uint8_t Sencond_Flag=0;  //秒标志  

void RTC_IRQHandler(void)
{
  if (RTC_GetITStatus(RTC_IT_SEC) != RESET)
  {
		Sencond_Flag=1;
    RTC_ClearITPendingBit(RTC_IT_SEC);
    RTC_WaitForLastTask();
  }
}


void Time_Adjust(void)
{
  //1.等待上一次操作完成,参考手册16.3.4描述,等待参考手册16.4.2的位5置1
  RTC_WaitForLastTask();
  //2.设置计数值
	Set_Time_Cnt=mktime(&Set_Time);  //将时间戳转换成秒数
  RTC_SetCounter(Set_Time_Cnt);
  //3.等待上一次操作完成,参考手册16.3.4描述,等待参考手册16.4.2的位5置1
  RTC_WaitForLastTask();
}


