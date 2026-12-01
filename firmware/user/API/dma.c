#include "dma.h"
#include "stdio.h"

#define ADC1_DR_ADDR  (0x40012400+0x4C)  //外设基地址(数据手册 存储器映像)+偏移地址(参考手册 找到寄存器)

#define  ADC_DMA_TYPE  1//0 变量  1数组
#if (ADC_DMA_TYPE==0)
uint16_t ADC_DMA_LIGHT_VALUE=0;
#elif (ADC_DMA_TYPE==1)
uint16_t ADC_DMA_BUFF[10];
uint16_t ADC_DMA_LIGHT_VALUE=0;
uint16_t ADC_DMA_SMOKE_VALUE=0;
#endif

//ADC和DMA的初始化
void ADC_DMA_Config(void)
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
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1;	
	GPIO_Init(GPIOC,&GPIO_InitStruct);		

	//5.开启DMA的时钟 ADC1在DMA1_CH1  参考手册表59
//void RCC_AHBPeriphClockCmd(uint32_t RCC_AHBPeriph, FunctionalState NewState);	
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);
	
	//6.定义DMA的结构体
//void DMA_Init(DMA_Channel_TypeDef* DMAy_Channelx, DMA_InitTypeDef* DMA_InitStruct);	
	DMA_InitTypeDef DMA_InitStruct={0};
	
	//7.给结构体赋值
#if (ADC_DMA_TYPE==0)	
	DMA_InitStruct.DMA_BufferSize = 1;//启动1次搬运的数量,结合存放数据的缓冲区确定	
	DMA_InitStruct.DMA_MemoryBaseAddr = (uint32_t)&ADC_DMA_LIGHT_VALUE;//存储器(内存)基地址	
	DMA_InitStruct.DMA_MemoryInc = DMA_MemoryInc_Disable;//存储器(内存)地址是否递增	
#elif (ADC_DMA_TYPE==1)
	DMA_InitStruct.DMA_BufferSize = sizeof(ADC_DMA_BUFF)/sizeof(ADC_DMA_BUFF[0]);//启动1次搬运的数量,结合存放数据的缓冲区确定	
	DMA_InitStruct.DMA_MemoryBaseAddr = (uint32_t)ADC_DMA_BUFF;//存储器(内存)基地址	
	DMA_InitStruct.DMA_MemoryInc = DMA_MemoryInc_Enable;//存储器(内存)地址是否递增		
#endif
	DMA_InitStruct.DMA_DIR = DMA_DIR_PeripheralSRC;//传输的方向，外设-->存储器(内存)
	DMA_InitStruct.DMA_M2M = DMA_M2M_Disable;//是否使用内存到内存 我们用外设-->存储器(内存)
	DMA_InitStruct.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;//存储器(内存)数据位宽度
	DMA_InitStruct.DMA_Mode = DMA_Mode_Circular; //循环/正常模式   正常模式只搬运1次
	DMA_InitStruct.DMA_PeripheralBaseAddr = ADC1_DR_ADDR;//外设基地址 ADC1_DR寄存器所在地址
	DMA_InitStruct.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;//外设数据位宽度
	DMA_InitStruct.DMA_PeripheralInc = DMA_PeripheralInc_Disable;//外设地址是否递增
	DMA_InitStruct.DMA_Priority =DMA_Priority_VeryHigh;//通道优先级
	
	//8.将参数写入到寄存器中
	//为啥DMA1_Channel1：ADC1接在DMA1的通道1，参考手册10.3.7
	DMA_Init(DMA1_Channel1,&DMA_InitStruct);
	
	//9.使能DMA功能
//void DMA_Cmd(DMA_Channel_TypeDef* DMAy_Channelx, FunctionalState NewState);
	DMA_Cmd(DMA1_Channel1,ENABLE);
	
	//10.开ADC1的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE); //中文固件库翻译手册  Table 373
	
	//11.对ADC进行分频   RCC_CFGR寄存器的位15:14写入10
	//参考手册11.1描述ADC时钟不能大于14M,根据时钟树判断,不分频时钟位72M
