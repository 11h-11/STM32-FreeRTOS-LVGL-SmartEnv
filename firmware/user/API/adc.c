#include "adc.h"
#include "stdio.h"

uint16_t ADC_LIGHT_VALUE=0; //光敏电阻采样值
uint16_t ADC_SMOKE_VALUE=0; //光敏电阻采样值

/*
根据硬件原理图  光敏电阻接PA5  
ADC12_IN5   表示PA5作为ADC1_IN5和ADC2_IN5
配置的结构体  GPIO    ADC    
GPIO口的模式：模拟输入  确定方法1.参考手册8.1.11  2.官方例程   
*/
void ADC_Config(void)
{
	//1.开时钟     
/*中文固件库翻译手册  RCC_APB2PeriphClockCmd  15.2.22
	stm32f10x_rcc.h  693行*/	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOC,ENABLE); //中文固件库翻译手册  Table 373
	
	//2.定义结构体,目的是给XXX_Init函数准备参数
//void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct)	
/*中文固件库翻译手册  GPIO_Init  10.2.3
	stm32f10x_gpio.h  351行*/
	GPIO_InitTypeDef GPIO_InitStruct={0};   //变量名无所谓
	
	//3.给结构体赋值
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AIN; //模拟输入   中文固件库翻译手册  Table 185
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_5; //待设置的引脚 中文固件库翻译手册  Table 183
//	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;  //GPIO口的速率 输入可以不配置 中文固件库翻译手册  Table 184
	
	//4.调用XXX_Init函数，将参数写入到寄存器中
	GPIO_Init(GPIOA,&GPIO_InitStruct);		
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1; //待设置的引脚 中文固件库翻译手册  Table 183
	GPIO_Init(GPIOC,&GPIO_InitStruct);	
	
	//5.开ADC1的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE); //中文固件库翻译手册  Table 373
	
	//6.对ADC进行分频   RCC_CFGR寄存器的位15:14写入10
	//参考手册11.1描述ADC时钟不能大于14M,根据时钟树判断,不分频时钟位72M
//	void RCC_ADCCLKConfig(uint32_t RCC_PCLK2);
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);   //72M/6=12M
	
	//7.定义结构体
//void ADC_Init(ADC_TypeDef* ADCx, ADC_InitTypeDef* ADC_InitStruct);	
	ADC_InitTypeDef ADC_InitStruct={0};
	
	//8.给结构体赋值
	ADC_InitStruct.ADC_ContinuousConvMode = DISABLE;//是否开启连续 ADC_CR2寄存器位1写入0
	 //开启连续:1次转换结束，不需要再次启动，继续转换   非连续：启动1次，转换1次
	ADC_InitStruct.ADC_DataAlign = ADC_DataAlign_Right;//数据对齐方式  ADC_CR2寄存器位11写入0
	ADC_InitStruct.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;//触发方式，软件控制位触发，不使用外部触发 ADC_CR2寄存器位15写入0
	ADC_InitStruct.ADC_Mode = ADC_Mode_Independent;//ADC模式  ADC1和ADC2独立工作 ADC_CR1寄存器位19:16写入0000
	ADC_InitStruct.ADC_NbrOfChannel = 1;//待转换的通道数量 ADC_SQR1的位23:20
	ADC_InitStruct.ADC_ScanConvMode = DISABLE;//是否扫描    多个通道必须扫描，单个通道无所谓 ADC_CR1寄存器位8写入0

	//9.调用XXX_Init函数，将参数写入到寄存器中
	ADC_Init(ADC1,&ADC_InitStruct);
	
	//10.使能ADC  ADC_CR2寄存器位0写入1
//void ADC_Cmd(ADC_TypeDef* ADCx, FunctionalState NewState);	
	ADC_Cmd(ADC1,ENABLE);
	
	//11.初始化校准寄存器   ADC_CR2寄存器位3写入1  参考手册11.4描述
  ADC_ResetCalibration(ADC1);

	//12.校准寄存器初始化完成   等待ADC_CR2寄存器位3变成0
  while(ADC_GetResetCalibrationStatus(ADC1));

  //13.开始校准    ADC_CR2寄存器位2写入1
  ADC_StartCalibration(ADC1);

	//14.等待校准完成  等待ADC_CR2寄存器位2变成0
  while(ADC_GetCalibrationStatus(ADC1));  
}

