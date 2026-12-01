#include "stm32f10x.h"
#include "led.h"
#include "beep.h"
#include "delay.h"
#include "key.h"
#include "relay.h"
#include "exti.h"
#include "main.h"
#include "tim6.h"
#include "tim7.h"
#include "uart1.h"
#include "stdio.h"
#include "string.h"
#include "kqm.h"
#include "su03t.h"
#include "adc.h"
#include "dma.h"
#include "dht.h"
#include "pwm.h"
#include "bh1750.h"
#include "spi.h"
#include "w25q64.h"
#include "rtc.h"
#include "time.h"
#include "esp.h"
#include "mqtt.h"
#include "lcd.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "event_groups.h"
#include "lvgl.h"         
#include "lv_port_disp.h"  
#include "lvgl_app.h"
#include "gui_guider.h"
#include "app.h"

float BH1750_Lux_Value = 0.0;

Device_Config_t Dev_Cfg; // È«¾ÖÅäÖÃ±äÁ¿


TaskHandle_t xHandle_LED1 = NULL;   //LED1ÈÎÎñ¾ä±ú
TaskHandle_t xHandle_KEY = NULL;   //KEYÈÎÎñ¾ä±ú
TaskHandle_t xHandle_KQM = NULL;   //KQMÈÎÎñ¾ä±ú
TaskHandle_t xHandle_SU03T = NULL;   //SU03TÈÎÎñ¾ä±ú
TaskHandle_t xLvglTaskHandle = NULL;  //LVGLÈÎÎñ¾ä±ú  //½Ó¿ÚµÄÊÊÅä25

//ÈÎÎñ¼äµÄÍ¨ĞÅºÍÍ¬²½·½Ê½¾ä±ú
SemaphoreHandle_t xSemaphore_KQM= NULL;   //¶şÖµĞÅºÅÁ¿¾ä±ú
SemaphoreHandle_t xSemaphore_Mutex_Printf= NULL;    //»¥³âĞÅºÅÁ¿¾ä±ú
QueueHandle_t xQueue_KQM= NULL;     //ÏûÏ¢¶ÓÁĞ¾ä±ú
EventGroupHandle_t xCreatedEventGroup_SU03T= NULL;   //ÊÂ¼ş¾ä±ú
TimerHandle_t xTimers1S;   //Èí¼ş¶¨Ê±Æ÷1¾ä±ú
QueueHandle_t xQueue_AP = NULL;    // APÄ£Ê½ÏûÏ¢¶ÓÁĞ¾ä±ú
TaskHandle_t xHandle_SENSOR = NULL;   //´«¸ĞÆ÷ÈÎÎñ¾ä±ú
TaskHandle_t xHandle_NET = NULL;

extern uint16_t ADC_DMA_LIGHT_VALUE;
extern uint16_t ADC_DMA_SMOKE_VALUE;

