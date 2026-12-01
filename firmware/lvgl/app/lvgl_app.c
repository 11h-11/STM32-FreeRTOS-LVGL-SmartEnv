#include "lvgl_app.h"
#include "lvgl.h"  
#include "stdio.h"

//移植测试
void Lvgl_Demo1(void)
{
	//测试代码--显示一个label  //接口的适配29
	lv_obj_t * label1 = lv_label_create(lv_scr_act(), NULL);
	lv_label_set_long_mode(label1, LV_LABEL_LONG_BREAK);     
	lv_label_set_recolor(label1, true);                      
	lv_label_set_align(label1, LV_LABEL_ALIGN_CENTER);
	lv_label_set_text(label1, "#0000ff Re-color# #ff00ff words# #ff0000 of a# label "
																										"and  wrap long text automatically.");
	lv_obj_set_width(label1, 150);
	lv_obj_align(label1, NULL, LV_ALIGN_CENTER, 0, -30);	
}

//验证父子对象
lv_obj_t * par=NULL;
lv_obj_t * obj1=NULL;
void Lvgl_Demo2(void)
{
  par = lv_obj_create(lv_scr_act(), NULL); /* 在当前屏幕中创建一个对象 */
  lv_obj_set_size(par, 100, 80);                      /* 设置对象的大小 */

  obj1 = lv_obj_create(par, NULL);         /* 基于前面创建的对象(par)创建一个子对象(obj1)，之前的对像成为父对象 */
  lv_obj_set_pos(obj1, 10, 10);                       /* 设置子对象的位置 */	
}

//验证对象层级
lv_obj_t * scr=NULL;
lv_obj_t * btn1=NULL;
lv_obj_t * btn2=NULL;
void Lvgl_Demo3(void)
{
	/* 创建一个屏幕 */
	scr = lv_obj_create(NULL, NULL);
	lv_scr_load(scr);                                                               /* 加载屏幕 */
	
	/* 创建2个按钮 */
	btn1 = lv_btn_create(scr, NULL);         /* 在屏幕上创建一个按钮 */
	lv_btn_set_fit(btn1, true);                   /* 启用根据内容自动调整大小 */
	lv_obj_set_pos(btn1, 60, 40);                                   /* 设置按钮的位置 */
	
	btn2 = lv_btn_create(scr, btn1);         /* 复制第一个按钮 */
	lv_obj_set_pos(btn2, 80, 60);                          /* 设置按钮的位置 */

	/* 为按钮添加标签 */
	lv_obj_t * label1 = lv_label_create(btn1, NULL);        /* 在第一个按钮上创建一个标签 */
	lv_label_set_text(label1, "Button 1");                  /* 设置标签的文本 */

	lv_obj_t * label2 = lv_label_create(btn2, NULL);        /* 在第二个按钮上创建一个标签 */
	lv_label_set_text(label2, "Button 2");                  /* 设置标签的文本 */	
}

static void my_event_cb(lv_obj_t * obj, lv_event_t event)
{
	switch(event) {
		case LV_EVENT_PRESSED:
				printf("Pressed\n");
				break;
		case LV_EVENT_SHORT_CLICKED:
				printf("Short clicked\n");
				break;
		case LV_EVENT_CLICKED:
				printf("Clicked\n");
				break;
		case LV_EVENT_LONG_PRESSED:
				printf("Long press\n");
				break;
		case LV_EVENT_LONG_PRESSED_REPEAT:
				printf("Long press repeat\n");
				break;
		case LV_EVENT_RELEASED:
				printf("Released\n");
				break;
	}
}

//验证事件
lv_obj_t * btn=NULL;
void Lvgl_Demo4(void)
{
	btn = lv_btn_create(lv_scr_act(), NULL);
	lv_obj_set_event_cb(btn, my_event_cb);   /*Assign an event callback*/
}

