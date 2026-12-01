#include "esp.h"
#include "delay.h"
#include "string.h"
#include "stdlib.h"
#include "rtc.h"
#include "app.h"
#include "FreeRTOS.h"
#include "task.h"
#include "stdio.h"
#include "lvgl.h"       // 引入 LVGL 核心头文件，消除函数隐式声明警告
#include "gui_guider.h" // 引入 GUI 导向头文件
#include "main.h"      // 引入 Dev_Cfg 和 Device_Config_t
#include "w25q64.h"    // 引入 Flash 的读写函数

extern lv_ui guider_ui; // 声明全局 UI 结构体变量，解决 guider_ui 未定义报错

ESP Esp;

uint32_t Set_time_cnt = 0;

void Time_Adjust2(void)
{
	RTC_WaitForLastTask();
	RTC_SetCounter(Set_time_cnt); 
	RTC_WaitForLastTask();
}

void ESP_Config(void)
{
	//1.开时钟     
/*中文固件库翻译手册  RCC_APB2PeriphClockCmd  15.2.22
	stm32f10x_rcc.h  693行*/	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB|RCC_APB2Periph_GPIOE,ENABLE);  //中文固件库翻译手册  Table 373
		
	//2.定义结构体,目的是给XXX_Init函数准备参数
//void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct)	
/*中文固件库翻译手册  GPIO_Init  10.2.3
	stm32f10x_gpio.h  351行*/
	GPIO_InitTypeDef GPIO_InitStruct={0};   //变量名无所谓
	
	//3.给结构体赋值
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP; //复用推挽输出   中文固件库翻译手册  Table 185
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10; //待设置的引脚 中文固件库翻译手册  Table 183
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;  //GPIO口的速率(输入可以不配置)  中文固件库翻译手册  Table 184 
	
	//4.调用XXX_Init函数，将参数写入到寄存器中
	GPIO_Init(GPIOB,&GPIO_InitStruct);	
	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING; //浮空输入   中文固件库翻译手册  Table 185	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11; //待设置的引脚 中文固件库翻译手册  Table 183	
	GPIO_Init(GPIOB,&GPIO_InitStruct);	
	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP; //通用推挽输出   中文固件库翻译手册  Table 185
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6; //待设置的引脚 中文固件库翻译手册  Table 183
	GPIO_Init(GPIOE,&GPIO_InitStruct);	
	
	//5.开启串口3的时钟
//void RCC_APB2PeriphClockCmd(uint32_t RCC_APB2Periph, FunctionalState NewState); stm32f10x_rcc.h 693行
//void RCC_APB1PeriphClockCmd(uint32_t RCC_APB1Periph, FunctionalState NewState);	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);
	
	//6.定义串口的结构体
//void USART_Init(USART_TypeDef* USARTx, USART_InitTypeDef* USART_InitStruct);	stm32f10x_rcc.h 366行
	USART_InitTypeDef USART_InitStruct={0};
	
	//7.给结构体赋值
	USART_InitStruct.USART_BaudRate = 115200;//波特率  和通信的对方ESP8266保持一致
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None; //硬件流控制(无)
	USART_InitStruct.USART_Mode = USART_Mode_Rx|USART_Mode_Tx; //发送和接收模式
	USART_InitStruct.USART_Parity = USART_Parity_No; //校验方式
	USART_InitStruct.USART_StopBits = USART_StopBits_1; //停止位
	USART_InitStruct.USART_WordLength = USART_WordLength_8b;//数据位
	
	//8.调用XXX_Init函数，将参数写入到寄存器中
	USART_Init(USART3,&USART_InitStruct);
	
	//9.使能空闲中断
//void USART_ITConfig(USART_TypeDef* USARTx, uint16_t USART_IT, FunctionalState NewState);	  stm32f10x_rcc.h 371行
	USART_ITConfig(USART3,USART_IT_IDLE,ENABLE);
	
	//10.使能接收中断
	USART_ITConfig(USART3,USART_IT_RXNE,ENABLE);	
	
	//11.调用XXX_Cmd函数使能外设