int main(void)
{	
	BaseType_t xReturned;
	LED_Config();
	BEEP_Config();
	UART1_Config();	
	KEY_Config();	
	KQM_Config();	
	SU03T_Config();
	RTC_Config();
	DHT_Config();
	SPI_Config();
	ESP_Config();
	TIM7_Config();
	ADC_DMA_Config();
	BH1750_Config();
	PARA_Init();
	lv_init();    
	lv_port_disp_init();    

	// ================== ¿ª»ú¼ÓÔØÓëÅäÍøÂß¼­ ==================
	// ´Ó W25Q64 ¶ÁÈ¡ÅäÖÃÊı¾İ
	sFLASH_ReadBuffer((uint8_t*)&Dev_Cfg, CFG_FLASH_ADDR, sizeof(Device_Config_t));
	
	if(Dev_Cfg.ConfigFlag == 0x55AA) 
	{
		printf("¶ÁÈ¡ÅäÖÃ³É¹¦£¡×¼±¸Á¬½Ó WiFi: %s\r\n", Dev_Cfg.WIFI_SSID);
	}
	else 
	{
		printf("Î´ÕÒµ½ÅäÖÃĞÅÏ¢£¬Ç¿ÖÆ½øÈë AP ÅäÍøÄ£Ê½£¡\r\n");
		ESP_AP_Config_Mode(); // ×èÈûËÀÑ­»·£¬Ö±µ½ÊÖ»úÏÂ·¢²ÎÊı²¢ÖØÆô
	}

	
	
	xReturned = xTaskCreate(
									vTaskLED1Code,      //ÈÎÎñµÄÈë¿Úº¯Êı    
									"vTaskLED1Code",    //ÈÎÎñµÄÃèÊöĞÔÃû³Æ¡£´Ë²ÎÊıÖ÷ÒªÓÃÓÚ·½±ãµ÷ÊÔ       
									88,                //Òª·ÖÅäÓÃ×÷ÈÎÎñ¶ÑÕ»µÄ×ÖÊı,µ¥Î» ×Ö=4¸ö×Ö½Ú//	ÈçºÎÈ·¶¨Ìî¶à´ó£ºhttps://www.freertos.org/zh-cn-cmn-s/Why-FreeRTOS/FAQs/Memory-usage-boot-times-context#how-big-should-the-stack-be
									NULL,               //´«µİ¸øÈÎÎñµÄ²ÎÊı
									1,                  //ÈÎÎñµÄÓÅÏÈ¼¶  ÔÚ0--configMAX_PRIORITIES(FreeRTOSConfig.h)Ö®¼ä Êı×ÖÔ½´ó,ÓÅÏÈ¼¶Ô½¸ß
									&xHandle_LED1 );    //ÈÎÎñ¾ä±úµØÖ· 
  if(xReturned==pdPASS)	
	{
		printf("LED1ÈÎÎñ´´½¨³É¹¦\r\n");
	}
	
	xReturned = xTaskCreate(vTaskKEYCode,"vTaskKEYCode",128,NULL,2,&xHandle_KEY );    //ÈÎÎñ¾ä±úµØÖ· 
  if(xReturned==pdPASS)	
	{
		printf("KEYÈÎÎñ´´½¨³É¹¦\r\n");
	}
	
	
	xReturned = xTaskCreate(vTaskKQMCode,"vTaskKQMCode",128,NULL,3,&xHandle_KQM );    //ÈÎÎñ¾ä±úµØÖ· 
  if(xReturned==pdPASS)	
	{
		printf("KQMÈÎÎñ´´½¨³É¹¦\r\n");
	}	
	
	xReturned = xTaskCreate(vSensorTaskCode, "vSensorTaskCode", 256, NULL, 3, &xHandle_SENSOR);
    if(xReturned == pdPASS)
    {
        printf("´«¸ĞÆ÷ÈÎÎñ´´½¨³É¹¦\r\n");
    }
	
	xReturned = xTaskCreate(vNETTaskFunction, "vNETTaskFunction", 512, NULL, 3, &xHandle_NET);
    if(xReturned == pdPASS)
    {
        printf("ÍøÂçÈÎÎñ´´½¨³É¹¦\r\n");
    }
	
	xReturned = xTaskCreate(vTaskSU03TCode,"vTaskSU03TCode",128,NULL,4,&xHandle_SU03T );    //ÈÎÎñ¾ä±úµØÖ· 
  if(xReturned==pdPASS)	
	{
		printf("SU03TÈÎÎñ´´½¨³É¹¦\r\n");
	}	
	
	
	xReturned = xTaskCreate(vLvglTaskCode, "lvgl_task", 512, NULL, 5, &xLvglTaskHandle);   	//½Ó¿ÚµÄÊÊÅä28
  if(xReturned==pdPASS)	
	{
		printf("LVGLÈÎÎñ´´½¨³É¹¦\r\n");
	}	
	
		
	
	xSemaphore_KQM = xSemaphoreCreateBinary();    //´´½¨¶şÖµĞÅºÅÁ¿
	if(xSemaphore_KQM!=NULL)
	{
		printf("KQM¶şÖµĞÅºÅÁ¿´´½¨³É¹¦\r\n");
	}
	
	
	xSemaphore_Mutex_Printf = xSemaphoreCreateMutex();   //´´½¨»¥³âĞÅºÅÁ¿
	if(xSemaphore_Mutex_Printf!=NULL)
	{
		printf("printf»¥³âĞÅºÅÁ¿´´½¨³É¹¦\r\n");
	}	

	
	xQueue_KQM = xQueueCreate(1,8);  //8ÊÇÒòÎªKQMµÄ1´Î´«Êä8¸ö×Ö½Ú
	if(xQueue_KQM != NULL)
	{
		printf("KQMÏûÏ¢¶ÓÁĞ´´½¨³É¹¦\r\n");		
	}
	
	// ´´½¨APÄ£Ê½ÏûÏ¢¶ÓÁĞ£º²ÎÊı1Îª1¸öÏûÏ¢£¬²ÎÊı2ÎªÃ¿¸öÏûÏ¢1×Ö½Ú
	xQueue_AP = xQueueCreate(1, 1);
	if(xQueue_AP != NULL)
	{
		printf("APÄ£Ê½ÏûÏ¢¶ÓÁĞ´´½¨³É¹¦\r\n");
	}
	
	xCreatedEventGroup_SU03T = xEventGroupCreate();   //´´½¨ÊÂ¼ş
	if(xCreatedEventGroup_SU03T != NULL)
	{
		printf("SU03TÊÂ¼ş´´½¨³É¹¦\r\n");		
	}	
	
	
	// ´´½¨ÖÜÆÚÎª1000msµÄÈí¼ş¶¨Ê±Æ÷£¬×Ô¶¯ÖØ×°ÔØ(pdTRUE)
    xTimers1S = xTimerCreate("Timer1S", pdMS_TO_TICKS(1000), pdTRUE, (void *)0, vCallback1SFunction);
    if(xTimers1S != NULL)
    {
        xTimerStart(xTimers1S, 0); // Æô¶¯¶¨Ê±Æ÷
        printf("1SË¢ĞÂÈí¼ş¶¨Ê±Æ÷Æô¶¯³É¹¦\r\n");
    }
	
	vTaskStartScheduler();   //Æô¶¯µ÷¶ÈÆ÷
	
	while (1)
	{
	}
}