//验证屏幕
lv_obj_t * scr1=NULL;
lv_obj_t * scr2=NULL;
void Lvgl_Demo5(void)
{
	scr1 = lv_obj_create(NULL, NULL);	
	
	/*Create a switch and apply the styles*/
	lv_obj_t *sw1 = lv_switch_create(scr1, NULL);
	lv_obj_align(sw1, NULL, LV_ALIGN_CENTER, 0, -50);

	/*Copy the first switch and turn it ON*/
	lv_obj_t *sw2 = lv_switch_create(scr1, sw1);
	lv_switch_on(sw2, LV_ANIM_ON);
	lv_obj_align(sw2, NULL, LV_ALIGN_CENTER, 0, 50);
	
	scr2 = lv_obj_create(NULL, NULL);

	lv_obj_t  * calendar = lv_calendar_create(scr2, NULL);
	lv_obj_set_size(calendar, 235, 235);
	lv_obj_align(calendar, NULL, LV_ALIGN_CENTER, 0, 0);

	/*Make the date number smaller to be sure they fit into their area*/
	lv_obj_set_style_local_text_font(calendar, LV_CALENDAR_PART_DATE, LV_STATE_DEFAULT, lv_theme_get_font_small());

	/*Set today's date*/
	lv_calendar_date_t today;
	today.year = 2018;
	today.month = 10;
	today.day = 23;

	lv_calendar_set_today_date(calendar, &today);
	lv_calendar_set_showed_date(calendar, &today);

	/*Highlight a few days*/
	static lv_calendar_date_t highlighted_days[3];       /*Only its pointer will be saved so should be static*/
	highlighted_days[0].year = 2018;
	highlighted_days[0].month = 10;
	highlighted_days[0].day = 6;

	highlighted_days[1].year = 2018;
	highlighted_days[1].month = 10;
	highlighted_days[1].day = 11;

	highlighted_days[2].year = 2018;
	highlighted_days[2].month = 11;
	highlighted_days[2].day = 22;

	lv_calendar_set_highlighted_dates(calendar, highlighted_days, 3);	
}


//显示官方自带的图标字体
void Lvgl_Demo6(void)
{
	lv_obj_t * label1 = lv_label_create(lv_scr_act(), NULL);
	lv_label_set_text(label1, LV_SYMBOL_OK LV_SYMBOL_WIFI LV_SYMBOL_PLAY "Apply");
}

//通过官方工具显示任意汉字
extern lv_font_t My_font;   //两种声明方法都可以
//LV_FONT_DECLARE(My_font);
void Lvgl_Demo7(void)
{
	lv_obj_t * label4 = lv_label_create(lv_scr_act(), NULL);    //创建lalel,属于当前屏幕
	static lv_style_t style;   //定义风格变量
	lv_style_init(&style);	   //设置默认的风格信息
	lv_style_set_text_font(&style, LV_STATE_DEFAULT, &My_font);  //设置风格模式  第三个参数比较重要   在这三种选择 1.用官网提供的工具生成字模   2.自己创建字模文件   3.用GUI-guider生成的字模
	lv_obj_add_style(label4, LV_OBJ_PART_MAIN, &style);   //将风格添加到label4上
	lv_label_set_text(label4,"绌烘皵璐ㄩ噺妫�娴嬩华 ");   //显示的内容  要用UTF-8的编码输入  后面加个空格，不加可能会报错
	lv_obj_align(label4, NULL, LV_ALIGN_IN_TOP_MID, 0, 0);	 //label4显示的位置
	//基于目前的操作，如果要更改显示的内容，从新根据官网提供的工具生成，修改lv_label_set_text显示的内容
}

