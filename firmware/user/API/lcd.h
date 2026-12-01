#ifndef __LCD_H_
#define __LCD_H_

#include "stm32f10x.h"

//LCD的FSMC地址结构体
typedef struct {
	vu16 LCD_REG;  //命令  0x6C0007FE     0111 1111 1110  HADDR_A11是0 所以FSMC_A10=0   
	vu16 LCD_RAM;  //数据  0x6C000800     1000 0000 0000  HADDR_A11是1 所以FSMC_A10=1
} LCD_TypeDef;
//使用NOR/SRAM的 Bank1.sector4(6C000000 -- 6FFFFFFF),地址位HADDR[27,26]=11 A10作为数据命令区分线 
//注意设置时STM32内部会右移一位对齐：参考手册表87		    
#define LCD_BASE        ((u32)(0x6C000000 | 0x000007FE))   //0x6C0007FE  
#define LCD             ((LCD_TypeDef *) LCD_BASE)	  //REG  0x6C0007FE   RAM  0x6C000800



//LCD参数
typedef struct  
{										    
	u16 width;			//LCD 宽度
	u16 height;			//LCD 高度
	u16 id;					//LCD ID
	u8  dir;				//横屏还是竖屏控制：0，竖屏；1，横屏。	
	u16	wramcmd;		//开始写gram指令
	u16  setxcmd;		//设置x坐标指令
	u16  setycmd;		//设置y坐标指令 
}_lcd_dev; 	 


//LCD屏幕扫描方向定义
#define L2R_U2D  0 //从左到右,从上到下
#define L2R_D2U  1 //从左到右,从下到上
#define R2L_U2D  2 //从右到左,从上到下
#define R2L_D2U  3 //从右到左,从下到上

#define U2D_L2R  4 //从上到下,从左到右
#define U2D_R2L  5 //从上到下,从右到左
#define D2U_L2R  6 //从下到上,从左到右
#define D2U_R2L  7 //从下到上,从右到左	 

#define DFT_SCAN_DIR  L2R_U2D  //默认的扫描方向

//LCD 背光控制
#define	LCD_LED(x)	(x?(GPIO_SetBits(GPIOB, GPIO_Pin_0)):(GPIO_ResetBits(GPIOB, GPIO_Pin_0)))	



//画笔颜色  RGB565
#define WHITE         	 	0xFFFF
#define BLACK         	 	0x0000	  
#define BLUE         	 		0x001F  
#define BRED             	0XF81F
#define GRED 			 				0XFFE0
#define GBLUE			 				0X07FF
#define RED           	 	0xF800
#define MAGENTA       	 	0xF81F
#define GREEN         	 	0x07E0
#define CYAN          	 	0x7FFF
#define YELLOW        	 	0xFFE0
#define BROWN 			 			0XBC40 //棕色
#define BRRED 			 			0XFC07 //棕红色
#define GRAY  			 			0X8430 //灰色



extern _lcd_dev lcddev;


void LCD_GPIOConfig(void);
void LCD_FSMCConfig(void);
void LCD_WR_REG(u16 regval);
void LCD_WR_DATA(u16 data);
void LCD_WriteRAM_Prepare(void);
u16 LCD_RD_DATA(void);
void LCD_WriteReg(u16 LCD_Reg,u16 LCD_RegValue);
void LCD_ReadID(void);
void LCD_Config(void);
void LCD_Scan_Dir(u8 dir);
void LCD_Display_Dir(u8 dir);
void LCD_Clear(u16 color);
void LCD_SetCursor(u16 Xpos, u16 Ypos);
void LCD_Init(void);
void LCD_DrawPoint(u16 x,u16 y);
void LCD_Fast_DrawPoint(u16 x,u16 y,u16 color);
void LCD_Fast_DrawPoint2(u16 x,u16 y,u16 * color);
void LCD_Set_Window(u16 sx,u16 sy,u16 width,u16 height);
void LCD_Fill(u16 sx,u16 sy,u16 ex,u16 ey,u16 color);
void LCD_Color_Fill(u16 sx,u16 sy,u16 ex,u16 ey,u16 *color);
void LCD_ShowChar(u16 x,u16 y,u8 num,u8 size,u8 mode);
void LCD_ShowString(u16 x,u16 y,u16 width,u16 height,u8 size,u8 *p);
void LCD_ShowPhoto(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t *p);
void LCD_ShowHz(uint16_t x, uint16_t y, uint16_t backColor, uint16_t fontColor, uint8_t buff[]);
void LCD_ShowChineseStr(uint16_t x, uint16_t y, uint16_t backColor, uint16_t fontColor, char str[]);
#endif