//ADC的处理函数
void ADC_Handle(void)
{
	//1.配置要转换的通道
//void ADC_RegularChannelConfig(ADC_TypeDef* ADCx, uint8_t ADC_Channel, uint8_t Rank, uint8_t ADC_SampleTime);
	//参数1   待转换的ADC
	//参数2   待转换的ADC通道,光敏接PA5,PA5是ADC12_IN5
	//参数3   转换的顺序   决定ADC_SQRx的顺序
			//填1  操作ADC_SQR3的位4:0写入通道号   填2  操作ADC_SQR3的位9:5写入通道号
	//参数4   可编程的通道采样时间  参考手册11.6 操作ADC_SMPRx寄存器 ADC_SMPR2的17:15写入011
	   //周期越大，采样所需的时间越长，越准确。周期越小，采样时间所需时间短。
	//转换时间T = 28.5 + 12.5(固定的) = 41周期 
	//ADC主频是12M，一个周期t=1/12000000s   所需转换时间T=41*t
	ADC_RegularChannelConfig(ADC1,ADC_Channel_5,1,ADC_SampleTime_28Cycles5);
	
	//2.手动启动转换,跟结构体这个成员有关ADC_InitStruct.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);  //ADC_CR2的位22置1
	
	//3.等待转换完成
//FlagStatus ADC_GetFlagStatus(ADC_TypeDef* ADCx, uint8_t ADC_FLAG);
//void ADC_ClearFlag(ADC_TypeDef* , uint8_t ADC_FLAG);	
	while(ADC_GetFlagStatus(ADC1,ADC_FLAG_EOC)==RESET);
	
	//4.转换完成获取转换结果
//uint16_t ADC_GetConversionValue(ADC_TypeDef* ADCx);	
	ADC_LIGHT_VALUE=ADC_GetConversionValue(ADC1);

	//5.清除标志位  两种方法：软件清除或由读取ADC_DR时清除
//	ADC_ClearFlag(ADC1,ADC_FLAG_EOC);
	
//	printf("光敏电阻采样值=%d\r\n",ADC_LIGHT_VALUE);
//	printf("光敏电阻采样口电压=%.2f\r\n",(ADC_LIGHT_VALUE/4096.0)*3.3);
	
	
	//1.配置要转换的通道
//void ADC_RegularChannelConfig(ADC_TypeDef* ADCx, uint8_t ADC_Channel, uint8_t Rank, uint8_t ADC_SampleTime);
	//参数1   待转换的ADC
	//参数2   待转换的ADC通道,烟雾接PC1,PC1是ADC123_IN11
	//参数3   转换的顺序   决定ADC_SQRx的顺序
			//填1  操作ADC_SQR3的位4:0写入通道号   填2  操作ADC_SQR3的位9:5写入通道号
	//参数4   可编程的通道采样时间  参考手册11.6 操作ADC_SMPRx寄存器 ADC_SMPR2的17:15写入011
	   //周期越大，采样所需的时间越长，越准确。周期越小，采样时间所需时间短。
	//转换时间T = 28.5 + 12.5(固定的) = 41周期 
	//ADC主频是12M，一个周期t=1/12000000s   所需转换时间T=41*t
	ADC_RegularChannelConfig(ADC1,ADC_Channel_11,1,ADC_SampleTime_28Cycles5);
	
	//2.手动启动转换,跟结构体这个成员有关ADC_InitStruct.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);  //ADC_CR2的位22置1
	
	//3.等待转换完成
//FlagStatus ADC_GetFlagStatus(ADC_TypeDef* ADCx, uint8_t ADC_FLAG);
//void ADC_ClearFlag(ADC_TypeDef* , uint8_t ADC_FLAG);	
	while(ADC_GetFlagStatus(ADC1,ADC_FLAG_EOC)==RESET);
	
	//4.转换完成获取转换结果
//uint16_t ADC_GetConversionValue(ADC_TypeDef* ADCx);	
	ADC_SMOKE_VALUE=ADC_GetConversionValue(ADC1);

	//5.清除标志位  两种方法：软件清除或由读取ADC_DR时清除
//	ADC_ClearFlag(ADC1,ADC_FLAG_EOC);
	
//	printf("烟雾采样值=%d\r\n",ADC_SMOKE_VALUE);
//	printf("烟雾采样口电压=%.2f\r\n",(ADC_SMOKE_VALUE/4096.0)*3.3);	
}