//void USART_Cmd(USART_TypeDef* USARTx, FunctionalState NewState);	stm32f10x_rcc.h 370行
	USART_Cmd(USART3,ENABLE);
	
	//12.定义NVIC相关的结构体
//void NVIC_Init(NVIC_InitTypeDef* NVIC_InitStruct);	misc.h 197行
	NVIC_InitTypeDef NVIC_InitStruct={0};
	
	//13.给结构体赋值
	NVIC_InitStruct.NVIC_IRQChannel = USART3_IRQn;//中断通道
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;//通道是否使能
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;//抢占优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority =2;//子(次级)优先级
	
	//14.调用XXX_Init函数将参数写入到寄存器中
	NVIC_Init(&NVIC_InitStruct);	

	GPIO_ResetBits(GPIOE,GPIO_Pin_6);
	Delay_ms(500);
	GPIO_SetBits(GPIOE,GPIO_Pin_6);
	Delay_ms(3000);	
}


void USART3_IRQHandler(void)
{
	uint8_t Data;
//ITStatus USART_GetITStatus(USART_TypeDef* USARTx, uint16_t USART_IT);  stm32f10x_usart.h 392行
//void USART_ClearITPendingBit(USART_TypeDef* USARTx, uint16_t USART_IT);
	//1.判断接收中断是否触发
	if(USART_GetITStatus(USART3,USART_IT_RXNE)==SET)
	{
		//2.接收中断触发，将数据放入接收缓冲区
//uint16_t USART_ReceiveData(USART_TypeDef* USARTx);  stm32f10x_usart.h 379行
    Data = USART_ReceiveData(USART3);  
		USART_SendData(USART1,Data);  //调用串口1的发送函数,将收到的数据转发给CH340,CH340接电脑
		Esp.R_Buff[Esp.R_Cnt++]= Data;
		if(Esp.R_Cnt>=ESP_R_Buff_Length)
		{//避免数组越界
			Esp.R_Cnt=0;
		}
		//3.清除标志位 查看参考手册25.6.2的位5的描述，清除有两种方法
	//方法1  USART_DR的读操作可以将该位清零  方法2 写0清0
//		USART_ClearITPendingBit(USART3,USART_IT_RXNE);
	}
	//1.判断空闲中断是否触发
	if(USART_GetITStatus(USART3,USART_IT_IDLE)==SET)
	{
		//2.空闲中断触发，将接收完成标志位置1
    Esp.R_Idle=1;	
		//3.清除标志位 查看参考手册25.6.2的位4的描述，软件序列清除(先读USART_SR，然后读USART_DR)
//		USART_ClearITPendingBit(USART3,USART_IT_IDLE);		 //不支持这样方法
		Data=USART_ReceiveData(USART3);
		Data=Data;  //没有意义，防止警告
	}
}


/*读参考手册 25.3.2的单字节通信部分理解
读参考手册  25.6.1的位6和位7理解，TC比TXE更靠后
根据参考手册25.6.1的寄存器复位值，TC位复位就是1
*/
void ESP_SendByte(uint8_t Byte)
{
	//1.检测上一次是否发完  判断25.6.2的位6是否为1
	//复位第一次为什么满足条件：因为该位复位后默认值是1 
//FlagStatus USART_GetFlagStatus(USART_TypeDef* USARTx, uint16_t USART_FLAG);  stm32f10x_usart.h 390行
//void USART_ClearFlag(USART_TypeDef* USARTx, uint16_t USART_FLAG);	
	while(USART_GetFlagStatus(USART3,USART_FLAG_TC)!=SET)
	{//上次还未发送完成 位6是0
		
	}
	//2.发送完成发送新的数据
//void USART_SendData(USART_TypeDef* USARTx, uint16_t Data);  stm32f10x_usart.h 370行
	USART_SendData(USART3,Byte);
	
	//3.清除标志位 参考手册25.6.1的位6描述 清除标志位两种方法
	 //两种方法清除 1.软件序列清除该位(先读USART_SR，然后写入USART_DR) 2.写0清0
//	USART_ClearFlag(USART3,USART_FLAG_TC);
}

