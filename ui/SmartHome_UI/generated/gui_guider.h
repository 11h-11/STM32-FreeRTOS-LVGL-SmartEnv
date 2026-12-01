/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: MIT
 */

#ifndef GUI_GUIDER_H
#define GUI_GUIDER_H
#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl/lvgl.h"
#include "guider_fonts.h"

typedef struct
{
	lv_obj_t *screen;
	lv_obj_t *screen_cont_6;
	lv_obj_t *screen_switch_light1;
	lv_obj_t *screen_switch_nightlight;
	lv_obj_t *screen_cont_1;
	lv_obj_t *screen_label_net;
	lv_obj_t *screen_label_time;
	lv_obj_t *screen_cont_2;
	lv_obj_t *screen_img_2;
	lv_obj_t *screen_img_1;
	lv_obj_t *screen_label_hum;
	lv_obj_t *screen_label_temp;
	lv_obj_t *screen_cont_3;
	lv_obj_t *screen_bar_smoke;
	lv_obj_t *screen_label_smoke;
	lv_obj_t *screen_cont_4;
	lv_obj_t *screen_img_3;
	lv_obj_t *screen_label_light_adc;
	lv_obj_t *screen_label_light_bh;
	lv_obj_t *screen_cont_5;
	lv_obj_t *screen_label_weather;
	lv_obj_t *screen_label_run_time;
	lv_obj_t *screen_label_name_light1;
	lv_obj_t *screen_label_name_nightlight;
	lv_obj_t *screen_img_4;
}lv_ui;

void setup_ui(lv_ui *ui);
extern lv_ui guider_ui;
void setup_scr_screen(lv_ui *ui);
LV_IMG_DECLARE(_icon_temp_alpha_35x35);
LV_IMG_DECLARE(_icon_light_alpha_40x40);
LV_IMG_DECLARE(_icon_weather_alpha_35x35);
LV_IMG_DECLARE(_icon_hum_alpha_35x35);

#ifdef __cplusplus
}
#endif
#endif