//	void RCC_ADCCLKConfig(uint32_t RCC_PCLK2);
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);   //72M/6=12M
	
	//12.定义结构体
//void ADC_Init(ADC_TypeDef* ADCx, ADC_InitTypeDef* ADC_InitStruct);	
	ADC_InitTypeDef ADC_InitStruct={0};
	
	//13.给结构体赋值
	ADC_InitStruct.ADC_ContinuousConvMode = ENABLE;//是否开启连续 ADC_CR2寄存器位1写入0
	 //开启连续:1次转换结束，不需要再次启动，继续转换   非连续：启动1次，转换1次
	ADC_InitStruct.ADC_DataAlign = ADC_DataAlign_Right;//数据对齐方式  ADC_CR2寄存器位11写入0
	ADC_InitStruct.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;//触发方式，软件控制位触发，不使用外部触发 ADC_CR2寄存器位15写入0
	ADC_InitStruct.ADC_Mode = ADC_Mode_Independent;//ADC模式  ADC1和ADC2独立工作 ADC_CR1寄存器位19:16写入0000
	ADC_InitStruct.ADC_NbrOfChannel = 2;//待转换的通道数量 ADC_SQR1的位23:20
	ADC_InitStruct.ADC_ScanConvMode = ENABLE;//是否扫描    多个通道必须扫描，单个通道无所谓 ADC_CR1寄存器位8写入0

	//14.调用XXX_Init函数，将参数写入到寄存器中
	ADC_Init(ADC1,&ADC_InitStruct);
	
	//15.使能ADC  ADC_CR2寄存器位0写入1
//void ADC_Cmd(ADC_TypeDef* ADCx, FunctionalState NewState);	
	ADC_Cmd(ADC1,ENABLE);
	
	//16.使能ADC的DMA功能
//void ADC_DMACmd(ADC_TypeDef* ADCx, FunctionalState NewState);	
	ADC_DMACmd(ADC1,ENABLE);	
	
	//17.初始化校准寄存器   ADC_CR2寄存器位3写入1  参考手册11.4描述
  ADC_ResetCalibration(ADC1);

	//18.校准寄存器初始化完成   等待ADC_CR2寄存器位3变成0
  while(ADC_GetResetCalibrationStatus(ADC1));

  //19.开始校准    ADC_CR2寄存器位2写入1
  ADC_StartCalibration(ADC1);

	//20.等待校准完成  等待ADC_CR2寄存器位2变成0
  while(ADC_GetCalibrationStatus(ADC1));	
	
	//21.配置要转换的通道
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
	ADC_RegularChannelConfig(ADC1,ADC_Channel_11,2,ADC_SampleTime_28Cycles5);	
	
	//22.手动启动转换,跟结构体这个成员有关ADC_InitStruct.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);  //ADC_CR2的位22置1	
}

void ADC_DMA_Handle(void)
{
	uint64_t temp1=0;
	uint64_t temp2=0;	
	for(uint8_t i=0;i<10;i+=2)
	{
		temp1+=ADC_DMA_BUFF[i];
		temp2+=ADC_DMA_BUFF[i+1];		
	}
	ADC_DMA_LIGHT_VALUE=temp1/5;
	ADC_DMA_SMOKE_VALUE=temp2/5;	
//	printf("光敏电阻采样值=%d\r\n",ADC_DMA_LIGHT_VALUE);
//	printf("光敏电阻采样口电压=%.2f\r\n",(ADC_DMA_LIGHT_VALUE/4096.0)*3.3);	
//	printf("烟雾采样值=%d\r\n",ADC_DMA_SMOKE_VALUE);
//	printf("烟雾采样口电压=%.2f\r\n",(ADC_DMA_SMOKE_VALUE/4096.0)*3.3);		
}
