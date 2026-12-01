#include "app.h"
#include "stdio.h"
#include "string.h"
#include "w25q64.h"

WIFI Wifi;


//参数初始化 	
void PARA_Init(void)
{
	sFLASH_EraseSector(PARA_W25_ADDR);  //如果需要擦除，打开这句话	
	sFLASH_ReadBuffer((uint8_t *)&Wifi,PARA_W25_ADDR,sizeof(Wifi));
	if(Wifi.Cs==1)
	{//校验通过
		printf("校验通过,Wifi_Name=%s,Wifi_Pwd=%s\r\n",Wifi.Name,Wifi.Pwd);
	}
  else
	{//校验未通过
		strcpy((char *)Wifi.Name,"YOUR_WIFI_SSID");
		strcpy((char *)Wifi.Pwd,"YOUR_WIFI_PASSWORD");
		Wifi.Cs=1;	
 		printf("校验不通过,写入默认参数Wifi_Name=%s,Wifi_Pwd=%s\r\n",Wifi.Name,Wifi.Pwd);	
		sFLASH_EraseSector(PARA_W25_ADDR);
		sFLASH_WriteBuffer((uint8_t *)&Wifi,PARA_W25_ADDR,sizeof(Wifi));	
	}
}
	
	