extern lv_font_t shidu;   //两种声明方法都可以
//LV_FONT_DECLARE(shidu);
//显示官方工具生成的图标图片
void Lvgl_Demo8(void)
{
	lv_obj_t * label5 = lv_label_create(lv_scr_act(), NULL);    //创建lalel,属于当前屏幕
	static lv_style_t style;   //定义风格变量
	lv_style_init(&style);	   //设置默认的风格信息
	lv_style_set_text_font(&style, LV_STATE_DEFAULT, &shidu);  //设置风格模式  第三个参数比较重要 
	lv_obj_add_style(label5, LV_OBJ_PART_MAIN, &style);   //将风格添加到label5上
	lv_label_set_text(label5,"\xEE\x98\x89");   //显示的内容  固定格式  通过网页生成的https://www.cogsci.ed.ac.uk/~richard/utf-8.cgi?input=0xe609&mode=hex
	lv_obj_align(label5, NULL, LV_ALIGN_CENTER, 0, 0);	 //label5显示的位置
}

//LV_IMG_DECLARE(wendu)
////显示官方工具生成的图片
//void Lvgl_Demo9(void)
//{
//	lv_obj_t * icon = lv_img_create(lv_scr_act(), NULL);  //创建图像,属于当前屏幕，后期可能需要修改创建到对应屏幕
//	lv_img_set_src(icon, &wendu);	//设置图片信息来源  通过官方软件生成的图片信息数组
//	lv_obj_align(icon, NULL, LV_ALIGN_CENTER, 0, 0);	 //图像显示的位置  0 0 表示前面参数的偏移位置
//	//修改图片的大小，需要通过画图软件修改分辨率大小	
//}

//验证容器
void Lvgl_Demo10(void)
{
	lv_obj_t * cont;  // 声明一个指向容器对象的指针

	// 创建一个容器对象，父对象为当前活动屏幕，参数NULL表示不使用已有对象作为模板
	cont = lv_cont_create(lv_scr_act(), NULL);
	// 启用自动重新对齐功能，当容器大小发生变化时会自动根据设定的对齐方式重新定位
	lv_obj_set_auto_realign(cont, true);
	// 设置容器的对齐方式为居中对齐，基准对象为NULL表示相对于父对象（屏幕）对齐
	// 偏移量为(0,0)，这些参数会在自动重新对齐时使用
	lv_obj_align_origo(cont, NULL, LV_ALIGN_IN_LEFT_MID, 0, 0);
	// 设置容器的大小适应方式为"紧贴"模式，即容器会根据子对象的大小自动调整自身尺寸
	lv_cont_set_fit(cont, LV_FIT_TIGHT);
	// 设置容器的布局为"列居中"布局，子对象会在垂直方向排列并水平居中
	lv_cont_set_layout(cont, LV_LAYOUT_COLUMN_MID);

	lv_obj_t * label;  // 声明一个指向标签对象的指针
	// 在容器中创建一个标签对象，参数NULL表示不使用已有对象作为模板
	label = lv_label_create(cont, NULL);
	// 设置标签的文本内容为"Short text"（短文本）
	lv_label_set_text(label, "Short text");

	/* 刷新并在此暂停一段时间，以观察容器`fit`（自适应）属性的效果 */
	uint32_t t;          // 用于记录时间的变量
	lv_refr_now(NULL);   // 立即强制刷新显示
	t = lv_tick_get();   // 获取当前系统滴答时间
	while(lv_tick_elaps(t) < 500);  // 循环等待500毫秒，以便观察界面变化

	// 在容器中再创建一个新的标签对象
	label = lv_label_create(cont, NULL);
	// 设置该标签的文本为"It is a long text"（这是一段长文本）
	lv_label_set_text(label, "It is a long text");

	/* 同样在这里等待一段时间 */
	lv_refr_now(NULL);   // 立即强制刷新显示
	t = lv_tick_get();   // 获取当前系统滴答时间
	while(lv_tick_elaps(t) < 500);  // 循环等待500毫秒

	// 在容器中再创建第三个标签对象
	label = lv_label_create(cont, NULL);
	// 设置该标签的文本为"Here is an even longer text"（这里有更长的文本）
	lv_label_set_text(label, "Here is an even longer text");
}