//发送数组
//参数1  数组的首地址
//参数2  待发送数组的长度
void ESP_SendBuff(uint8_t *Buff , uint16_t Length)
{//注意 Length和i的类型
	for(uint16_t i=0;i<Length;i++)
	{
		ESP_SendByte(*Buff++);   //循环发送
//		ESP_SendByte(Buff[i]);   
	}
}


//发送字符串
//参数   字符串的首地址
void ESP_SendStr(uint8_t *Str)
{
	while(*Str != '\0')
	{
		ESP_SendByte(*Str++);
	}
}

//清除接收缓冲区
void ESP_Clear_R_Buff(void)
{
	memset(Esp.R_Buff,0,sizeof(Esp.R_Buff));
	Esp.R_Cnt=0;
}




uint8_t NET_State=0;//设备网络状态  
/*
0  未和服务器建立透传  
1  已经和服务器建立透传,正在发送连接报文
2  已经成功发送连接报文,正在发送订阅报文
3  已经成功发送订阅报文,正在周期发布数据
*/
uint8_t NET_Step=0;//设备联网的步骤


void ESP_Connect_NET(void)
{
    switch(NET_Step)
    {
        case 0: // 连接 OneNET 服务器
            if(ESP_SendCmd_CheckRes((uint8_t *)"AT+CIPSTART=\"TCP\",\"mqtts.heclouds.com\",1883\r\n", Esp.R_Buff, (uint8_t *)"OK", 5000, 1)==1) 
                NET_Step++;
            break;
        case 1: // 开启透传
            if(ESP_SendCmd_CheckRes((uint8_t *)"AT+CIPMODE=1\r\n", Esp.R_Buff, (uint8_t *)"OK", 1000, 1)==1) 
                NET_Step++;
            break;
        case 2: // 发送开始透传指令
            if(ESP_SendCmd_CheckRes((uint8_t *)"AT+CIPSEND\r\n", Esp.R_Buff, (uint8_t *)">", 1000, 1)==1)
            {
                NET_Step = 0;
                NET_State = 3; // TCP 通道建立，交接给 mqtt.c 的 MQTT_Connect()
            }
            break;
    }
}

/*
strcmp   判断两个字符串是否完全一致
strstr   判断母串中是否有子串
*/
/*
参数1   待发送的字符串
参数2   收到的回复存放的地址
参数3   期望的回复
参数4   超时时间
参数5   是否检测回复  0  不需要检测回复   1  需要检测回复
返回值  0 未收到期望的回复   1  收到了期望的回复
*/
//uint8_t ESP_SendCmd_CheckRes(uint8_t *cmd,uint8_t *rec_buff,uint8_t *respond,uint16_t time_out,uint8_t flag)
//{
//	//1.清除接收缓冲区
//	ESP_Clear_R_Buff();
//	//2.发送指定的指令
//	ESP_SendStr(cmd);
//	//3.判断是否需要检测回复
//	if(flag==0)
//	{//不需要检测回复
//		Delay_ms(time_out);
//		return 1;//返回查找成功
//	}
//	while(strstr((char *)rec_buff,(char *)respond)==NULL)
//	{//未查找到，继续查找
//		Delay_ms(1);
//		time_out--;
//		if(time_out==0)
//		{//等待指定的时间，仍未检测到回复
//			return 0;//返回查找失败
//		}
//	}
//	return 1;//返回查找成功
//}

