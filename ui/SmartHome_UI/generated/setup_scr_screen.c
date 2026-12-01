/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: MIT
 */

#include "lvgl/lvgl.h"
#include <stdio.h>
#include "gui_guider.h"
#include "events_init.h"
#include "custom.h"


void setup_scr_screen(lv_ui *ui){

	//Write codes screen
	ui->screen = lv_obj_create(NULL, NULL);

	//Write style LV_OBJ_PART_MAIN for screen
	static lv_style_t style_screen_main;
	lv_style_reset(&style_screen_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_main
	lv_style_set_bg_color(&style_screen_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_opa(&style_screen_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen, LV_OBJ_PART_MAIN, &style_screen_main);

	//Write codes screen_cont_6
	ui->screen_cont_6 = lv_cont_create(ui->screen, NULL);

	//Write style LV_CONT_PART_MAIN for screen_cont_6
	static lv_style_t style_screen_cont_6_main;
	lv_style_reset(&style_screen_cont_6_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_cont_6_main
	lv_style_set_radius(&style_screen_cont_6_main, LV_STATE_DEFAULT, 0);
	lv_style_set_bg_color(&style_screen_cont_6_main, LV_STATE_DEFAULT, lv_color_make(0x00, 0xa3, 0xf5));
	lv_style_set_bg_grad_color(&style_screen_cont_6_main, LV_STATE_DEFAULT, lv_color_make(0x00, 0xc0, 0xf0));
	lv_style_set_bg_grad_dir(&style_screen_cont_6_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_cont_6_main, LV_STATE_DEFAULT, 255);
	lv_style_set_border_color(&style_screen_cont_6_main, LV_STATE_DEFAULT, lv_color_make(0x99, 0x99, 0x99));
	lv_style_set_border_width(&style_screen_cont_6_main, LV_STATE_DEFAULT, 0);
	lv_style_set_border_opa(&style_screen_cont_6_main, LV_STATE_DEFAULT, 255);
	lv_style_set_pad_left(&style_screen_cont_6_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_cont_6_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_cont_6_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_cont_6_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_cont_6, LV_CONT_PART_MAIN, &style_screen_cont_6_main);
	lv_obj_set_pos(ui->screen_cont_6, 0, 0);
	lv_obj_set_size(ui->screen_cont_6, 320, 240);
	lv_obj_set_click(ui->screen_cont_6, false);
	lv_cont_set_layout(ui->screen_cont_6, LV_LAYOUT_OFF);
	lv_cont_set_fit(ui->screen_cont_6, LV_FIT_NONE);

	//Write codes screen_switch_light1
	ui->screen_switch_light1 = lv_switch_create(ui->screen, NULL);

	//Write style LV_SWITCH_PART_BG for screen_switch_light1
	static lv_style_t style_screen_switch_light1_bg;
	lv_style_reset(&style_screen_switch_light1_bg);

	//Write style state: LV_STATE_DEFAULT for style_screen_switch_light1_bg
	lv_style_set_radius(&style_screen_switch_light1_bg, LV_STATE_DEFAULT, 100);
	lv_style_set_bg_color(&style_screen_switch_light1_bg, LV_STATE_DEFAULT, lv_color_make(0xd4, 0xd7, 0xd9));
	lv_style_set_bg_grad_color(&style_screen_switch_light1_bg, LV_STATE_DEFAULT, lv_color_make(0xd4, 0xd7, 0xd9));
	lv_style_set_bg_grad_dir(&style_screen_switch_light1_bg, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_switch_light1_bg, LV_STATE_DEFAULT, 255);
	lv_obj_add_style(ui->screen_switch_light1, LV_SWITCH_PART_BG, &style_screen_switch_light1_bg);

	//Write style LV_SWITCH_PART_INDIC for screen_switch_light1
	static lv_style_t style_screen_switch_light1_indic;
	lv_style_reset(&style_screen_switch_light1_indic);

	//Write style state: LV_STATE_DEFAULT for style_screen_switch_light1_indic
	lv_style_set_radius(&style_screen_switch_light1_indic, LV_STATE_DEFAULT, 100);
	lv_style_set_bg_color(&style_screen_switch_light1_indic, LV_STATE_DEFAULT, lv_color_make(0x00, 0xa1, 0xb5));
	lv_style_set_bg_grad_color(&style_screen_switch_light1_indic, LV_STATE_DEFAULT, lv_color_make(0x00, 0xa1, 0xb5));
	lv_style_set_bg_grad_dir(&style_screen_switch_light1_indic, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_switch_light1_indic, LV_STATE_DEFAULT, 255);
	lv_obj_add_style(ui->screen_switch_light1, LV_SWITCH_PART_INDIC, &style_screen_switch_light1_indic);

	//Write style LV_SWITCH_PART_KNOB for screen_switch_light1
	static lv_style_t style_screen_switch_light1_knob;
	lv_style_reset(&style_screen_switch_light1_knob);

	//Write style state: LV_STATE_DEFAULT for style_screen_switch_light1_knob
	lv_style_set_radius(&style_screen_switch_light1_knob, LV_STATE_DEFAULT, 100);
	lv_style_set_bg_color(&style_screen_switch_light1_knob, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_color(&style_screen_switch_light1_knob, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_dir(&style_screen_switch_light1_knob, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_switch_light1_knob, LV_STATE_DEFAULT, 255);
	lv_obj_add_style(ui->screen_switch_light1, LV_SWITCH_PART_KNOB, &style_screen_switch_light1_knob);
	lv_obj_set_pos(ui->screen_switch_light1, 104, 211);
	lv_obj_set_size(ui->screen_switch_light1, 40, 20);
	lv_switch_set_anim_time(ui->screen_switch_light1, 600);

	//Write codes screen_switch_nightlight
	ui->screen_switch_nightlight = lv_switch_create(ui->screen, NULL);

	//Write style LV_SWITCH_PART_BG for screen_switch_nightlight
	static lv_style_t style_screen_switch_nightlight_bg;
	lv_style_reset(&style_screen_switch_nightlight_bg);

	//Write style state: LV_STATE_DEFAULT for style_screen_switch_nightlight_bg
	lv_style_set_radius(&style_screen_switch_nightlight_bg, LV_STATE_DEFAULT, 100);
	lv_style_set_bg_color(&style_screen_switch_nightlight_bg, LV_STATE_DEFAULT, lv_color_make(0xd4, 0xd7, 0xd9));
	lv_style_set_bg_grad_color(&style_screen_switch_nightlight_bg, LV_STATE_DEFAULT, lv_color_make(0xd4, 0xd7, 0xd9));
	lv_style_set_bg_grad_dir(&style_screen_switch_nightlight_bg, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_switch_nightlight_bg, LV_STATE_DEFAULT, 255);
	lv_obj_add_style(ui->screen_switch_nightlight, LV_SWITCH_PART_BG, &style_screen_switch_nightlight_bg);

	//Write style LV_SWITCH_PART_INDIC for screen_switch_nightlight
	static lv_style_t style_screen_switch_nightlight_indic;
	lv_style_reset(&style_screen_switch_nightlight_indic);

	//Write style state: LV_STATE_DEFAULT for style_screen_switch_nightlight_indic
	lv_style_set_radius(&style_screen_switch_nightlight_indic, LV_STATE_DEFAULT, 100);
	lv_style_set_bg_color(&style_screen_switch_nightlight_indic, LV_STATE_DEFAULT, lv_color_make(0x00, 0xa1, 0xb5));
	lv_style_set_bg_grad_color(&style_screen_switch_nightlight_indic, LV_STATE_DEFAULT, lv_color_make(0x00, 0xa1, 0xb5));
	lv_style_set_bg_grad_dir(&style_screen_switch_nightlight_indic, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_switch_nightlight_indic, LV_STATE_DEFAULT, 255);
	lv_obj_add_style(ui->screen_switch_nightlight, LV_SWITCH_PART_INDIC, &style_screen_switch_nightlight_indic);

	//Write style LV_SWITCH_PART_KNOB for screen_switch_nightlight
	static lv_style_t style_screen_switch_nightlight_knob;
	lv_style_reset(&style_screen_switch_nightlight_knob);

	//Write style state: LV_STATE_DEFAULT for style_screen_switch_nightlight_knob
	lv_style_set_radius(&style_screen_switch_nightlight_knob, LV_STATE_DEFAULT, 100);
	lv_style_set_bg_color(&style_screen_switch_nightlight_knob, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_color(&style_screen_switch_nightlight_knob, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_dir(&style_screen_switch_nightlight_knob, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_switch_nightlight_knob, LV_STATE_DEFAULT, 255);
	lv_obj_add_style(ui->screen_switch_nightlight, LV_SWITCH_PART_KNOB, &style_screen_switch_nightlight_knob);
	lv_obj_set_pos(ui->screen_switch_nightlight, 262, 210);
	lv_obj_set_size(ui->screen_switch_nightlight, 40, 20);
	lv_switch_set_anim_time(ui->screen_switch_nightlight, 600);

	//Write codes screen_cont_1
	ui->screen_cont_1 = lv_cont_create(ui->screen, NULL);

	//Write style LV_CONT_PART_MAIN for screen_cont_1
	static lv_style_t style_screen_cont_1_main;
	lv_style_reset(&style_screen_cont_1_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_cont_1_main
	lv_style_set_radius(&style_screen_cont_1_main, LV_STATE_DEFAULT, 0);
	lv_style_set_bg_color(&style_screen_cont_1_main, LV_STATE_DEFAULT, lv_color_make(0x00, 0x79, 0xfa));
	lv_style_set_bg_grad_color(&style_screen_cont_1_main, LV_STATE_DEFAULT, lv_color_make(0x01, 0x96, 0xd5));
	lv_style_set_bg_grad_dir(&style_screen_cont_1_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_cont_1_main, LV_STATE_DEFAULT, 254);
	lv_style_set_border_color(&style_screen_cont_1_main, LV_STATE_DEFAULT, lv_color_make(0x99, 0x99, 0x99));
	lv_style_set_border_width(&style_screen_cont_1_main, LV_STATE_DEFAULT, 1);
	lv_style_set_border_opa(&style_screen_cont_1_main, LV_STATE_DEFAULT, 255);
	lv_style_set_pad_left(&style_screen_cont_1_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_cont_1_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_cont_1_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_cont_1_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_cont_1, LV_CONT_PART_MAIN, &style_screen_cont_1_main);
	lv_obj_set_pos(ui->screen_cont_1, 0, 0);
	lv_obj_set_size(ui->screen_cont_1, 320, 30);
	lv_obj_set_click(ui->screen_cont_1, false);

	//Write codes screen_label_net
	ui->screen_label_net = lv_label_create(ui->screen_cont_1, NULL);
	lv_label_set_text(ui->screen_label_net, "WiFi: 已连接");
	lv_label_set_long_mode(ui->screen_label_net, LV_LABEL_LONG_BREAK);
	lv_label_set_align(ui->screen_label_net, LV_LABEL_ALIGN_CENTER);

	//Write style LV_LABEL_PART_MAIN for screen_label_net
	static lv_style_t style_screen_label_net_main;
	lv_style_reset(&style_screen_label_net_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_label_net_main
	lv_style_set_radius(&style_screen_label_net_main, LV_STATE_DEFAULT, 0);
	lv_style_set_bg_color(&style_screen_label_net_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_color(&style_screen_label_net_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_dir(&style_screen_label_net_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_label_net_main, LV_STATE_DEFAULT, 0);
	lv_style_set_text_color(&style_screen_label_net_main, LV_STATE_DEFAULT, lv_color_make(0xf5, 0xef, 0xef));
	lv_style_set_text_font(&style_screen_label_net_main, LV_STATE_DEFAULT, &lv_font_simsun_12);
	lv_style_set_text_letter_space(&style_screen_label_net_main, LV_STATE_DEFAULT, 2);
	lv_style_set_pad_left(&style_screen_label_net_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_label_net_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_label_net_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_label_net_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_label_net, LV_LABEL_PART_MAIN, &style_screen_label_net_main);
	lv_obj_set_pos(ui->screen_label_net, 140, 2);
	lv_obj_set_size(ui->screen_label_net, 180, 0);

	//Write codes screen_label_time
	ui->screen_label_time = lv_label_create(ui->screen_cont_1, NULL);
	lv_label_set_text(ui->screen_label_time, "2026-08-27 12:00:00");
	lv_label_set_long_mode(ui->screen_label_time, LV_LABEL_LONG_BREAK);
	lv_label_set_align(ui->screen_label_time, LV_LABEL_ALIGN_CENTER);

	//Write style LV_LABEL_PART_MAIN for screen_label_time
	static lv_style_t style_screen_label_time_main;
	lv_style_reset(&style_screen_label_time_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_label_time_main
	lv_style_set_radius(&style_screen_label_time_main, LV_STATE_DEFAULT, 0);
	lv_style_set_bg_color(&style_screen_label_time_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_color(&style_screen_label_time_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_dir(&style_screen_label_time_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_label_time_main, LV_STATE_DEFAULT, 0);
	lv_style_set_text_color(&style_screen_label_time_main, LV_STATE_DEFAULT, lv_color_make(0xec, 0xe4, 0xe4));
	lv_style_set_text_font(&style_screen_label_time_main, LV_STATE_DEFAULT, &lv_font_simsun_12);
	lv_style_set_text_letter_space(&style_screen_label_time_main, LV_STATE_DEFAULT, 2);
	lv_style_set_pad_left(&style_screen_label_time_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_label_time_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_label_time_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_label_time_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_label_time, LV_LABEL_PART_MAIN, &style_screen_label_time_main);
	lv_obj_set_pos(ui->screen_label_time, 2, 2);
	lv_obj_set_size(ui->screen_label_time, 180, 0);
	lv_cont_set_layout(ui->screen_cont_1, LV_LAYOUT_OFF);
	lv_cont_set_fit(ui->screen_cont_1, LV_FIT_NONE);

	//Write codes screen_cont_2
	ui->screen_cont_2 = lv_cont_create(ui->screen, NULL);

	//Write style LV_CONT_PART_MAIN for screen_cont_2
	static lv_style_t style_screen_cont_2_main;
	lv_style_reset(&style_screen_cont_2_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_cont_2_main
	lv_style_set_radius(&style_screen_cont_2_main, LV_STATE_DEFAULT, 8);
	lv_style_set_bg_color(&style_screen_cont_2_main, LV_STATE_DEFAULT, lv_color_make(0xf5, 0xf5, 0xdc));
	lv_style_set_bg_grad_color(&style_screen_cont_2_main, LV_STATE_DEFAULT, lv_color_make(0xf5, 0xf5, 0xdc));
	lv_style_set_bg_grad_dir(&style_screen_cont_2_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_cont_2_main, LV_STATE_DEFAULT, 255);
	lv_style_set_border_color(&style_screen_cont_2_main, LV_STATE_DEFAULT, lv_color_make(0x99, 0x99, 0x99));
	lv_style_set_border_width(&style_screen_cont_2_main, LV_STATE_DEFAULT, 0);
	lv_style_set_border_opa(&style_screen_cont_2_main, LV_STATE_DEFAULT, 255);
	lv_style_set_pad_left(&style_screen_cont_2_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_cont_2_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_cont_2_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_cont_2_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_cont_2, LV_CONT_PART_MAIN, &style_screen_cont_2_main);
	lv_obj_set_pos(ui->screen_cont_2, 5, 35);
	lv_obj_set_size(ui->screen_cont_2, 150, 80);
	lv_obj_set_click(ui->screen_cont_2, false);

	//Write codes screen_img_2
	ui->screen_img_2 = lv_img_create(ui->screen_cont_2, NULL);

	//Write style LV_IMG_PART_MAIN for screen_img_2
	static lv_style_t style_screen_img_2_main;
	lv_style_reset(&style_screen_img_2_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_img_2_main
	lv_style_set_image_recolor(&style_screen_img_2_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_image_recolor_opa(&style_screen_img_2_main, LV_STATE_DEFAULT, 0);
	lv_style_set_image_opa(&style_screen_img_2_main, LV_STATE_DEFAULT, 255);
	lv_obj_add_style(ui->screen_img_2, LV_IMG_PART_MAIN, &style_screen_img_2_main);
	lv_obj_set_pos(ui->screen_img_2, 16, 37);
	lv_obj_set_size(ui->screen_img_2, 35, 35);
	lv_obj_set_click(ui->screen_img_2, true);
	lv_img_set_src(ui->screen_img_2,&_icon_hum_alpha_35x35);
	lv_img_set_pivot(ui->screen_img_2, 0,0);
	lv_img_set_angle(ui->screen_img_2, 0);

	//Write codes screen_img_1
	ui->screen_img_1 = lv_img_create(ui->screen_cont_2, NULL);

	//Write style LV_IMG_PART_MAIN for screen_img_1
	static lv_style_t style_screen_img_1_main;
	lv_style_reset(&style_screen_img_1_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_img_1_main
	lv_style_set_image_recolor(&style_screen_img_1_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_image_recolor_opa(&style_screen_img_1_main, LV_STATE_DEFAULT, 0);
	lv_style_set_image_opa(&style_screen_img_1_main, LV_STATE_DEFAULT, 255);
	lv_obj_add_style(ui->screen_img_1, LV_IMG_PART_MAIN, &style_screen_img_1_main);
	lv_obj_set_pos(ui->screen_img_1, 15, 2);
	lv_obj_set_size(ui->screen_img_1, 35, 35);
	lv_obj_set_click(ui->screen_img_1, true);
	lv_img_set_src(ui->screen_img_1,&_icon_temp_alpha_35x35);
	lv_img_set_pivot(ui->screen_img_1, 0,0);
	lv_img_set_angle(ui->screen_img_1, 0);

	//Write codes screen_label_hum
	ui->screen_label_hum = lv_label_create(ui->screen_cont_2, NULL);
	lv_label_set_text(ui->screen_label_hum, "湿度: 60 %");
	lv_label_set_long_mode(ui->screen_label_hum, LV_LABEL_LONG_BREAK);
	lv_label_set_align(ui->screen_label_hum, LV_LABEL_ALIGN_CENTER);

	//Write style LV_LABEL_PART_MAIN for screen_label_hum
	static lv_style_t style_screen_label_hum_main;
	lv_style_reset(&style_screen_label_hum_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_label_hum_main
	lv_style_set_radius(&style_screen_label_hum_main, LV_STATE_DEFAULT, 0);
	lv_style_set_bg_color(&style_screen_label_hum_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_color(&style_screen_label_hum_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_dir(&style_screen_label_hum_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_label_hum_main, LV_STATE_DEFAULT, 0);
	lv_style_set_text_color(&style_screen_label_hum_main, LV_STATE_DEFAULT, lv_color_make(0x00, 0x00, 0x00));
	lv_style_set_text_font(&style_screen_label_hum_main, LV_STATE_DEFAULT, &lv_font_simsun_12);
	lv_style_set_text_letter_space(&style_screen_label_hum_main, LV_STATE_DEFAULT, 2);
	lv_style_set_pad_left(&style_screen_label_hum_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_label_hum_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_label_hum_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_label_hum_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_label_hum, LV_LABEL_PART_MAIN, &style_screen_label_hum_main);
	lv_obj_set_pos(ui->screen_label_hum, 69, 43);
	lv_obj_set_size(ui->screen_label_hum, 57, 0);

	//Write codes screen_label_temp
	ui->screen_label_temp = lv_label_create(ui->screen_cont_2, NULL);
	lv_label_set_text(ui->screen_label_temp, "温度: 25.4 °C");
	lv_label_set_long_mode(ui->screen_label_temp, LV_LABEL_LONG_BREAK);
	lv_label_set_align(ui->screen_label_temp, LV_LABEL_ALIGN_CENTER);

	//Write style LV_LABEL_PART_MAIN for screen_label_temp
	static lv_style_t style_screen_label_temp_main;
	lv_style_reset(&style_screen_label_temp_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_label_temp_main
	lv_style_set_radius(&style_screen_label_temp_main, LV_STATE_DEFAULT, 0);
	lv_style_set_bg_color(&style_screen_label_temp_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_color(&style_screen_label_temp_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_dir(&style_screen_label_temp_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_label_temp_main, LV_STATE_DEFAULT, 0);
	lv_style_set_text_color(&style_screen_label_temp_main, LV_STATE_DEFAULT, lv_color_make(0x00, 0x00, 0x00));
	lv_style_set_text_font(&style_screen_label_temp_main, LV_STATE_DEFAULT, &lv_font_simsun_12);
	lv_style_set_text_letter_space(&style_screen_label_temp_main, LV_STATE_DEFAULT, 2);
	lv_style_set_pad_left(&style_screen_label_temp_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_label_temp_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_label_temp_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_label_temp_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_label_temp, LV_LABEL_PART_MAIN, &style_screen_label_temp_main);
	lv_obj_set_pos(ui->screen_label_temp, 67, 7);
	lv_obj_set_size(ui->screen_label_temp, 65, 0);
	lv_cont_set_layout(ui->screen_cont_2, LV_LAYOUT_OFF);
	lv_cont_set_fit(ui->screen_cont_2, LV_FIT_NONE);

	//Write codes screen_cont_3
	ui->screen_cont_3 = lv_cont_create(ui->screen, NULL);

	//Write style LV_CONT_PART_MAIN for screen_cont_3
	static lv_style_t style_screen_cont_3_main;
	lv_style_reset(&style_screen_cont_3_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_cont_3_main
	lv_style_set_radius(&style_screen_cont_3_main, LV_STATE_DEFAULT, 8);
	lv_style_set_bg_color(&style_screen_cont_3_main, LV_STATE_DEFAULT, lv_color_make(0xf5, 0xf5, 0xdc));
	lv_style_set_bg_grad_color(&style_screen_cont_3_main, LV_STATE_DEFAULT, lv_color_make(0xf5, 0xf5, 0xdc));
	lv_style_set_bg_grad_dir(&style_screen_cont_3_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_cont_3_main, LV_STATE_DEFAULT, 255);
	lv_style_set_border_color(&style_screen_cont_3_main, LV_STATE_DEFAULT, lv_color_make(0x99, 0x99, 0x99));
	lv_style_set_border_width(&style_screen_cont_3_main, LV_STATE_DEFAULT, 0);
	lv_style_set_border_opa(&style_screen_cont_3_main, LV_STATE_DEFAULT, 255);
	lv_style_set_pad_left(&style_screen_cont_3_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_cont_3_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_cont_3_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_cont_3_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_cont_3, LV_CONT_PART_MAIN, &style_screen_cont_3_main);
	lv_obj_set_pos(ui->screen_cont_3, 165, 35);
	lv_obj_set_size(ui->screen_cont_3, 150, 80);
	lv_obj_set_click(ui->screen_cont_3, false);

	//Write codes screen_bar_smoke
	ui->screen_bar_smoke = lv_bar_create(ui->screen_cont_3, NULL);

	//Write style LV_BAR_PART_BG for screen_bar_smoke
	static lv_style_t style_screen_bar_smoke_bg;
	lv_style_reset(&style_screen_bar_smoke_bg);

	//Write style state: LV_STATE_DEFAULT for style_screen_bar_smoke_bg
	lv_style_set_radius(&style_screen_bar_smoke_bg, LV_STATE_DEFAULT, 10);
	lv_style_set_bg_color(&style_screen_bar_smoke_bg, LV_STATE_DEFAULT, lv_color_make(0xd4, 0xd7, 0xd9));
	lv_style_set_bg_grad_color(&style_screen_bar_smoke_bg, LV_STATE_DEFAULT, lv_color_make(0xd4, 0xd7, 0xd9));
	lv_style_set_bg_grad_dir(&style_screen_bar_smoke_bg, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_bar_smoke_bg, LV_STATE_DEFAULT, 255);
	lv_style_set_pad_left(&style_screen_bar_smoke_bg, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_bar_smoke_bg, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_bar_smoke_bg, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_bar_smoke_bg, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_bar_smoke, LV_BAR_PART_BG, &style_screen_bar_smoke_bg);

	//Write style LV_BAR_PART_INDIC for screen_bar_smoke
	static lv_style_t style_screen_bar_smoke_indic;
	lv_style_reset(&style_screen_bar_smoke_indic);

	//Write style state: LV_STATE_DEFAULT for style_screen_bar_smoke_indic
	lv_style_set_radius(&style_screen_bar_smoke_indic, LV_STATE_DEFAULT, 10);
	lv_style_set_bg_color(&style_screen_bar_smoke_indic, LV_STATE_DEFAULT, lv_color_make(0x01, 0xa2, 0xb1));
	lv_style_set_bg_grad_color(&style_screen_bar_smoke_indic, LV_STATE_DEFAULT, lv_color_make(0x01, 0xa2, 0xb1));
	lv_style_set_bg_grad_dir(&style_screen_bar_smoke_indic, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_bar_smoke_indic, LV_STATE_DEFAULT, 255);
	lv_obj_add_style(ui->screen_bar_smoke, LV_BAR_PART_INDIC, &style_screen_bar_smoke_indic);
	lv_obj_set_pos(ui->screen_bar_smoke, 27, 31);
	lv_obj_set_size(ui->screen_bar_smoke, 90, 20);
	lv_bar_set_anim_time(ui->screen_bar_smoke,1000);
	lv_bar_set_value(ui->screen_bar_smoke,50,LV_ANIM_OFF);
	lv_bar_set_range(ui->screen_bar_smoke,0,100);

	//Write codes screen_label_smoke
	ui->screen_label_smoke = lv_label_create(ui->screen_cont_3, NULL);
	lv_label_set_text(ui->screen_label_smoke, "烟雾值: 1024");
	lv_label_set_long_mode(ui->screen_label_smoke, LV_LABEL_LONG_BREAK);
	lv_label_set_align(ui->screen_label_smoke, LV_LABEL_ALIGN_CENTER);

	//Write style LV_LABEL_PART_MAIN for screen_label_smoke
	static lv_style_t style_screen_label_smoke_main;
	lv_style_reset(&style_screen_label_smoke_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_label_smoke_main
	lv_style_set_radius(&style_screen_label_smoke_main, LV_STATE_DEFAULT, 0);
	lv_style_set_bg_color(&style_screen_label_smoke_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_color(&style_screen_label_smoke_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_dir(&style_screen_label_smoke_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_label_smoke_main, LV_STATE_DEFAULT, 0);
	lv_style_set_text_color(&style_screen_label_smoke_main, LV_STATE_DEFAULT, lv_color_make(0x00, 0x00, 0x00));
	lv_style_set_text_font(&style_screen_label_smoke_main, LV_STATE_DEFAULT, &lv_font_simsun_12);
	lv_style_set_text_letter_space(&style_screen_label_smoke_main, LV_STATE_DEFAULT, 2);
	lv_style_set_pad_left(&style_screen_label_smoke_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_label_smoke_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_label_smoke_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_label_smoke_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_label_smoke, LV_LABEL_PART_MAIN, &style_screen_label_smoke_main);
	lv_obj_set_pos(ui->screen_label_smoke, 23, 9);
	lv_obj_set_size(ui->screen_label_smoke, 100, 0);
	lv_cont_set_layout(ui->screen_cont_3, LV_LAYOUT_OFF);
	lv_cont_set_fit(ui->screen_cont_3, LV_FIT_NONE);

	//Write codes screen_cont_4
	ui->screen_cont_4 = lv_cont_create(ui->screen, NULL);

	//Write style LV_CONT_PART_MAIN for screen_cont_4
	static lv_style_t style_screen_cont_4_main;
	lv_style_reset(&style_screen_cont_4_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_cont_4_main
	lv_style_set_radius(&style_screen_cont_4_main, LV_STATE_DEFAULT, 8);
	lv_style_set_bg_color(&style_screen_cont_4_main, LV_STATE_DEFAULT, lv_color_make(0xf5, 0xf5, 0xdc));
	lv_style_set_bg_grad_color(&style_screen_cont_4_main, LV_STATE_DEFAULT, lv_color_make(0xf5, 0xf5, 0xdc));
	lv_style_set_bg_grad_dir(&style_screen_cont_4_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_cont_4_main, LV_STATE_DEFAULT, 255);
	lv_style_set_border_color(&style_screen_cont_4_main, LV_STATE_DEFAULT, lv_color_make(0x99, 0x99, 0x99));
	lv_style_set_border_width(&style_screen_cont_4_main, LV_STATE_DEFAULT, 0);
	lv_style_set_border_opa(&style_screen_cont_4_main, LV_STATE_DEFAULT, 255);
	lv_style_set_pad_left(&style_screen_cont_4_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_cont_4_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_cont_4_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_cont_4_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_cont_4, LV_CONT_PART_MAIN, &style_screen_cont_4_main);
	lv_obj_set_pos(ui->screen_cont_4, 5, 120);
	lv_obj_set_size(ui->screen_cont_4, 150, 80);
	lv_obj_set_click(ui->screen_cont_4, false);

	//Write codes screen_img_3
	ui->screen_img_3 = lv_img_create(ui->screen_cont_4, NULL);

	//Write style LV_IMG_PART_MAIN for screen_img_3
	static lv_style_t style_screen_img_3_main;
	lv_style_reset(&style_screen_img_3_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_img_3_main
	lv_style_set_image_recolor(&style_screen_img_3_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_image_recolor_opa(&style_screen_img_3_main, LV_STATE_DEFAULT, 0);
	lv_style_set_image_opa(&style_screen_img_3_main, LV_STATE_DEFAULT, 255);
	lv_obj_add_style(ui->screen_img_3, LV_IMG_PART_MAIN, &style_screen_img_3_main);
	lv_obj_set_pos(ui->screen_img_3, 13, 8);
	lv_obj_set_size(ui->screen_img_3, 40, 40);
	lv_obj_set_click(ui->screen_img_3, true);
	lv_img_set_src(ui->screen_img_3,&_icon_light_alpha_40x40);
	lv_img_set_pivot(ui->screen_img_3, 0,0);
	lv_img_set_angle(ui->screen_img_3, 0);

	//Write codes screen_label_light_adc
	ui->screen_label_light_adc = lv_label_create(ui->screen_cont_4, NULL);
	lv_label_set_text(ui->screen_label_light_adc, "光照辅助(ADC): 2000");
	lv_label_set_long_mode(ui->screen_label_light_adc, LV_LABEL_LONG_BREAK);
	lv_label_set_align(ui->screen_label_light_adc, LV_LABEL_ALIGN_CENTER);

	//Write style LV_LABEL_PART_MAIN for screen_label_light_adc
	static lv_style_t style_screen_label_light_adc_main;
	lv_style_reset(&style_screen_label_light_adc_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_label_light_adc_main
	lv_style_set_radius(&style_screen_label_light_adc_main, LV_STATE_DEFAULT, 0);
	lv_style_set_bg_color(&style_screen_label_light_adc_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_color(&style_screen_label_light_adc_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_dir(&style_screen_label_light_adc_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_label_light_adc_main, LV_STATE_DEFAULT, 0);
	lv_style_set_text_color(&style_screen_label_light_adc_main, LV_STATE_DEFAULT, lv_color_make(0x00, 0x00, 0x00));
	lv_style_set_text_font(&style_screen_label_light_adc_main, LV_STATE_DEFAULT, &lv_font_simsun_12);
	lv_style_set_text_letter_space(&style_screen_label_light_adc_main, LV_STATE_DEFAULT, 2);
	lv_style_set_pad_left(&style_screen_label_light_adc_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_label_light_adc_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_label_light_adc_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_label_light_adc_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_label_light_adc, LV_LABEL_PART_MAIN, &style_screen_label_light_adc_main);
	lv_obj_set_pos(ui->screen_label_light_adc, 47, 45);
	lv_obj_set_size(ui->screen_label_light_adc, 100, 0);

	//Write codes screen_label_light_bh
	ui->screen_label_light_bh = lv_label_create(ui->screen_cont_4, NULL);
	lv_label_set_text(ui->screen_label_light_bh, "光照: 120.5 lx");
	lv_label_set_long_mode(ui->screen_label_light_bh, LV_LABEL_LONG_BREAK);
	lv_label_set_align(ui->screen_label_light_bh, LV_LABEL_ALIGN_CENTER);

	//Write style LV_LABEL_PART_MAIN for screen_label_light_bh
	static lv_style_t style_screen_label_light_bh_main;
	lv_style_reset(&style_screen_label_light_bh_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_label_light_bh_main
	lv_style_set_radius(&style_screen_label_light_bh_main, LV_STATE_DEFAULT, 0);
	lv_style_set_bg_color(&style_screen_label_light_bh_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_color(&style_screen_label_light_bh_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_dir(&style_screen_label_light_bh_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_label_light_bh_main, LV_STATE_DEFAULT, 0);
	lv_style_set_text_color(&style_screen_label_light_bh_main, LV_STATE_DEFAULT, lv_color_make(0x00, 0x00, 0x00));
	lv_style_set_text_font(&style_screen_label_light_bh_main, LV_STATE_DEFAULT, &lv_font_simsun_12);
	lv_style_set_text_letter_space(&style_screen_label_light_bh_main, LV_STATE_DEFAULT, 2);
	lv_style_set_pad_left(&style_screen_label_light_bh_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_label_light_bh_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_label_light_bh_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_label_light_bh_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_label_light_bh, LV_LABEL_PART_MAIN, &style_screen_label_light_bh_main);
	lv_obj_set_pos(ui->screen_label_light_bh, 60, 12);
	lv_obj_set_size(ui->screen_label_light_bh, 82, 0);
	lv_cont_set_layout(ui->screen_cont_4, LV_LAYOUT_OFF);
	lv_cont_set_fit(ui->screen_cont_4, LV_FIT_NONE);

	//Write codes screen_cont_5
	ui->screen_cont_5 = lv_cont_create(ui->screen, NULL);

	//Write style LV_CONT_PART_MAIN for screen_cont_5
	static lv_style_t style_screen_cont_5_main;
	lv_style_reset(&style_screen_cont_5_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_cont_5_main
	lv_style_set_radius(&style_screen_cont_5_main, LV_STATE_DEFAULT, 8);
	lv_style_set_bg_color(&style_screen_cont_5_main, LV_STATE_DEFAULT, lv_color_make(0xf5, 0xf5, 0xdc));
	lv_style_set_bg_grad_color(&style_screen_cont_5_main, LV_STATE_DEFAULT, lv_color_make(0xf5, 0xf5, 0xdc));
	lv_style_set_bg_grad_dir(&style_screen_cont_5_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_cont_5_main, LV_STATE_DEFAULT, 255);
	lv_style_set_border_color(&style_screen_cont_5_main, LV_STATE_DEFAULT, lv_color_make(0x99, 0x99, 0x99));
	lv_style_set_border_width(&style_screen_cont_5_main, LV_STATE_DEFAULT, 0);
	lv_style_set_border_opa(&style_screen_cont_5_main, LV_STATE_DEFAULT, 255);
	lv_style_set_pad_left(&style_screen_cont_5_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_cont_5_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_cont_5_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_cont_5_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_cont_5, LV_CONT_PART_MAIN, &style_screen_cont_5_main);
	lv_obj_set_pos(ui->screen_cont_5, 165, 120);
	lv_obj_set_size(ui->screen_cont_5, 150, 80);
	lv_obj_set_click(ui->screen_cont_5, false);

	//Write codes screen_label_weather
	ui->screen_label_weather = lv_label_create(ui->screen_cont_5, NULL);
	lv_label_set_text(ui->screen_label_weather, "天气获取中...");
	lv_label_set_long_mode(ui->screen_label_weather, LV_LABEL_LONG_BREAK);
	lv_label_set_align(ui->screen_label_weather, LV_LABEL_ALIGN_CENTER);

	//Write style LV_LABEL_PART_MAIN for screen_label_weather
	static lv_style_t style_screen_label_weather_main;
	lv_style_reset(&style_screen_label_weather_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_label_weather_main
	lv_style_set_radius(&style_screen_label_weather_main, LV_STATE_DEFAULT, 0);
	lv_style_set_bg_color(&style_screen_label_weather_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_color(&style_screen_label_weather_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_dir(&style_screen_label_weather_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_label_weather_main, LV_STATE_DEFAULT, 0);
	lv_style_set_text_color(&style_screen_label_weather_main, LV_STATE_DEFAULT, lv_color_make(0x00, 0x00, 0x00));
	lv_style_set_text_font(&style_screen_label_weather_main, LV_STATE_DEFAULT, &lv_font_simsun_12);
	lv_style_set_text_letter_space(&style_screen_label_weather_main, LV_STATE_DEFAULT, 2);
	lv_style_set_pad_left(&style_screen_label_weather_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_label_weather_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_label_weather_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_label_weather_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_label_weather, LV_LABEL_PART_MAIN, &style_screen_label_weather_main);
	lv_obj_set_pos(ui->screen_label_weather, 40, 53);
	lv_obj_set_size(ui->screen_label_weather, 100, 0);

	//Write codes screen_label_run_time
	ui->screen_label_run_time = lv_label_create(ui->screen_cont_5, NULL);
	lv_label_set_text(ui->screen_label_run_time, "系统运行时间: 00:05:00");
	lv_label_set_long_mode(ui->screen_label_run_time, LV_LABEL_LONG_BREAK);
	lv_label_set_align(ui->screen_label_run_time, LV_LABEL_ALIGN_CENTER);

	//Write style LV_LABEL_PART_MAIN for screen_label_run_time
	static lv_style_t style_screen_label_run_time_main;
	lv_style_reset(&style_screen_label_run_time_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_label_run_time_main
	lv_style_set_radius(&style_screen_label_run_time_main, LV_STATE_DEFAULT, 0);
	lv_style_set_bg_color(&style_screen_label_run_time_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_color(&style_screen_label_run_time_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_dir(&style_screen_label_run_time_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_label_run_time_main, LV_STATE_DEFAULT, 0);
	lv_style_set_text_color(&style_screen_label_run_time_main, LV_STATE_DEFAULT, lv_color_make(0x00, 0x00, 0x00));
	lv_style_set_text_font(&style_screen_label_run_time_main, LV_STATE_DEFAULT, &lv_font_simsun_12);
	lv_style_set_text_letter_space(&style_screen_label_run_time_main, LV_STATE_DEFAULT, 2);
	lv_style_set_pad_left(&style_screen_label_run_time_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_label_run_time_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_label_run_time_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_label_run_time_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_label_run_time, LV_LABEL_PART_MAIN, &style_screen_label_run_time_main);
	lv_obj_set_pos(ui->screen_label_run_time, 21, 10);
	lv_obj_set_size(ui->screen_label_run_time, 100, 0);
	lv_cont_set_layout(ui->screen_cont_5, LV_LAYOUT_OFF);
	lv_cont_set_fit(ui->screen_cont_5, LV_FIT_NONE);

	//Write codes screen_label_name_light1
	ui->screen_label_name_light1 = lv_label_create(ui->screen, NULL);
	lv_label_set_text(ui->screen_label_name_light1, "灯光");
	lv_label_set_long_mode(ui->screen_label_name_light1, LV_LABEL_LONG_BREAK);
	lv_label_set_align(ui->screen_label_name_light1, LV_LABEL_ALIGN_CENTER);

	//Write style LV_LABEL_PART_MAIN for screen_label_name_light1
	static lv_style_t style_screen_label_name_light1_main;
	lv_style_reset(&style_screen_label_name_light1_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_label_name_light1_main
	lv_style_set_radius(&style_screen_label_name_light1_main, LV_STATE_DEFAULT, 0);
	lv_style_set_bg_color(&style_screen_label_name_light1_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_color(&style_screen_label_name_light1_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_dir(&style_screen_label_name_light1_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_label_name_light1_main, LV_STATE_DEFAULT, 0);
	lv_style_set_text_color(&style_screen_label_name_light1_main, LV_STATE_DEFAULT, lv_color_make(0x00, 0x00, 0x00));
	lv_style_set_text_font(&style_screen_label_name_light1_main, LV_STATE_DEFAULT, &lv_font_simsun_24);
	lv_style_set_text_letter_space(&style_screen_label_name_light1_main, LV_STATE_DEFAULT, 2);
	lv_style_set_pad_left(&style_screen_label_name_light1_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_label_name_light1_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_label_name_light1_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_label_name_light1_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_label_name_light1, LV_LABEL_PART_MAIN, &style_screen_label_name_light1_main);
	lv_obj_set_pos(ui->screen_label_name_light1, 5, 208);
	lv_obj_set_size(ui->screen_label_name_light1, 100, 0);

	//Write codes screen_label_name_nightlight
	ui->screen_label_name_nightlight = lv_label_create(ui->screen, NULL);
	lv_label_set_text(ui->screen_label_name_nightlight, "夜灯");
	lv_label_set_long_mode(ui->screen_label_name_nightlight, LV_LABEL_LONG_BREAK);
	lv_label_set_align(ui->screen_label_name_nightlight, LV_LABEL_ALIGN_CENTER);

	//Write style LV_LABEL_PART_MAIN for screen_label_name_nightlight
	static lv_style_t style_screen_label_name_nightlight_main;
	lv_style_reset(&style_screen_label_name_nightlight_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_label_name_nightlight_main
	lv_style_set_radius(&style_screen_label_name_nightlight_main, LV_STATE_DEFAULT, 0);
	lv_style_set_bg_color(&style_screen_label_name_nightlight_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_color(&style_screen_label_name_nightlight_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_dir(&style_screen_label_name_nightlight_main, LV_STATE_DEFAULT, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_screen_label_name_nightlight_main, LV_STATE_DEFAULT, 0);
	lv_style_set_text_color(&style_screen_label_name_nightlight_main, LV_STATE_DEFAULT, lv_color_make(0x00, 0x00, 0x00));
	lv_style_set_text_font(&style_screen_label_name_nightlight_main, LV_STATE_DEFAULT, &lv_font_simsun_24);
	lv_style_set_text_letter_space(&style_screen_label_name_nightlight_main, LV_STATE_DEFAULT, 2);
	lv_style_set_pad_left(&style_screen_label_name_nightlight_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_right(&style_screen_label_name_nightlight_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_top(&style_screen_label_name_nightlight_main, LV_STATE_DEFAULT, 0);
	lv_style_set_pad_bottom(&style_screen_label_name_nightlight_main, LV_STATE_DEFAULT, 0);
	lv_obj_add_style(ui->screen_label_name_nightlight, LV_LABEL_PART_MAIN, &style_screen_label_name_nightlight_main);
	lv_obj_set_pos(ui->screen_label_name_nightlight, 160, 207);
	lv_obj_set_size(ui->screen_label_name_nightlight, 100, 0);

	//Write codes screen_img_4
	ui->screen_img_4 = lv_img_create(ui->screen, NULL);

	//Write style LV_IMG_PART_MAIN for screen_img_4
	static lv_style_t style_screen_img_4_main;
	lv_style_reset(&style_screen_img_4_main);

	//Write style state: LV_STATE_DEFAULT for style_screen_img_4_main
	lv_style_set_image_recolor(&style_screen_img_4_main, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_image_recolor_opa(&style_screen_img_4_main, LV_STATE_DEFAULT, 0);
	lv_style_set_image_opa(&style_screen_img_4_main, LV_STATE_DEFAULT, 255);
	lv_obj_add_style(ui->screen_img_4, LV_IMG_PART_MAIN, &style_screen_img_4_main);
	lv_obj_set_pos(ui->screen_img_4, 173, 161);
	lv_obj_set_size(ui->screen_img_4, 35, 35);
	lv_obj_set_click(ui->screen_img_4, true);
	lv_img_set_src(ui->screen_img_4,&_icon_weather_alpha_35x35);
	lv_img_set_pivot(ui->screen_img_4, 0,0);
	lv_img_set_angle(ui->screen_img_4, 0);
}