 #include "key.h"
#include "delay.h"
#include "led.h"
#include "relay.h"
#include "main.h"
#include "uart1.h"
#include "stdio.h"
#include "pwm.h"
#include "w25q64.h"
#include "string.h"
#include "lvgl_app.h"

//按键的初始化
void KEY_Config(void)
{
#if (USE_STD_LIB==0)		
	//1.开启GPIOA和GPIOC的端口时钟,KEY接在PA0 PC4 PC5 PC6  参考手册6.3.6--6.3.8
//	RCC->APB2ENR |=(0x01<<2);  //RCC_APB2ENR的位2置1
//	RCC->APB2ENR |=(0x01<<4);  //RCC_APB2ENR的位4置1	
	RCC->APB2ENR |=(0x05<<2);  //RCC_APB2ENR的位2,位4置1
	
	//2.设置GPIO口工作模式      参考手册8.2.1--8.2.2
	GPIOA->CRL &= ~(0x0F<<0);  //GPIOA_CRL的位3:0清0
	GPIOA->CRL |= (0x04<<0);   //GPIOA_CRL的位3:0写入0100
	
	GPIOC->CRL &= ~(0x0FFF<<16);  //GPIOC_CRL的位27:16清0
	GPIOC->CRL |= (0x0444<<16);   //GPIOC_CRL的位27:16写入0100	
#elif (USE_STD_LIB==1)
	//1.开启GPIOA和GPIOC的端口时钟,KEY接在PA0 PC4 PC5 PC6  参考手册6.3.6--6.3.8  中文固件库翻译手册15.2.22
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOC,ENABLE);
	
	//2.定义结构体,给XXX_Init函数准备参数   中文固件库翻译手册10.2.3
//void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct)
	GPIO_InitTypeDef GPIO_InitStruct={0};  //名字无所谓
	
	//3.给结构体变量赋值
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;//GPIO口的工作模式 浮空输入  中文固件库翻译手册 Table 185
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;//GPIO口引脚 中文固件库翻译手册 Table 183
//	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;//GPIO口速率,输入不配置  中文固件库翻译手册 Table 184
	
	//4.调用XXX_Init函数,将参数写入到寄存器中
	GPIO_Init(GPIOA,&GPIO_InitStruct);	
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6;//GPIO口引脚 中文固件库翻译手册 Table 183
	GPIO_Init(GPIOC,&GPIO_InitStruct);
#endif
}


//按键扫描函数
/*返回值
0   无按键按下
1   按键1短按，并松手
2   按键2短按，并松手
3   按键3短按，并松手
4   按键4短按，并松手
5   按键1长按，并松手
6   按键2长按，并松手
7   按键3长按，并松手
8   按键4长按，并松手
*/
uint8_t KEY_Scan(void)
{
#if (USE_STD_LIB==0)	
	uint8_t KEY_Value=0;
	if((GPIOA->IDR & (0x01<<0))!=0x00)
	{//按下按下了
		Delay_ms(10);   //延时消抖
		if((GPIOA->IDR & (0x01<<0))!=0x00)
		{//再次确认是否按下
			while((GPIOA->IDR & (0x01<<0))!=0x00)
			{//按下还未松手,等待
				
			}
			//按下并松手
			KEY_Value=1;			
		}				
	}
	if((GPIOC->IDR & (0x01<<4))==0x00)
	{//按下按下了
		Delay_ms(10);   //延时消抖	
		if((GPIOC->IDR & (0x01<<4))==0x00)
		{//再次确认是否按下
			while((GPIOC->IDR & (0x01<<4))==0x00)
			{//按下还未松手,等待
				
			}
			//按下并松手
			KEY_Value=2;	
		}				
	}	
	if((GPIOC->IDR & (0x01<<5))==0x00)
	{//按下按下了
		Delay_ms(10);   //延时消抖	
		if((GPIOC->IDR & (0x01<<5))==0x00)
		{//再次确认是否按下
			while((GPIOC->IDR & (0x01<<5))==0x00)
			{//按下还未松手,等待
				
			}
			//按下并松手
			KEY_Value=3;	
		}				
	}		
	if((GPIOC->IDR & (0x01<<6))==0x00)
	{//按下按下了
		Delay_ms(10);   //延时消抖	
		if((GPIOC->IDR & (0x01<<6))==0x00)
		{//再次确认是否按下
			while((GPIOC->IDR & (0x01<<6))==0x00)
			{//按下还未松手,等待
				
			}
			//按下并松手
			KEY_Value=4;	
		}				
	}		
	return KEY_Value;
#elif (USE_STD_LIB==1)	
#if (KEY_SCAN_MODE==0)
	uint8_t KEY_Value=0;
//u8 GPIO_ReadInputDataBit(GPIO_TypeDef* GPIOx, u16 GPIO_Pin)	  中文固件库翻译手册10.2.5
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0)==Bit_SET)
	{//按下按下了
		Delay_ms(10);   //延时消抖
		if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0)==Bit_SET)
		{//再次确认是否按下
			while(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0)==Bit_SET)
			{//按下还未松手,等待
				
			}
			//按下并松手
			KEY_Value=1;			
		}				
	}
	if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_4)==Bit_RESET)
	{//按下按下了
		Delay_ms(10);   //延时消抖	
		if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_4)==Bit_RESET)
		{//再次确认是否按下
			while(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_4)==Bit_RESET)
			{//按下还未松手,等待
				
			}
			//按下并松手
			KEY_Value=2;	
		}				
	}	
	if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_5)==Bit_RESET)
	{//按下按下了
		Delay_ms(10);   //延时消抖	
		if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_5)==Bit_RESET)
		{//再次确认是否按下
			while(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_5)==Bit_RESET)
			{//按下还未松手,等待
				
			}
			//按下并松手
			KEY_Value=3;	
		}				
	}		
	if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_6)==Bit_RESET)
	{//按下按下了
		Delay_ms(10);   //延时消抖	
		if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_6)==Bit_RESET)
		{//再次确认是否按下
			while(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_6)==Bit_RESET)
			{//按下还未松手,等待
				
			}
			//按下并松手
			KEY_Value=4;	
		}				
	}		
	return KEY_Value;