uint8_t ESP_SendCmd_CheckRes(uint8_t *cmd, uint8_t *rec_buff, uint8_t *respond, uint16_t time_out, uint8_t flag)
{
    ESP_Clear_R_Buff();
    ESP_SendStr(cmd);
    
    // 判断 FreeRTOS 调度器是否已经启动
    uint8_t is_os_running = (xTaskGetSchedulerState() == taskSCHEDULER_RUNNING);

    if(flag == 0)
    {
        if(is_os_running) vTaskDelay(time_out); // OS 运行中使用系统延时
        else              Delay_ms(time_out);   // 裸机/开机阶段使用硬件延时
        return 1;
    }
    
    while(strstr((char *)rec_buff, (char *)respond) == NULL)
    {
        if(is_os_running) vTaskDelay(1); 
        else              Delay_ms(1);
        
        time_out--;
        if(time_out == 0) return 0;
    }
    return 1;
}

void ESP_Connetc_Time(void)
{
    char *str_temp=NULL;
    uint8_t Buff[50]={0};
    char send_buf[100]; 

    switch(NET_Step)
    {
        case 0:
            if(ESP_SendCmd_CheckRes((uint8_t*)"AT\r\n", Esp.R_Buff, (uint8_t*)"OK", 500, 1)==1) NET_Step++;
            break;
        case 1:
            if(ESP_SendCmd_CheckRes((uint8_t*)"AT+CWMODE=1\r\n", Esp.R_Buff, (uint8_t*)"OK", 500, 1)==1) NET_Step++;
            break;
        // 修改 case 2 为：
		case 2: 
			printf("正在连接WiFi热点: %s ...\r\n", Dev_Cfg.WIFI_SSID);
			sprintf(send_buf, "AT+CWJAP=\"%s\",\"%s\"\r\n", Dev_Cfg.WIFI_SSID, Dev_Cfg.WIFI_PWD);
			if(ESP_SendCmd_CheckRes((uint8_t*)send_buf, Esp.R_Buff, (uint8_t*)"OK", 15000, 1)==1) NET_Step++;
			break;
        case 3: 
            printf("WiFi已连接！正在与淘宝服务器建立TCP...\r\n");
            // 【关键修改】建立 TCP 需要时间，超时延长到 5000 毫秒
            if(ESP_SendCmd_CheckRes((uint8_t*)"AT+CIPSTART=\"TCP\",\"acs.m.taobao.com\",80\r\n", Esp.R_Buff, (uint8_t*)"OK", 5000, 1)==1) 
            {
                NET_Step++;
            }
            else 
            {
                printf("TCP建立失败! 请检查电脑热点是否真的有外网权限!\r\n");
            }
            break;
        case 4:
            printf("TCP建立成功！开启透传模式...\r\n");
            if(ESP_SendCmd_CheckRes((uint8_t*)"AT+CIPMODE=1\r\n", Esp.R_Buff, (uint8_t*)"OK", 1000, 1)==1) NET_Step++;
            break;
        case 5:
            printf("准备发送请求...\r\n");
            // 等待 > 符号，超时延长到 1000 毫秒
            if(ESP_SendCmd_CheckRes((uint8_t*)"AT+CIPSEND\r\n", Esp.R_Buff, (uint8_t*)">", 1000, 1)==1) NET_Step++;
            break;
        case 6:
            printf("正在向淘宝发送GET请求获取时间戳...\r\n");
            // 等待服务器回传长报文，超时延长到 3000 毫秒
            if(ESP_SendCmd_CheckRes((uint8_t*)"GET https://acs.m.taobao.com/gw/mtop.common.getTimestamp\r\n", Esp.R_Buff, (uint8_t*)"}}", 3000, 1)==1)
            {
                printf("接收到报文，开始解析...\r\n");
                str_temp = strstr((char *)Esp.R_Buff, "data");
                if(str_temp != NULL)
                {
                    str_temp += 12; // 偏移到时间戳起始位置
                    memcpy(Buff, str_temp, 10); 
                    Set_time_cnt = atoi((char *)Buff) + 8 * 3600; // 转换并加东八区偏移
                    Time_Adjust2(); // 更新RTC
                    
                    printf("==================================\r\n");
                    printf("淘宝时间获取并同步 RTC 成功！\r\n");
                    printf("==================================\r\n");
                    NET_Step++;
                }
                else
                {
                    printf("时间解析失败(找不到data字段)\r\n");
                }
            }
            else
            {
                printf("获取淘宝报文超时！\r\n");
            }
            break;
        case 7:
            printf("退出透传，进入获取天气阶段\r\n");
            if(ESP_SendCmd_CheckRes((uint8_t*)"+++", Esp.R_Buff, NULL, 1000, 0)==1) // 退出透传
            {
                NET_Step++; 
            }
            break;
        case 8:
            // 强制断开淘宝的 TCP 连接
            ESP_SendCmd_CheckRes((uint8_t*)"AT+CIPCLOSE\r\n", Esp.R_Buff, NULL, 500, 0);
            NET_Step = 0;
            NET_State = 1; // 切换到获取天气
            break;
        default:
            break;
    }
}