//ÑéÖ¤vTaskDelayºÍDelay_msµÄÇø±ğ		
//vTaskDelay(1000);  //ÏµÍ³µÄÑÓÊ±  ²ÎÊı:ÒªÑÓÊ±µÄ½ÚÅÄÊı  
//½ÚÅÄÓÉ¾ö¶¨£º#define configTICK_RATE_HZ ( ( TickType_t ) 1000 ) //RTOS Ïµ Í³ ½ÚÅÄÖĞ¶ÏµÄÆµÂÊ¡£¼´Ò»ÃëÖĞ¶ÏµÄ´ÎÊı£¬Ã¿´ÎÖĞ¶Ï RTOS ¶¼»á½øĞĞÈÎÎñµ÷¶È
//Èç¹ûÕâ¸öºêÊÇ1000,ÄÇÃ´Ò»¸ö½ÚÅÄ¾ÍÊÇ1s/1000=1ms
//	
//vTaskDelay	 »áÖ÷¶¯ÊÍ·ÅCPU
//Delay_ms     ²»»áÊÍ·ÅCPU£¬ÏëÒ»Ö±Õ¼ÓÃ


//LEDÈÎÎñº¯Êı
void vTaskLED1Code( void * pvParameters )
{
	uint32_t freeheap=0;
	TaskStatus_t taskinfo;//ÈÎÎñ×´Ì¬		
	for( ;; )
	{
		//#define configTOTAL_HEAP_SIZE ( ( size_t ) ( 17 * 1024 ) ) //ÏµÍ³ËùÓĞ×ÜµÄ¶Ñ´óĞ¡  64K¿Õ¼ä·ÖÅä
//		freeheap=xPortGetFreeHeapSize();//»ñÈ¡ÏµÍ³Ê£Óà¶ÑÕ»×Ü¿Õ¼ä´óĞ¡
////		printf("Õû¸öÏµÍ³Ê£Óà¶ÑÕ»¿Õ¼ä´óĞ¡£º%d×Ö½Ú\r\n",freeheap);
//		safe_printf("Õû¸öÏµÍ³Ê£Óà¶ÑÕ»¿Õ¼ä´óĞ¡£º%d×Ö½Ú\r\n",freeheap);
//		//»ñÈ¡Ä³Ò»ÈÎÎñµÄ×´Ì¬ĞÅÏ¢
//		//ÔÚFreeRTOSConfig.hÎÄ¼şÖĞºêÖÃ1 #define configUSE_TRACE_FACILITY 1 //ÆôÓÃ¿ÉÊÓ»¯¸ú×Ùµ÷ÊÔ
//		vTaskGetInfo(xHandle_LED1,&taskinfo,pdTRUE,eInvalid);//ÈÎÎñ¾ä±ú »ñÈ¡µ½µÄÈÎÎñ×´Ì¬ĞÅÏ¢ »ñÈ¡µ½µÄ¶ÑÕ»Ê£Óà¿Õ¼ä 
////		printf("xHandle_LED1Ê£Óà¶ÑÕ»¿Õ¼ä´óĞ¡£º%d×Ö\r\n",taskinfo.usStackHighWaterMark);	
//		safe_printf("LEDTask_HandleÊ£Óà¶ÑÕ»¿Õ¼ä´óĞ¡£º%d×Ö\r\n",taskinfo.usStackHighWaterMark);			
//		LED1_TOGGLE();		
//		vTaskDelay(1000);  //ÏµÍ³µÄÑÓÊ±,»áÊÍ·ÅCPU  ²ÎÊı:ÒªÑÓÊ±µÄ½ÚÅÄÊı 
////		Delay_ms(1000);  //Õ¼ÓÃCPU 
	}
}