#elif (KEY_SCAN_MODE==1)
	uint8_t KEY_Value=0;
  static uint16_t KEY_Cnt[4]={0};   //统计按键按下时间有几个扫描周期(10ms),4个按键各1个
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0)==Bit_SET)
	{//按键1按下
		KEY_Cnt[0]++;  //扫描周期(10ms)累加1次
	}
	else
	{//按键1未按下
		if(KEY_Cnt[0]<=1)
		{//误触发
			
		}
		else if(KEY_Cnt[0]>1&&KEY_Cnt[0]<=100)
		{//短按,按下时间小于等于1s       扫描周期(10ms)*1<按下时间<=扫描周期(10ms)*100
			KEY_Value=1;
		}	
		else if(KEY_Cnt[0]>100)
		{//长按,按下时间大于1s           按下时间>扫描周期(10ms)*100
			KEY_Value=5;
		}	
    KEY_Cnt[0]=0;		
	}
	if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_4)==Bit_RESET)
	{//按键2按下
		KEY_Cnt[1]++;  //扫描周期(10ms)累加1次
	}
	else
	{//按键2未按下
		if(KEY_Cnt[1]<=1)
		{//误触发
			
		}
		else if(KEY_Cnt[1]>1&&KEY_Cnt[1]<=100)
		{//短按,按下时间小于等于1s       扫描周期(10ms)*1<按下时间<=扫描周期(10ms)*100
			KEY_Value=2;
		}	
		else if(KEY_Cnt[1]>100)
		{//长按,按下时间大于1s           按下时间>扫描周期(10ms)*10
			KEY_Value=6;			
		}	
    KEY_Cnt[1]=0;		
	}	
	if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_5)==Bit_RESET)
	{//按键3按下
		KEY_Cnt[2]++;  //扫描周期(10ms)累加1次
	}
	else
	{//按键3未按下
		if(KEY_Cnt[2]<=1)
		{//误触发
			
		}
		else if(KEY_Cnt[2]>1&&KEY_Cnt[2]<=100)
		{//短按,按下时间小于等于1s       扫描周期(10ms)*1<按下时间<=扫描周期(10ms)*100
			KEY_Value=3;
		}	
		else if(KEY_Cnt[2]>100)
		{//长按,按下时间大于1s           按下时间>扫描周期(10ms)*10
			KEY_Value=7;			
		}	
    KEY_Cnt[2]=0;		
	}	
	if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_6)==Bit_RESET)
	{//按键4按下
		KEY_Cnt[3]++;  //扫描周期(10ms)累加1次
	}
	else
	{//按键4未按下
		if(KEY_Cnt[3]<=1)
		{//误触发
			
		}
		else if(KEY_Cnt[3]>1&&KEY_Cnt[3]<=100)
		{//短按,按下时间小于等于1s       扫描周期(10ms)*1<按下时间<=扫描周期(10ms)*100
			KEY_Value=4;
		}	
		else if(KEY_Cnt[3]>100)
		{//长按,按下时间大于1s           按下时间>扫描周期(10ms)*10
			KEY_Value=8;			
		}	
    KEY_Cnt[3]=0;		
	}		
	return KEY_Value;
#endif
#endif
}




//按键处理函数
void KEY_Handle(void)
{	
	uint8_t KEY_Value=0;
  KEY_Value=KEY_Scan();
	switch(KEY_Value)
	{
		case 0: //无按键按下
			break;
		case 1: //按键1短按,并松手
			lv_scr_load(scr1);
			break;		
		case 2: //按键2短按,并松手
			lv_scr_load(scr2);
			break;		
		case 3: //按键3短按,并松手

			break;		
		case 4: //按键4短按,并松手

			break;
		case 5: //按键1长按,并松手
      
			break;	     
		case 6: //按键2长按,并松手
	 
			break;	     
		case 7: //按键3长按,并松手
		 
			break;       
		case 8: //按键4长按,并松手
		 
			break;		
		default:
			break;		
	}
}

/*
(GPIOC->IDR & (0x01<<6)
按键未按下
GPIOC->IDR               XXXX XXXX X1XX XXXX
0x01<<6                  0000 0000 0100 0000
(GPIOC->IDR & (0x01<<6)  0000 0000 0100 0000

按键按下
GPIOC->IDR               XXXX XXXX X0XX XXXX
0x01<<6                  0000 0000 0100 0000
(GPIOC->IDR & (0x01<<6)  0000 0000 0000 0000
*/