void ESP_Connect_Weather(void)
{
    char *str_temp = NULL;
    char weather_buf[32] = {0};
    char temp_buf[16] = {0};
    char send_buf[256];

    switch(NET_Step)
    {
        case 0:
            printf("正在与心知天气服务器建立TCP...\r\n");
            // 链接心知天气服务器 80 端口
            if(ESP_SendCmd_CheckRes((uint8_t*)"AT+CIPSTART=\"TCP\",\"api.seniverse.com\",80\r\n", Esp.R_Buff, (uint8_t*)"OK", 5000, 1) == 1) 
            {
                NET_Step++;
            }
            else 
            {
                printf("天气TCP建立失败!\r\n");
            }
            break;
        case 1:
            if(ESP_SendCmd_CheckRes((uint8_t*)"AT+CIPMODE=1\r\n", Esp.R_Buff, (uint8_t*)"OK", 1000, 1) == 1) NET_Step++;
            break;
        case 2:
            if(ESP_SendCmd_CheckRes((uint8_t*)"AT+CIPSEND\r\n", Esp.R_Buff, (uint8_t*)">", 1000, 1) == 1) NET_Step++;
            break;
        case 3:
            printf("正在发送心知天气 GET 请求...\r\n");
            // 组装 HTTP 请求
            sprintf(send_buf, "GET /v3/weather/now.json?key=YOUR_SENIVERSE_API_KEY&location=zhengzhou&language=en&unit=c HTTP/1.1\r\nHost: api.seniverse.com\r\nConnection: close\r\n\r\n");
            
            // 发送请求，只要收到数据包即可，这里把检测超时的关键字改成 "temperature"
            if(ESP_SendCmd_CheckRes((uint8_t*)send_buf, Esp.R_Buff, (uint8_t*)"temperature", 4000, 1) == 1)
            {
                printf("接收到天气报文，开始解析...\r\n");
                
                // 1. 解析天气现象（如 "text":"多云"）
                str_temp = strstr((char *)Esp.R_Buff, "\"text\":\"");
                if(str_temp != NULL)
                {
                    str_temp += 8;
                    char *end = strchr(str_temp, '\"');
                    if(end != NULL)
                    {
                        int len = end - str_temp;
                        memcpy(weather_buf, str_temp, len);
                        weather_buf[len] = '\0';
                    }
                }

                // 2. 解析实时温度（如 "temperature":"32"）
                char *temp_ptr = strstr((char *)Esp.R_Buff, "\"temperature\":\"");
                if(temp_ptr != NULL)
                {
                    temp_ptr += 15;
                    char *end_temp = strchr(temp_ptr, '\"');
                    if(end_temp != NULL)
                    {
                        int len = end_temp - temp_ptr;
                        memcpy(temp_buf, temp_ptr, len);
                        temp_buf[len] = '\0';
                    }
                }

                 char display_str[64];
				// 将天气现象与温度拼接，例如显示: 多云 32°C
				sprintf(display_str, "%s  %s°C", weather_buf, temp_buf);

				// 实时更新到 UI 界面上
				lv_label_set_text(guider_ui.screen_label_weather, display_str);

                printf("澶╂皵: %s,娓╁害: %s°C\r\n", weather_buf, temp_buf);
                
                NET_Step++;
            }
            else
            {
                printf("获取天气报文超时！\r\n");
            }
            break;
       case 4:
            printf("退出透传，准备连接云平台...\r\n");
            if(ESP_SendCmd_CheckRes((uint8_t*)"+++", Esp.R_Buff, NULL, 1000, 0) == 1) 
            {
                NET_Step++; // 往下走，去执行挂断
            }
            break;
        case 5:
            // 强制断开天气的 TCP 连接，释放单片机的 Socket 资源 (不管返回什么都直接放行)
            ESP_SendCmd_CheckRes((uint8_t*)"AT+CIPCLOSE\r\n", Esp.R_Buff, NULL, 500, 0);
            NET_Step = 0;
            NET_State = 2; // 切换到连接 OneNET
            break;
        default:
            break;
    }
}