//KEYÈÎÎñº¯Êı
void vTaskKEYCode( void * pvParameters )
{		
	TickType_t xLastWakeTime;
	const TickType_t xFrequency = 10;	  //ÑÓÊ±µÄ½ÚÅÄÊı
	xLastWakeTime = xTaskGetTickCount();  //»ñÈ¡µ±Ç°ÏµÍ³Ê±¼ä
	for( ;; )
	{		
		KEY_Handle();
		vTaskDelayUntil( &xLastWakeTime, xFrequency );	//ÏµÍ³µÄ¾ø¶ÔÑÓÊ±  ²ÎÊı:ÒªÑÓÊ±µÄ½ÚÅÄÊı	
	}
}

//KQMÈÎÎñº¯Êı
void vTaskKQMCode( void * pvParameters )
{	
	BaseType_t xReturn_Value;	
	for( ;; )
	{		
	
    xReturn_Value =xSemaphoreTake(xSemaphore_KQM,portMAX_DELAY);  //Ò»Ö±µÈ,Ö±µ½µÈµ½ĞÅºÅÁ¿,´òÓ¡³É¹¦		
		if(xReturn_Value==pdTRUE)
		{
			KQM_Handle();
		}
		else
		{
			printf("»ñÈ¡KQMĞÅºÅÁ¿Ê§°Ü\r\n");
		}		
	}
}

//SU03TÈÎÎñº¯Êı 
void vTaskSU03TCode( void * pvParameters )
{		
	EventBits_t uxBits;
	for( ;; )
	{		
		
		uxBits=xEventGroupWaitBits(xCreatedEventGroup_SU03T,SU03T_BIT_0,pdTRUE,pdTRUE,portMAX_DELAY);
		if(uxBits==SU03T_BIT_0)
		{
			SU03T_Handle();
		}
		else 
		{
			printf("SU03TÊÂ¼şÎ´·¢Éú\r\n");
		}		
	}
}

//LVGLÈÎÎñº¯Êı 
void vLvglTaskFunction( void * pvParameters )
{
	TickType_t xLastWakeTime;
	const TickType_t xPeriod = pdMS_TO_TICKS( 5 );
	xLastWakeTime = xTaskGetTickCount(); 

	for(;;)
	{		
		lv_task_handler();
		vTaskDelayUntil( &xLastWakeTime, xPeriod );//¾ø¶ÔÑÓÊ±
	}
}

//LVGLÆÁÄ»º¯Êı     
void vLvglTaskCode( void * pvParameters )
{
	TickType_t xLastWakeTime;
	const TickType_t xPeriod = pdMS_TO_TICKS( 5 );
	xLastWakeTime = xTaskGetTickCount(); 
	
	setup_scr_screen(&guider_ui); //´´½¨ÆÁÄ»  ºÍÆÁÄ»ÖĞµÄ¶ÔÏó
	lv_scr_load(guider_ui.screen); //¼ÓÔØÆÁÄ» 
	for(;;)
	{		
		lv_task_handler();
		vTaskDelayUntil( &xLastWakeTime, xPeriod );//¾ø¶ÔÑÓÊ±
	}
}