void ESP_AP_Config_Mode(void)
{
    printf("--- 开始进入 AP 配网模式 ---\r\n");
    ESP_SendCmd_CheckRes((uint8_t*)"AT+CWMODE=3\r\n", Esp.R_Buff, (uint8_t*)"OK", 1000, 2);
    ESP_SendCmd_CheckRes((uint8_t*)"AT+CWSAP=\"Demo_Smart\",\"12345678\",1,3\r\n", Esp.R_Buff, (uint8_t*)"OK", 2000, 2);
    ESP_SendCmd_CheckRes((uint8_t*)"AT+CIPMUX=1\r\n", Esp.R_Buff, (uint8_t*)"OK", 1000, 2);
    ESP_SendCmd_CheckRes((uint8_t*)"AT+CIPSERVER=1,8080\r\n", Esp.R_Buff, (uint8_t*)"OK", 1000, 2);
    
    printf("热点开启成功！请手机连接 WiFi: Demo_Smart 密码: 12345678\r\n");
    printf("打开手机 TCP 工具连接 192.168.4.1 : 8080，发送格式为:\r\n");
    printf("SET:WiFi名,WiFi密码,设备名,产品ID,鉴权密码\r\n");
    
    ESP_Clear_R_Buff();
    while(1)
    {
        if(Esp.R_Idle == 1)
        {
            if(strstr((char*)Esp.R_Buff, "SET:") != NULL)
            {
                char *ptr = strstr((char*)Esp.R_Buff, "SET:") + 4;
                char *token = strtok(ptr, ",");
                if(token) strcpy(Dev_Cfg.WIFI_SSID, token);
                token = strtok(NULL, ",");
                if(token) strcpy(Dev_Cfg.WIFI_PWD, token);
                token = strtok(NULL, ",");
                if(token) strcpy(Dev_Cfg.MQTT_ClientID, token);
                token = strtok(NULL, ",");
                if(token) strcpy(Dev_Cfg.MQTT_UserName, token);
                token = strtok(NULL, "\r\n"); 
                if(token) strcpy(Dev_Cfg.MQTT_PassWord, token);
                
                Dev_Cfg.ConfigFlag = 0x55AA;
                
                // W25Q64 的擦除指令需要传入具体的起始地址，而不是扇区号
				sFLASH_EraseSector(CFG_FLASH_ADDR); 
				// 写入数据
				sFLASH_WriteBuffer((uint8_t*)&Dev_Cfg, CFG_FLASH_ADDR, sizeof(Device_Config_t));
                
                printf("参数保存完成，系统即将重启！\r\n");
                Delay_ms(1000);
                NVIC_SystemReset(); // 重启
            }
            ESP_Clear_R_Buff();
            Esp.R_Idle = 0;
        }
        Delay_ms(10); 
    }
}