//Èí¼ş¶¨Ê±Æ÷»Øµ÷º¯Êı£¬Ïàµ±ÓÚÖ®Ç°¶¨Ê±Æ÷µÄÖĞ¶Ï·şÎñº¯Êı  ²»ÊÇ²»ÍË³öµÄÑ­»·
// Èí¼ş¶¨Ê±Æ÷»Øµ÷º¯Êı (Ã¿1Ãë´¥·¢)
void vCallback1SFunction( TimerHandle_t xTimer )
{
    char str_buf[50]; // ÓÃÓÚ×Ö·û´®¸ñÊ½»¯Æ´½ÓµÄ»º³åÇø

    // 1. »ñÈ¡²¢¸üĞÂRTCÊ±¼ä (¶ÔÓ¦ label_time)
    Now_Time_Cnt = RTC_GetCounter(); 
    Now_Time = localtime(&Now_Time_Cnt); 
    sprintf(str_buf, "%04d-%02d-%02d %02d:%02d:%02d",
            Now_Time->tm_year+1900, Now_Time->tm_mon+1, Now_Time->tm_mday,
            Now_Time->tm_hour, Now_Time->tm_min, Now_Time->tm_sec);
    lv_label_set_text(guider_ui.screen_label_time, str_buf);

    // 2. ¸üĞÂÎÂÊª¶È (¶ÔÓ¦ label_temp, label_hum)
    sprintf(str_buf, "æ¸©åº¦:\n%.1f Â°C", Dht.Tem); 
    lv_label_set_text(guider_ui.screen_label_temp, str_buf);

    sprintf(str_buf, "æ¹¿åº¦:\n%d %%", Dht.Hum);
    lv_label_set_text(guider_ui.screen_label_hum, str_buf);

    // 3. ¸üĞÂÑÌÎíÔ­Ê¼Öµ (¶ÔÓ¦ label_smoke)
    sprintf(str_buf, "çƒŸé›¾å€¼: %d", ADC_DMA_SMOKE_VALUE);
    lv_label_set_text(guider_ui.screen_label_smoke, str_buf);
    
    // Èç¹ûÏëÒªUIÉÏµÄÑÌÎí½ø¶ÈÌõ£¨bar_smoke£©Áª¶¯£¬¿É½â³ıÏÂ·½×¢ÊÍ (¼ÙÉèÁ¿³ÌÎª0-4096)
   // ÊıÖµ´óÓÚ2000Ö±½ÓÊÓÎª100%ÂúÌõ£¬·ÀÖ¹Òç³ö
	uint16_t smoke_val = ADC_DMA_SMOKE_VALUE > 2000 ? 2000 : ADC_DMA_SMOKE_VALUE;
	uint8_t smoke_percent = (smoke_val * 100) / 2000;
	lv_bar_set_value(guider_ui.screen_bar_smoke, smoke_percent, LV_ANIM_OFF);

    // 4. ¸üĞÂ¹âÕÕ¸¨ÖúÖµ (¶ÔÓ¦ label_light_adc)
    sprintf(str_buf, "å…‰ç…§è¾…åŠ©\n(ADC): %d", ADC_DMA_LIGHT_VALUE);
    lv_label_set_text(guider_ui.screen_label_light_adc, str_buf);

    // [Ô¤Áô] BH1750 ¹âÕÕ¶È (¶ÔÓ¦ label_light_bh)
    sprintf(str_buf, "å…‰ç…§:\n%.1f lx", BH1750_Lux_Value); 
    lv_label_set_text(guider_ui.screen_label_light_bh, str_buf);

    // 5. ¼ÆËã²¢¸üĞÂÏµÍ³ÔËĞĞÊ±¼ä (¶ÔÓ¦ label_run_time)
    uint32_t run_time_sec = xTaskGetTickCount() / 1000; // »ñÈ¡FreeRTOSÔËĞĞ×ÜÃëÊı
    sprintf(str_buf, "ç³»ç»Ÿè¿è¡Œæ—¶é—´:\n%02d:%02d:%02d", 
            (run_time_sec / 3600), (run_time_sec % 3600) / 60, (run_time_sec % 60));
    lv_label_set_text(guider_ui.screen_label_run_time, str_buf);
}

void vSensorTaskCode(void * pvParameters)
{
    TickType_t xLastWakeTime;
    const TickType_t xFrequency = pdMS_TO_TICKS(1000); // 1Ãë²É¼¯Ò»´Î
    xLastWakeTime = xTaskGetTickCount();
    
    for(;;)
    {
        // 1. »ñÈ¡ÎÂÊª¶È
        DHT_Handle();
        
        // 2. »ñÈ¡Ë«Í¨µÀADCÊı¾İ (ÑÌÎíºÍ¹âÕÕ¸¨Öú)
        ADC_DMA_Handle();
        
        // 3. »ñÈ¡ IIC µÄ BH1750 ¹âÕÕ¶È
        BH1750_Lux_Value = BH1750_Handle();

        // µ±¹âÕÕ¶ÈµÍÓÚ 50.0 lx Ê±£¬×Ô¶¯¿ªÆôÒ¹µÆ
        if(BH1750_Lux_Value < 20.0)
        {
            LED3_ON();
            LED4_ON();
            // Í¬²½¸üĞÂ LVGL ÆÁÄ»ÉÏµÄ¿ª¹Ø×´Ì¬Îª¿ªÆô
            lv_switch_on(guider_ui.screen_switch_nightlight, LV_ANIM_OFF); 
        }
        else
        {
            LED3_OFF();
            LED4_OFF();
            // Í¬²½¸üĞÂ LVGL ÆÁÄ»ÉÏµÄ¿ª¹Ø×´Ì¬Îª¹Ø±Õ
            lv_switch_off(guider_ui.screen_switch_nightlight, LV_ANIM_OFF);
        }

        //µ±ÑÌÎíÖµ³¬±ê(>2000) »ò ÎÂ¶È³¬±ê(>30¶È) Ê±Æô¶¯
        if(ADC_DMA_SMOKE_VALUE > 2000 || Dht.Tem > 30.0)
        {
           BEEP_ON();
        }
        else
        {
           BEEP_OFF();
        }
       
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

uint16_t PUBLISH_Period[2] = {0, 300}; // 300 * 10ms = 3Ãë·¢²¼Ò»´ÎÊı¾İ

void vNETTaskFunction(void * pvParameters)
{
    for(;;)
    {
        if(NET_State == 0)      { ESP_Connetc_Time(); }     // 0: »ñÈ¡ÌÔ±¦Ê±¼ä²¢Í¬²½RTC
        else if(NET_State == 1) { ESP_Connect_Weather(); }  // 1: »ñÈ¡ĞÄÖªÌìÆø
        else if(NET_State == 2) { ESP_Connect_NET(); }      // 2: ½¨Á¢OneNET TCPÁ¬½Ó
        else if(NET_State == 3) { MQTT_Connect(); }         // 3: MQTTµÇÂ¼
        else if(NET_State == 4) { MQTT_Subscribe(); }       // 4: MQTT¶©ÔÄÏÂĞĞÖ÷Ìâ
        else if(NET_State == 5) 
        {
            // ------------------ ÖÜÆÚ·¢²¼Êı¾İ ------------------
            PUBLISH_Period[0]++;
            if(PUBLISH_Period[0] >= PUBLISH_Period[1])
            {
                PUBLISH_Period[0] = 0;
                MQTT_Publish(); 
            }
            
            // ------------------ ÏÂĞĞ¿ØÖÆ½âÎöÂß¼­ ------------------
            if(Esp.R_Idle == 1) 
            {
                if(Esp.R_Buff[0] == 0x30) // Èç¹ûÊÕµ½Æ½Ì¨ÏÂ·¢Êı¾İµÄÌØÕ÷Í·
                {
                    printf("ÊÕµ½ÔÆÆ½Ì¨Ô­Ê¼ÏÂ·¢±¨ÎÄ: %s\r\n", &Esp.R_Buff[3]);

                    // Ôö¼ÓÌáÈ¡ÔÆÆ½Ì¨ÏÂ·¢µÄ¶¯Ì¬ ID µÄÂß¼­
                    char msg_id[16] = {0}; 
                    char *id_ptr = strstr((char *)&Esp.R_Buff[3], "\"id\":\"");
                    if(id_ptr != NULL)
                    {
                        id_ptr += 6; // Æ«ÒÆ¹ı "\"id\":\"" (6¸ö×Ö·û)
                        char *id_end = strchr(id_ptr, '\"');
                        if(id_end != NULL)
                        {
                            int len = id_end - id_ptr;
                            if(len < sizeof(msg_id)) {
                                memcpy(msg_id, id_ptr, len);
                                msg_id[len] = '\0';
                            }
                        }
                    }

                    // 1. ½âÎöµÆ¹â¿ª¹Ø (Switch_LED) -> ¿ØÖÆ LED1 & LED2
                    char *led_ptr = strstr((char *)&Esp.R_Buff[3], "\"Switch_LED\":");
                    if(led_ptr != NULL)
                    {
                        int led_state = 0;
                        sscanf(led_ptr, "\"Switch_LED\":%d", &led_state);
                        
                        if(led_state == 1) {
                            LED1_ON();  
                            LED2_ON();
                            lv_switch_on(guider_ui.screen_switch_light1, LV_ANIM_ON); 
                            printf("-> Ó²¼şÖ´ĞĞ: ¿ªÆô µÆ¹â\r\n");
                        } else {
                            LED1_OFF(); 
                            LED2_OFF();
                            lv_switch_off(guider_ui.screen_switch_light1, LV_ANIM_ON);
                            printf("-> Ó²¼şÖ´ĞĞ: ¹Ø±Õ µÆ¹â\r\n");
                        }
                        
                        // °Ñ MQTT_Set_Reply("2") »»³ÉÕæÊµµÄ msg_id
                        if(strlen(msg_id) > 0) {
                            MQTT_Set_Reply(msg_id); 
                        }
                    }
                    
                    // 2. ½âÎöÒ¹µÆ¿ª¹Ø (Switch_2) -> ¿ØÖÆ LED3 & LED4
                    char *sw2_ptr = strstr((char *)&Esp.R_Buff[3], "\"Switch_2\":");
                    if(sw2_ptr != NULL)
                    {
                        int sw2_state = 0;
                        sscanf(sw2_ptr, "\"Switch_2\":%d", &sw2_state);
                        
                        if(sw2_state == 1) {
                            LED3_ON();  
                            LED4_ON();  
                            lv_switch_on(guider_ui.screen_switch_nightlight, LV_ANIM_ON); 
                            printf("-> Ó²¼şÖ´ĞĞ: ¿ªÆô Ò¹µÆ\r\n");
                        } else {
                            LED3_OFF(); 
                            LED4_OFF(); 
                            lv_switch_off(guider_ui.screen_switch_nightlight, LV_ANIM_ON);
                            printf("-> Ó²¼şÖ´ĞĞ: ¹Ø±Õ Ò¹µÆ\r\n");
                        }
                        
                        // °Ñ MQTT_Set_Reply("2") »»³ÉÕæÊµµÄ msg_id
                        if(strlen(msg_id) > 0) {
                            MQTT_Set_Reply(msg_id); 
                        }
                    }
                }
                
                ESP_Clear_R_Buff(); // ½âÎöÍê±ØĞëÇå¿Õ½ÓÊÕÇø
                Esp.R_Idle = 0;
            }
        }
        
        vTaskDelay(10); 
    }
}



void vApplicationStackOverflowHook(TaskHandle_t xTask, char * pcTaskName )
{
	printf("ÈÎÎñÕ»ÇøÒç³öÁË\r\n");
	UBaseType_t uxHighWaterMark;
	//»ñÈ¡Ä¿Ç°ÈÎÎñ»¹Ê£Óà¶àÉÙ¿Õ¼äÄÜÓÃ
	uxHighWaterMark = uxTaskGetStackHighWaterMark( xTask );
	//																				µ±Ç°ÏµÍ³Ê±¼ä					ÈÎÎñÃû×Ö			Ê£Óà¿Õ¼ä
	printf ("%u : StackOverflow:%s(%lu)\r\n", xTaskGetTickCount(), pcTaskName, uxHighWaterMark);	
	while(1)
	{
//		NVIC_SystemReset();  //ÈÃµ¥Æ¬»úÖØÆô
	}
}

//ÄÚ´æÉêÇëÊ§°Ü¹³×Óº¯Êı  ÔÚFreeRTOSConfig.hÎÄ¼şÖĞºêÖÃ1 #define configUSE_MALLOC_FAILED_HOOK 1 //Ê¹ÓÃÄÚ´æÉêÇëÊ§°Ü¹³×Óº¯Êı
//µ÷ÓÃÌõ¼ş£ºÈÎÎñÔÚ´´½¨µÄÊ±ºò£¬ÉêÇëÄÚ´æ£¬ÉêÇë²»³É¹¦£¬¾Í»á¼ÓÔØ
void vApplicationMallocFailedHook (void)
{
	printf("ÄÚ´æÉêÇëÊ§°Ü\r\n");
	while(1)
	{
//		NVIC_SystemReset();  //ÈÃµ¥Æ¬»úÖØÆô
	}
}

//Ê±¼äÆ¬¹³×Óº¯Êı,Ã¿¸ö½ÚÅÄµ÷ÓÃ1´Î   #define configTICK_RATE_HZ ( ( TickType_t ) 1000 ) //RTOS Ïµ Í³ ½ÚÅÄÖĞ¶ÏµÄÆµÂÊ¡£
//¼´Ò»ÃëÖĞ¶ÏµÄ´ÎÊı£¬Ã¿´ÎÖĞ¶Ï RTOS ¶¼»á½øĞĞÈÎÎñµ÷¶È
//×¢Òâ:°Ñ¸ÃºêÖÃ1  #define configUSE_TICK_HOOK 1 //ÖÃ 1£ºÊ¹ÓÃÊ±¼äÆ¬¹³×Ó£¨Tick Hook£©£»ÖÃ 0£ººöÂÔÊ±¼äÆ¬¹³×Ó
//²»ÄÜÊÇËÀÑ­»·  
//µ÷ÓÃÌõ¼ş£ºÃ¿¸öÏµÍ³½ÚÅÄ´¥·¢£¬¼ÓÔØ¸Ãº¯Êı
void vApplicationTickHook(void)
{
	lv_tick_inc(1);//½Ó¿ÚµÄÊÊÅä24
}



//	//ÖĞ¶ÏÓÅÏÈ¼¶·Ö×é,¿ª»úµ÷ÓÃ1´Î,ËùÓĞµÄÖĞ¶Ï,¶¼°´ÕÕÕâ¸ö·Ö×é,ÇÀÕ¼ºÍ´Î¼¶µÄÖµÒªÔÚ·Ö×éºÏÀí·¶Î§ÄÚ
//#if (USE_STD_LIB==0)
//	NVIC_SetPriorityGrouping(5) ;//core_cm3.h 1430ĞĞ  2Î»ÇÀÕ¼ 2Î»´Î¼¶  ²Ù×÷SCB_AIRCRÎ»10:8
//#elif (USE_STD_LIB==1)
////void NVIC_PriorityGroupConfig(uint32_t NVIC_PriorityGroup);	 misc.h 196ĞĞ
//	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);  //2Î»ÇÀÕ¼ 2Î»´Î¼¶
//#endif 	
////__STATIC_INLINE uint32_t SysTick_Config(uint32_t ticks)	core_cm3.h 1827ĞĞ	
//	SysTick_Config(SystemCoreClock / 1000);  //ÏµÍ³¶¨Ê±Æ÷³õÊ¼»¯
///*ÖĞ¶ÏÖÜÆÚµÄÈ·¶¨
//	1.	¸ù¾İÑ¡ÔñµÄÊ±ÖÓÔ´£¬CTRL¼Ä´æÆ÷µÄÎ»2ÖÃ1£¬Ñ¡ÔñAHB(72M)×÷ÎªÊ±ÖÓÔ´
//	2.	ËùÒÔ¼ÆÊıµÄÆµÂÊF=72M
//	3.	¸üĞÂ1´ÎÊı¾İµÄÊ±¼ät=1/F=1/72000000 s
//	4.	¶¨Ê±Æ÷µÄÖĞ¶Ï´¥·¢ÖÜÆÚT=ARR*t   ARR:Ö¸ÖØ×°ÔØÖµ£¬Ò²¾ÍÊÇLOAD¼Ä´æÆ÷Öµ
//	5.	¼ÙÈçÏëÒª1msµÄÖÜÆÚT£¬ĞèÒª¼Æ¶àÉÙ´ÎÊı£¿
//	T=ARR*t=1ms=0.001s=ARR*1/72000000 s
//	ARR= T/t=1ms/(1/72000000 s)=72000
//	ËùÒÔARR=72000
//  6. 	ÏòÏÂ¼ÆÊı¼õµ½0Ö®ºó£¬×Ô¶¯µ÷ÓÃ  SysTick_Handler
//*/


